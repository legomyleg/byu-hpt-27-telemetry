export async function createRenderer(config, records, report, options = {}) {
  const C = window.Cesium;
  // Optional browser-side ion token. Terrain falls back cleanly if unavailable.
  const token = localStorage.getItem('cesiumIonToken');
  if (token) C.Ion.defaultAccessToken = token;
  const terrain = token && !options.shared ? C.Terrain.fromWorldTerrain() : undefined;
  const viewer = new C.Viewer(options.container || 'globe', {
    baseLayer: token ? C.ImageryLayer.fromWorldImagery({style: C.IonWorldImageryStyle.AERIAL}) : false,
    ...(options.shared ? {terrainProvider: options.shared.terrainProvider} : terrain ? {terrain} : {}),
    ...(options.clockViewModel ? {clockViewModel: options.clockViewModel} : {}),
    animation: false, timeline: false, geocoder: false,
    homeButton: false, sceneModePicker: false, baseLayerPicker: false,
    navigationHelpButton: true, infoBox: false, selectionIndicator: false,
    navigationInstructionsInitiallyVisible: false,
  });
  viewer.useDefaultRenderLoop = false;
  if (!token) viewer.scene.globe.baseColor = C.Color.DARKSLATEGRAY;
  viewer.resolutionScale = options.resolutionScale || 1;
  const first = records[0];
  const location = C.Cartographic.fromDegrees(first.longitude, first.latitude);
  const launch = C.Cartesian3.fromDegrees(first.longitude, first.latitude, 0);
  viewer.camera.lookAt(launch, new C.HeadingPitchRange(0, -0.8, 18000));
  viewer.camera.lookAtTransform(C.Matrix4.IDENTITY);
  // Render while terrain initializes, but keep application flight time paused.
  let initializing = true;
  function loadingFrame() { if (initializing && !viewer.isDestroyed()) { viewer.resize(); viewer.render(); requestAnimationFrame(loadingFrame); } }
  requestAnimationFrame(loadingFrame);
  let terrainHeight = options.shared?.terrainHeight || 0, warning = options.shared?.warning || '';
  let timeout;
  try {
    if (terrain) {
    terrainHeight = await Promise.race([
      (async () => {
        const provider = terrain.ready ? terrain.provider : await new Promise((resolve, reject) => {
          const removeReady = terrain.readyEvent.addEventListener(value => { removeReady(); removeError(); resolve(value); });
          const removeError = terrain.errorEvent.addEventListener(error => { removeReady(); removeError(); reject(error); });
        });
        const points = await C.sampleTerrainMostDetailed(provider, [location]);
        if (!Number.isFinite(points[0].height)) throw new Error('No terrain height.');
        return points[0].height;
      })(),
      new Promise((_, reject) => { timeout = setTimeout(() => reject(new Error('Terrain timeout.')), 10000); }),
    ]);
    }
  } catch {
    viewer.terrainProvider = new C.EllipsoidTerrainProvider();
    warning = 'Terrain unavailable; using a smooth globe.';
    report(warning);
  } finally { clearTimeout(timeout); initializing = false; }
  const offset = terrainHeight - first.altitude;
  const epoch = options.shared?.epoch || C.JulianDate.fromDate(new Date());
  const position = options.shared?.position || new C.SampledPositionProperty();
  const attitudes = [], path = [];
  function convertSample(sample, heightOffset = offset) {
    const point = C.Cartesian3.fromDegrees(sample.longitude, sample.latitude, sample.altitude + heightOffset);
    const local = new C.Quaternion(sample.qx, sample.qy, sample.qz, sample.qw);
    const frame = C.Matrix4.getMatrix3(C.Transforms.eastNorthUpToFixedFrame(point), new C.Matrix3());
    const attitude = C.Quaternion.multiply(C.Quaternion.fromRotationMatrix(frame), local, new C.Quaternion());
    return {point, attitude: C.Quaternion.normalize(attitude, attitude)};
  }
  for (const sample of options.shared ? [] : records) {
    const {point, attitude} = convertSample(sample);
    position.addSample(C.JulianDate.addSeconds(epoch, sample.timestamp, new C.JulianDate()), point);
    attitudes.push(attitude);
    path.push(point);
  }
  const orientation = options.shared?.orientation || new C.CallbackProperty((time, result) => {
    const t = C.JulianDate.secondsDifference(time, epoch);
    if (t <= first.timestamp) return C.Quaternion.clone(attitudes[0], result);
    if (t >= records.at(-1).timestamp) return C.Quaternion.clone(attitudes.at(-1), result);
    let lo = 0, hi = records.length - 1;
    while (hi - lo > 1) { const mid = (lo + hi) >> 1; if (records[mid].timestamp <= t) lo = mid; else hi = mid; }
    const fraction = (t - records[lo].timestamp) / (records[hi].timestamp - records[lo].timestamp);
    return C.Quaternion.slerp(attitudes[lo], attitudes[hi], fraction, result || new C.Quaternion());
  }, false);
  viewer.clock.shouldAnimate = false;
  viewer.clock.clockStep = C.ClockStep.TICK_DEPENDENT;
  viewer.clock.multiplier = 0;
  viewer.clock.currentTime = C.JulianDate.addSeconds(epoch, first.timestamp, new C.JulianDate());
  const replayLaunch = C.Cartesian3.fromDegrees(first.longitude, first.latitude, terrainHeight);
  const launchPosition = C.Cartesian3.clone(replayLaunch);
  const launchMarker = viewer.entities.add({position: replayLaunch, point: {pixelSize: 9, color: C.Color.ORANGERED}});
  const pathPositions = options.shared?.path || path;
  let pathEntity;
  if (options.showPath !== false) {
    pathEntity = viewer.entities.add({polyline: {positions: pathPositions, width: 3, material: C.Color.CYAN, arcType: C.ArcType.NONE}});
  }
  // The first view owns the conversion and capped trail. Every view reads the same pose.
  const live = options.shared?.live || createLiveProperties(C, convertSample);
  let externalLive = false;
  // The local model is optional so the shared branch works without a private asset.
  const hasModel = options.shared?.hasModel ?? await fetch(config.modelUrl, {method: 'HEAD'})
    .then(response => response.ok, () => false);
  const rocket = viewer.entities.add({
    name: 'Rocket',
    position,
    orientation,
    ...(hasModel ? {model: {uri: config.modelUrl}} :
      options.showPath !== false ? {point: {pixelSize: 10, color: C.Color.WHITE}} : {}),
  });
  viewer.scene.renderError.addEventListener((scene, error) => report(error.message || String(error)));
  return {
    viewer, rocket, warning,
    shared: {epoch, position, orientation, path: pathPositions, live, terrainHeight, warning, hasModel, terrainProvider: viewer.terrainProvider},
    setLive(enabled, external = false) {
      externalLive = enabled && external;
      launchMarker.position = externalLive ? live.launch : replayLaunch;
      C.Cartesian3.clone(replayLaunch, launchPosition);
      rocket.position = enabled ? live.position : position;
      rocket.orientation = enabled ? live.orientation : orientation;
      if (pathEntity) pathEntity.polyline.positions = enabled ? live.path : pathPositions;
    },
    launchPosition,
    setTime(seconds) {
      viewer.clock.currentTime = C.JulianDate.addSeconds(epoch, seconds, new C.JulianDate());
      if (externalLive) live.launch.getValue(viewer.clock.currentTime, launchPosition);
    },
    render() { viewer.resize(); viewer.render(); },
    snapshot() { return viewer.canvas.toDataURL('image/jpeg', 0.75); },
    destroy() { initializing = false; viewer.destroy(); },
  };
}

function createLiveProperties(C, convertSample) {
  let pose, firstPoint;
  const trail = [];
  const trailLimit = 256;
  return {
    position: new C.CallbackPositionProperty((_, result) => C.Cartesian3.clone(pose?.point, result), false),
    orientation: new C.CallbackProperty((_, result) => C.Quaternion.clone(pose?.attitude, result), false),
    launch: new C.CallbackPositionProperty((_, result) => C.Cartesian3.clone(firstPoint, result), false),
    path: new C.CallbackProperty(() => trail, false),
    update(sample, external) {
      // An external flight may start anywhere. Use its first received position
      // as the camera reference rather than using the replay's launch site.
      pose = convertSample(sample, external ? 0 : undefined);
      firstPoint ??= pose.point;
      trail.push(pose.point);
      if (trail.length > trailLimit) trail.shift();
    },
    reset() { pose = firstPoint = undefined; trail.length = 0; },
  };
}
