import {config} from './config.js';
import {loadFlightData} from './flight-data.js';
import {createFlightState} from './flight-state.js';
import {createRenderer} from './cesium-renderer.js';
import {createCameraController} from './camera-controller.js';
import {createHostBridge} from './host-bridge.js';

if (window.parent !== window) document.body.classList.add('embedded');
const label = document.getElementById('status');
let state, renderer, camera, ready = false, frame, last, lastStatus = 0, errorText = '';
const status = () => ({ready, ...state?.getStatus(), camera: camera?.getStatus(), warning: renderer?.warning || '', error: errorText});
function execute(payload) {
  if (!ready) throw new Error('Viewer is not ready.');
  if (!payload || typeof payload.action !== 'string') throw new Error('Missing command action.');
  switch (payload.action) {
    case 'play': state.play(); break;
    case 'pause': state.pause(); break;
    case 'restart': state.restart(); break;
    case 'camera': camera.setMode(payload.mode); break;
    case 'distance':
      if (typeof payload.distance !== 'number' || !Number.isFinite(payload.distance) || payload.distance < 20 || payload.distance > config.maxDistance) throw new Error('Distance must be between 20 and 100000 meters.');
      camera.setDistance(payload.distance); break;
    case 'status': return status();
    case 'snapshot':
      renderer.setTime(state.sampleTime); camera.update(renderer.viewer.clock.currentTime); renderer.render();
      return {image: renderer.snapshot(), ...status()};
    default: throw new Error('Unknown command.');
  }
  bridge.send('status', status());
  return status();
}
const bridge = createHostBridge(config.allowedHostOrigin, execute, status);
function report(message) { label.textContent = message; bridge.send('warning', {message}); }
async function initialize() {
  try {
    state = createFlightState(await loadFlightData(config.recordingUrl));
    renderer = await createRenderer(config, state.records, report);
    camera = createCameraController(renderer.viewer, renderer.rocket, renderer.launchPosition, config.initialDistance);
    renderer.setTime(state.sampleTime); camera.update(renderer.viewer.clock.currentTime); renderer.render();
    ready = true;
    label.textContent = renderer.warning || 'Recorded replay';
    document.querySelectorAll('button').forEach(button => { button.disabled = false; });
    bridge.send('ready', status());
    function tick(now) {
      // Freeze elapsed time while hidden, rather than jump forward on return.
      if (last !== undefined && !document.hidden) state.advance((now - last) / 1000);
      last = now;
      renderer.setTime(state.sampleTime); camera.update(renderer.viewer.clock.currentTime); renderer.render();
      if (now - lastStatus > 500) { bridge.send('status', status()); lastStatus = now; }
      frame = requestAnimationFrame(tick);
    }
    frame = requestAnimationFrame(tick);
  } catch (error) {
    errorText = error.message; label.textContent = `Unable to start: ${error.message}`;
    bridge.send('error', {message: error.message});
  }
}
document.addEventListener('visibilitychange', () => { last = undefined; });
document.querySelectorAll('[data-action]').forEach(button => button.addEventListener('click', () => execute({action: button.dataset.action})));
document.querySelectorAll('[data-camera]').forEach(button => button.addEventListener('click', () => execute({action: 'camera', mode: button.dataset.camera})));
window.addEventListener('pagehide', () => { cancelAnimationFrame(frame); bridge.destroy(); camera?.destroy(); renderer?.destroy(); });
initialize();
