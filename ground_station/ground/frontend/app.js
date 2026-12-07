// Mock ground-station UI.
//
// Connects to the backend's WebSocket and shows whatever JSON arrives.
// Message formats are defined in the team's "Ground -> UI JSON Messages v1" doc.
// Key rules from it:
//   - Each WebSocket frame is ONE flat JSON object with a "type" key.
//   - Ignore unknown types and unknown keys.
//   - A field is null when its valid bit is unset. Never treat 0 as "missing".

"use strict";

const MAX_LOG_LINES = 50;

const connBadge = document.getElementById("conn");
const latestDiv = document.getElementById("latest");
const logPre = document.getElementById("log");
const eventsList = document.getElementById("events");
const flightSpan = document.getElementById("flight");

// Labels from the spec's FlightEventType enum.
const EVENT_NAMES = ["Unknown", "Launch", "Burnout", "Apogee", "DrogueDeployment",
                     "MainDeployment", "Landed", "FaultRaised", "FaultCleared"];

const latestByType = new Map();  // type -> most recent message
const countByType = new Map();   // type -> how many received
const logLines = [];

// boot_id of the flight currently shown. Each new flight (or a flight-computer
// reboot) has a different boot_id, so a change means "start a fresh page".
let currentBootId = null;

// Envelope keys every message has; shown in their own column.
const ENVELOPE = ["type", "v", "boot_id", "time_us", "link_seq", "ground_rx_unix_us"];

function connect() {
  // Same host/port that served this page, so it also works from other laptops.
  const ws = new WebSocket(`ws://${location.host}/ws`);

  ws.onopen = () => setConnected(true);

  ws.onmessage = (event) => {
    let msg;
    try {
      msg = JSON.parse(event.data);
    } catch {
      console.warn("Non-JSON frame ignored:", event.data);
      return;
    }
    if (typeof msg.type !== "string") return;

    if (msg.boot_id !== undefined && msg.boot_id !== currentBootId) {
      startNewFlight(msg.boot_id);
    }

    if (msg.type === "FLIGHT_EVENT") addEvent(msg);

    latestByType.set(msg.type, msg);
    countByType.set(msg.type, (countByType.get(msg.type) ?? 0) + 1);
    logLines.unshift(event.data);
    if (logLines.length > MAX_LOG_LINES) logLines.pop();
  };

  // If the backend restarts, keep retrying every second.
  ws.onclose = () => {
    setConnected(false);
    setTimeout(connect, 1000);
  };
}

// Forget everything from the previous flight so the page only shows this one.
function startNewFlight(bootId) {
  currentBootId = bootId;
  latestByType.clear();
  countByType.clear();
  logLines.length = 0;
  eventsList.replaceChildren();
  flightSpan.textContent = `boot_id ${bootId}, since ${new Date().toLocaleTimeString()}`;
}

function addEvent(msg) {
  const li = document.createElement("li");
  const name = EVENT_NAMES[msg.event_type] ?? `type ${msg.event_type}`;
  li.textContent = `${name}  (event_id ${msg.event_id}, boot ${msg.boot_id}, ` +
                   `t=${(msg.time_us / 1e6).toFixed(2)} s)`;
  eventsList.appendChild(li);
}

function setConnected(on) {
  connBadge.textContent = on ? "Connected" : "Disconnected";
  connBadge.className = `badge ${on ? "on" : "off"}`;
}

// Redraw a few times per second instead of on every message (~100 msgs/s).
function render() {
  if (latestByType.size === 0) {
    latestDiv.innerHTML = '<p class="hint">No messages yet.</p>';
  } else {
    const rows = [...latestByType.keys()].sort().map((type) => {
      const m = latestByType.get(type);
      const fields = Object.keys(m)
        .filter((k) => !ENVELOPE.includes(k))
        .map((k) => m[k] === null
          ? `${k}=<span class="null">null</span>`
          : `${k}=${escapeHtml(String(m[k]))}`)
        .join("  ");
      return `<tr>
        <td><b>${escapeHtml(type)}</b><br>count ${countByType.get(type)}</td>
        <td>boot ${m.boot_id}<br>t=${(m.time_us / 1e6).toFixed(3)} s<br>seq ${m.link_seq ?? "—"}</td>
        <td class="fields">${fields}</td>
      </tr>`;
    });
    latestDiv.innerHTML = `<table>
      <thead><tr><th>Type</th><th>Envelope</th><th>Fields</th></tr></thead>
      <tbody>${rows.join("")}</tbody></table>`;
  }
  logPre.textContent = logLines.join("\n");
}

function escapeHtml(s) {
  return s.replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
}

connect();
setInterval(render, 250);
render();
