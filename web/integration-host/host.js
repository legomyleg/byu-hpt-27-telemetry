const iframe = document.getElementById('dashboard');
const origin = location.origin;
const pending = new Map();
let counter = 0, ready = false;
let linkConnected = true;
const label = document.getElementById('status');
const linkButton = document.getElementById('simulatedLink');
function log(text) {
  const output = document.getElementById('log');
  output.textContent = `${new Date().toLocaleTimeString()}  ${text}\n${output.textContent}`.slice(0,6000);
}
function setReady(value, message) {
  ready = value; label.textContent = message;
  document.querySelectorAll('[data-action],#apply,#invalid,#source').forEach(control => { control.disabled = !value; });
  if (!value) linkButton.disabled = true;
}
function showStatus(payload) {
  if (!Number.isFinite(payload?.elapsed)) return;
  const live = payload.source === 'live';
  const telemetry = payload.source === 'telemetry';
  document.querySelectorAll('[data-action]').forEach(button => { button.disabled = !ready || telemetry; });
  linkConnected = payload.linkConnected !== false;
  linkButton.disabled = !ready || !live;
  linkButton.textContent = linkConnected ? 'Disconnect feed' : 'Reconnect feed';
  document.getElementById('source').value = payload.source || 'replay';
  let mode = payload.playing ? 'Replay playing' : 'Replay paused';
  if (live) mode = `Simulated live · ${payload.connection} · ${payload.dropped} dropped samples`;
  if (telemetry) mode = `Live telemetry · ${payload.connection} · stream ${payload.streamState.toLowerCase()}`;
  const cameras = payload.cameras || [];
  const duration = payload.duration === null ? '' : ` / ${payload.duration.toFixed(1)}`;
  document.getElementById('flight').textContent = `${mode} · ${payload.elapsed.toFixed(1)}${duration} s · ${cameras.length} cameras · Distances: ${cameras.map(camera => camera.distance).join(', ')} m`;
}
function command(payload) {
  if (!ready) return Promise.reject(new Error('Dashboard is not ready.'));
  const id = `host-${++counter}`;
  return new Promise((resolve,reject) => {
    const timeout = setTimeout(() => { pending.delete(id); reject(new Error('Dashboard command timed out.')); },5000);
    pending.set(id,{resolve,reject,timeout});
    iframe.contentWindow.postMessage({protocol:'hpt-cesium',version:1,type:'command',id,payload},origin);
    log(`Sent ${payload.action} (${id})`);
  });
}
function clearPending() {
  for (const request of pending.values()) { clearTimeout(request.timeout); request.reject(new Error('Dashboard reloaded.')); }
  pending.clear();
}
window.addEventListener('message',event => {
  if (event.origin !== origin || event.source !== iframe.contentWindow) return;
  const message = event.data;
  if (!message || message.protocol !== 'hpt-cesium' || message.version !== 1) return;
  if (message.type === 'loading') { clearPending(); setReady(false,'Loading embedded dashboard…'); log('Received loading'); }
  else if (message.type === 'ready') {
    setReady(true,'Embedded dashboard ready'); showStatus(message.payload); log('Received ready');
    command({action:'status'}).then(showStatus).catch(error => log(error.message));
  } else if (message.type === 'status') showStatus(message.payload);
  else if (message.type === 'error') { setReady(false,'Dashboard error'); log(message.payload?.message || 'Unknown dashboard error'); }
  else if (message.type === 'accepted' || message.type === 'rejected') {
    const request = pending.get(message.id);
    if (!request) return;
    clearTimeout(request.timeout); pending.delete(message.id);
    log(`${message.type} ${message.id}${message.type === 'rejected' ? ': '+message.payload.message : ''}`);
    if (message.type === 'accepted') { showStatus(message.payload); request.resolve(message.payload); }
    else request.reject(new Error(message.payload.message));
  }
});
document.querySelectorAll('[data-action]').forEach(button => button.addEventListener('click',() => command({action:button.dataset.action}).catch(error => log(error.message))));
document.getElementById('source').addEventListener('change',event => command({action:'source',source:event.target.value}).catch(error => log(error.message)));
linkButton.addEventListener('click', () => command({action:'simulated-link',connected:!linkConnected}).catch(error => log(error.message)));
document.getElementById('apply').addEventListener('click',() => command({action:'distance',distance:Number(document.getElementById('distance').value)}).catch(error => log(error.message)));
document.getElementById('invalid').addEventListener('click',() => command({action:'distance',distance:-1}).catch(error => log(`Expected rejection: ${error.message}`)));
document.getElementById('resize').addEventListener('click',() => iframe.classList.toggle('compact'));
document.getElementById('reload').addEventListener('click',() => { clearPending(); setReady(false,'Reloading…'); iframe.src = iframe.src; });
// Register the listener before starting iframe navigation, so ready cannot race it.
iframe.src = '../mock-host/';
