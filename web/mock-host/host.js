import {config} from '../phase1/js/config.js';
import {loadFlightData} from '../phase1/js/flight-data.js';
import {createFlightState} from '../phase1/js/flight-state.js';
import {createRenderer} from '../phase1/js/cesium-renderer.js?v=telemetry-2';
import {createCameraController} from '../phase1/js/camera-controller.js';
import {createPlaybackCoordinator} from '../phase1/js/playback-coordinator.js';
import {createHostBridge} from '../phase1/js/host-bridge.js';
import {createLiveReceiver, createRecordingFeed, createSimulatedLink} from '../phase1/js/live-feed.js';

const C = window.Cesium;
const views = [];
const modes = ['follow', 'onboard-nose', 'ground', 'onboard'];
let state, coordinator, clockViewModel, ready = false, frame, previous, lastStatus = 0;
let receiver, feed, link, liveProperties;
let stream, flightId;
let streamState = 'Disconnected';
let source = 'replay';
const label = document.getElementById('status');
function log(message) {
  const output = document.getElementById('log');
  output.textContent = `${new Date().toLocaleTimeString()}  ${message}\n${output.textContent}`.slice(0, 5000);
}
function flightStatus() {
  if (source === 'replay') return state.getStatus();
  const live = receiver.getStatus();
  const start = source === 'live' ? state.records[0].timestamp : 0;
  return {
    elapsed: (receiver.latest?.timestamp ?? start) - start,
    duration: source === 'live' ? state.getStatus().duration : null,
    playing: source === 'live' ? feed.running : live.connection === 'receiving',
    ...(source === 'live' ? {linkConnected: link.connected, dropped: link.dropped} : {streamState}),
    ...live,
  };
}
function status() {
  return {ready, source, ...(state && flightStatus()), cameras: views.map(({mode, camera}) => ({panel: mode, ...camera.getStatus()}))};
}
function updateStatus() {
  if (!state) return;
  const value = flightStatus();
  const playback = value.playing ? 'Playing' : 'Paused';
  const liveStatus = {waiting: 'Waiting for samples', receiving: 'Receiving', stale: 'Stale · holding last pose'};
  const names = {live: 'Simulated live', telemetry: 'Live telemetry'};
  const mode = source === 'replay' ? `Recorded replay · ${playback}` : `${names[source]} · ${liveStatus[value.connection]}`;
  const duration = value.duration === null ? '' : ` / ${value.duration.toFixed(1)}`;
  document.getElementById('telemetry').textContent = `${mode} · ${value.elapsed.toFixed(1)}${duration} s`;
  document.querySelectorAll('[data-action]').forEach(button => { button.disabled = !ready || source === 'telemetry'; });
  const linkButton = document.getElementById('simulatedLink');
  linkButton.disabled = !ready || source !== 'live';
  linkButton.textContent = link.connected ? 'Disconnect feed' : 'Reconnect feed';
  document.getElementById('linkStatus').textContent = source === 'live'
    ? `Simulated link ${link.connected ? 'connected' : 'disconnected'} · ${link.dropped} dropped samples`
    : source === 'telemetry' ? `Telemetry stream ${streamState.toLowerCase()} · ${value.accepted} accepted · ${value.rejected} rejected` : '';
}
function resetFeed() {
  feed.reset();
  receiver.reset();
  link.reset();
  liveProperties.reset();
}
function openTelemetry() {
  flightId = undefined;
  streamState = 'Connecting';
  // One subscription feeds the shared pose and clock used by every camera.
  const connection = new EventSource('/api/telemetry/stream');
  stream = connection;
  connection.onopen = () => {
    if (stream === connection) streamState = 'Connected';
  };
  connection.onerror = () => {
    if (stream !== connection) return;
    streamState = 'Reconnecting';
    // EventSource retries automatically. The receiver keeps the previous pose.
    receiver.stop();
  };
  connection.onmessage = event => {
    if (stream !== connection) return;
    try {
      const sample = JSON.parse(event.data);
      // The server sends a new flight ID after reset or restart. Clear the
      // previous timestamp and trail only when that flight starts sending data.
      if (flightId !== event.lastEventId) {
        receiver.reset();
        liveProperties.reset();
        flightId = event.lastEventId;
      }
      receiver.receive(sample);
    } catch (error) {
      log(`Telemetry message error: ${error.message}`);
    }
  };
}
function closeTelemetry() {
  stream?.close();
  stream = undefined;
}
function setSource(value) {
  if (!['replay', 'live', 'telemetry'].includes(value)) throw new Error('Unknown flight source.');
  if (value === source) return;
  closeTelemetry();
  if (value !== 'replay') {
    state.pause();
    resetFeed();
    if (value === 'live') feed.play();
    else openTelemetry();
  } else {
    feed.pause();
  }
  source = value;
  for (const {renderer} of views) renderer.setLive(source !== 'replay', source === 'telemetry');
  document.getElementById('source').value = source;
}
function execute(payload) {
  if (!ready) throw new Error('Views are not ready.');
  if (source === 'telemetry' && ['play', 'pause', 'restart'].includes(payload?.action)) {
    throw new Error('Live telemetry is controlled by the producer.');
  }
  switch (payload?.action) {
    case 'source': setSource(payload.source); break;
    case 'simulated-link':
      if (source !== 'live' || typeof payload.connected !== 'boolean') throw new Error('The simulated link requires Simulated live mode and a connected setting.');
      link.setConnected(payload.connected);
      break;
    case 'play':
      if (source === 'replay') state.play();
      else {
        if (feed.ended) resetFeed();
        feed.play();
      }
      break;
    case 'pause':
      if (source === 'replay') state.pause();
      else feed.pause();
      break;
    case 'restart':
      if (source === 'replay') state.restart();
      else { resetFeed(); feed.play(); }
      break;
    case 'distance': {
      if (!Number.isFinite(payload.distance) || payload.distance < 20 || payload.distance > config.maxDistance) throw new Error('Distance must be between 20 and 100000 meters.');
      for (const view of views) view.camera.setDistance(payload.distance);
      break;
    }
    case 'status': return status();
    default: throw new Error('Unknown command.');
  }
  updateStatus(); bridge.send('status', status()); return status();
}
const bridge = createHostBridge(config.allowedHostOrigin, execute, status);
function cleanup() {
  cancelAnimationFrame(frame);
  closeTelemetry();
  feed?.pause();
  for (const view of views) { view.camera.destroy(); view.renderer.destroy(); }
  views.length = 0;
  if (clockViewModel && !clockViewModel.isDestroyed()) clockViewModel.destroy();
}
async function initialize() {
  try {
    // Fetch and validate once. All renderers receive the same record array.
    state = createFlightState(await loadFlightData(config.recordingUrl));
    clockViewModel = new C.ClockViewModel(new C.Clock({shouldAnimate: false, multiplier: 0}));
    let shared;
    for (const mode of modes) {
      const renderer = await createRenderer(config, state.records, log, {
        container: mode, shared, clockViewModel, resolutionScale: 0.8,
        showPath: !mode.startsWith('onboard'),
      });
      shared = renderer.shared;
      const camera = createCameraController(renderer.viewer, renderer.rocket, renderer.launchPosition, config.initialDistance);
      camera.setMode(mode);
      views.push({mode, renderer, camera});
    }
    liveProperties = shared.live;
    receiver = createLiveReceiver({onSample: sample => liveProperties.update(sample, source === 'telemetry')});
    link = createSimulatedLink(receiver);
    feed = createRecordingFeed(state.records, {
      onSample: sample => link.deliver(sample),
      onStop: () => receiver.stop(),
    });
    coordinator = createPlaybackCoordinator({
      advance(delta) { if (source === 'replay') state.advance(delta); },
      get sampleTime() { return source === 'replay' ? state.sampleTime : receiver.latest?.timestamp ?? 0; },
    }, views);
    coordinator.tick(0);
    ready = true;
    document.querySelectorAll('button,input,select').forEach(item => { item.disabled = false; });
    label.textContent = 'Four views ready';
    log('Ready · recording loaded once · shared trajectory properties and Cesium clock · four rendering contexts');
    bridge.send('ready', status()); updateStatus();
    function tick(now) {
      const delta = previous === undefined || document.hidden ? 0 : (now - previous) / 1000;
      previous = now;
      try {
        coordinator.tick(delta);
        if (now - lastStatus > 500) { updateStatus(); bridge.send('status', status()); lastStatus = now; }
        frame = requestAnimationFrame(tick);
      } catch (error) { fail(error); }
    }
    frame = requestAnimationFrame(tick);
  } catch (error) { fail(error); }
}
function fail(error) {
  ready = false; state?.pause(); cleanup();
  label.textContent = `Unable to render: ${error.message}`; log(error.message);
  document.querySelectorAll('[data-action],#applyDistance,#source,#simulatedLink').forEach(item => { item.disabled = true; });
  bridge.send('error', {message: error.message});
}
document.querySelectorAll('[data-action]').forEach(button => button.addEventListener('click', () => execute({action: button.dataset.action})));
document.getElementById('source').addEventListener('change', event => execute({action: 'source', source: event.target.value}));
document.getElementById('simulatedLink').addEventListener('click', () => execute({action: 'simulated-link', connected: !link.connected}));
document.getElementById('applyDistance').addEventListener('click', () => {
  try { execute({action: 'distance', distance: Number(document.getElementById('distance').value)}); } catch (error) { log(error.message); }
});
document.getElementById('resize').addEventListener('click', () => document.getElementById('panels').classList.toggle('compact'));
document.addEventListener('visibilitychange', () => { previous = undefined; });
window.addEventListener('pagehide', () => { cleanup(); bridge.destroy(); });
initialize();
