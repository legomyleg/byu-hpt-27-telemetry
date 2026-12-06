# Cesium rocket flight demo

This page replays a saved simulated flight on a 3D Earth view, with a rocket
model, recorded attitude, and a complete trajectory line.

## Embedded integration lab

For the complete host-to-iframe test, open
<http://127.0.0.1:8000/web/integration-host/>. Its outer controls receive readiness
and control the embedded dashboard through messages. See
[outer host instructions](../integration-host/README.md).

Open <http://127.0.0.1:8000/web/mock-host/> after starting the server below.
It demonstrates four simultaneous live camera views sharing one recording,
trajectory properties and playback clock. Each panel has its own Cesium renderer.
The compact-layout button exercises resizing without resetting flight time.

Implementation and the host message contract are documented in
[the embedding guide](../mock-host/README.md).
For **Live telemetry**, follow the [producer quick start](../mock-host/README.md#live-telemetry-for-project-integrations).

Read [Understanding the rocket flight demo](HOW_IT_WORKS.md) for the full
beginner-friendly guide to the data pipeline, coordinate systems, playback,
estimated center-of-mass pivot, limitations, and troubleshooting.

## Run it

From the project folder, open Terminal and run:

```sh
python3 tools/telemetry_server.py
```

Then open <http://127.0.0.1:8000/web/phase1/> in a browser. Leave Terminal running while you use the page. Press Control+C in Terminal to stop the local web server.

The Cesium library is served from `Cesium-1/Build/Cesium`. On a fresh checkout,
follow the [first-run setup](../mock-host/README.md#first-run) to install it and
optionally enable map imagery and terrain.

## What you are looking at

- The large area is Cesium's interactive 3D globe. Drag to rotate; use the scroll wheel to zoom.
- The orange dot marks the launch coordinates from the project data.
- The modules under `js/` create the globe, set the camera, and add the launch marker.
- **Restart** starts playback from the beginning. **Pause** stops it. **Follow** tracks the
  model; **Free camera** releases tracking.
- The demo reads the saved JSON fixture, not the output of a fresh RocketPy run.
