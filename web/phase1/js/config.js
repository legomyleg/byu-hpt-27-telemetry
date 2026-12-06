export const config = {
  recordingUrl: new URL('../../../tests/fixtures/trajectories/escalante_spaceport_geodetic.json', import.meta.url).href,
  modelUrl: new URL('../../../Cesium-1/Explorer%20Jupiter-C%20Rocket-centered.glb?pivot=2', import.meta.url).href,
  allowedHostOrigin: window.location.origin,
  initialDistance: 80,
  maxDistance: 100000,
};
