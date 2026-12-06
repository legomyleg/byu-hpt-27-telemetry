export const protocol = 'hpt-cesium';
export const version = 1;
export function createHostBridge(origin, command, status) {
  const send = (type, payload = {}, id) => {
    if (window.parent !== window) window.parent.postMessage({protocol, version, type, payload, id}, origin);
  };
  function receive(event) {
    if (event.origin !== origin || event.source !== window.parent) return;
    const message = event.data;
    if (!message || message.protocol !== protocol || message.version !== version || message.type !== 'command') return;
    if (typeof message.id !== 'string' || message.id.length > 100) return;
    try {
      const result = command(message.payload);
      send('accepted', result || status(), message.id);
    } catch (error) { send('rejected', {message: error.message}, message.id); }
  }
  window.addEventListener('message', receive);
  send('loading');
  return {send, destroy() { window.removeEventListener('message', receive); }};
}
