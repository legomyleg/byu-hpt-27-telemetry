export const cameraModes = ['follow', 'overhead', 'ground', 'free', 'onboard', 'onboard-nose'];
export function createCameraController(viewer, rocket, launchPosition, initialDistance) {
  const C = window.Cesium;
  let mode = 'follow', distance = initialDistance, dirty = true;
  const originalFov = viewer.camera.frustum.fov;
  // Meters in entity/body coordinates after Cesium's glTF axis conversion.
  // The centered rocket extends roughly from Z=-7.84 (tail) to Z=9.63 (nose).
  const mount = new C.Cartesian3(0, 1.35, 5.0);
  const tail = new C.Cartesian3(0, 1.0, -7.5);
  const lowerMount = new C.Cartesian3(0, -1.35, -4.0);
  const nose = new C.Cartesian3(0, -0.8, 9.2);
  const outward = new C.Cartesian3(0, 1, 0);
  function release() { viewer.trackedEntity = undefined; viewer.camera.lookAtTransform(C.Matrix4.IDENTITY); }
  return {
    getStatus: () => ({mode, distance}),
    setMode(value) {
      if (!cameraModes.includes(value)) throw new Error('Unknown camera mode.');
      release(); mode = value; dirty = true;
      const mounted = mode === 'onboard' || mode === 'onboard-nose';
      viewer.scene.screenSpaceCameraController.enableInputs = !mounted;
      viewer.camera.frustum.fov = mounted ? C.Math.toRadians(70) : originalFov;
    },
    setDistance(value) { distance = value; dirty = true; },
    update(time) {
      const target = rocket.position.getValue(time);
      if (!target || mode === 'free') return;
      if (mode === 'onboard' || mode === 'onboard-nose') {
        const bodyToWorld = rocket.computeModelMatrix(time, new C.Matrix4());
        if (!bodyToWorld) return;
        const forward = mode === 'onboard-nose';
        const eye = C.Matrix4.multiplyByPoint(bodyToWorld, forward ? lowerMount : mount, new C.Cartesian3());
        const aim = C.Matrix4.multiplyByPoint(bodyToWorld, forward ? nose : tail, new C.Cartesian3());
        const direction = C.Cartesian3.normalize(C.Cartesian3.subtract(aim, eye, new C.Cartesian3()), new C.Cartesian3());
        const radial = C.Matrix4.multiplyByPointAsVector(bodyToWorld, outward, new C.Cartesian3());
        if (forward) C.Cartesian3.negate(radial, radial);
        // Keep the image roll attached to the rocket and the camera basis orthogonal.
        const right = C.Cartesian3.normalize(C.Cartesian3.cross(direction, radial, new C.Cartesian3()), new C.Cartesian3());
        const up = C.Cartesian3.normalize(C.Cartesian3.cross(right, direction, new C.Cartesian3()), new C.Cartesian3());
        viewer.camera.setView({destination: eye, orientation: {direction, up}});
      } else if (mode === 'ground') {
        const frame = C.Transforms.eastNorthUpToFixedFrame(launchPosition);
        const eye = C.Matrix4.multiplyByPoint(frame, new C.Cartesian3(distance, -distance, 10), new C.Cartesian3());
        const direction = C.Cartesian3.normalize(C.Cartesian3.subtract(target, eye, new C.Cartesian3()), new C.Cartesian3());
        const up = C.Ellipsoid.WGS84.geodeticSurfaceNormal(eye, new C.Cartesian3());
        viewer.camera.setView({destination: eye, orientation: {direction, up}});
      } else if (dirty) {
        rocket.viewFrom = new C.Cartesian3(0, -distance, distance * 0.4);
        if (mode === 'follow') { viewer.trackedEntity = undefined; viewer.trackedEntity = rocket; }
      }
      if (mode === 'overhead') viewer.camera.lookAt(target, new C.HeadingPitchRange(0, -Math.PI / 2, distance));
      dirty = false;
    },
    destroy: release,
  };
}
