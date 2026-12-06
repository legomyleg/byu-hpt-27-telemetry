# Four live camera panels

## First run

From the repository root, use Node/npm once to install the tested CesiumJS
runtime. The rest of the setup uses Python's standard library.

```sh
mkdir -p Cesium-1
npm pack cesium@1.146.0 --pack-destination Cesium-1
tar -xzf Cesium-1/cesium-1.146.0.tgz -C Cesium-1 --strip-components=1 package/Build/Cesium
python3 tools/telemetry_server.py
```

Open <http://127.0.0.1:8000/web/integration-host/> for the embedded demo.
The direct four-camera page is <http://127.0.0.1:8000/web/mock-host/>.

For a rocket mesh, put an approved copy of the centered model at
`Cesium-1/Explorer Jupiter-C Rocket-centered.glb`. With no model, the external
cameras show a marker and the onboard cameras still follow the attitude.
The existing camera offsets were tuned for the Jupiter-C mesh.

Without an ion token the demo uses a plain globe. To enable imagery and terrain,
set `cesiumIonToken` in browser local storage for the demo origin, then reload.
Use a browser-scoped ion token and keep it out of Git.

## Live telemetry for project integrations

1. Start the server from the repository root with `python3 tools/telemetry_server.py`.
2. Open the [embedded dashboard](http://127.0.0.1:8000/web/integration-host/)
   and choose **Live telemetry** in the **Source** menu.
3. Paste this into a second terminal:

```sh
curl --fail-with-body http://127.0.0.1:8000/api/telemetry \
  -H 'Content-Type: application/json' \
  -d '{"timestamp":0,"latitude":32.94,"longitude":-106.92,"altitude":1390,"qw":1,"qx":0,"qy":0,"qz":0}'
```

The terminal should return `{"ok": true}`. With a single sample, the views
hold that pose and show **Stale** after two seconds. Send another sample with
a larger timestamp to see the views update. If the example returns 409, reset
the flight as described below and retry.

### What your producer sends

Use the same POST in your project's producer, one JSON object per request with
`Content-Type: application/json`. The fields match the recording.

| Field | Meaning |
| --- | --- |
| `timestamp` | Seconds since the start of the flight. Start at zero if available. Increase on every sample. |
| `latitude`, `longitude` | Decimal degrees, positive north and east. |
| `altitude` | Meters above sea level. The live viewer uses this directly as an approximate Cesium height. |
| `qw`, `qx`, `qy`, `qz` | Unit quaternion rotating rocket body axes into local east, north, up (ENU), with `qw` the scalar. Same convention as the recording. |

All eight fields must be finite JSON numbers. Start with a sample at the launch
site if available. The first received point in a flight anchors the ground
camera and marker. A valid sample returns HTTP 200. Invalid JSON or fields
return 400, a non-increasing timestamp returns 409, and a missing or incorrect
content type returns 415.

### Starting a new flight

For each new flight, send an empty JSON object to the reset endpoint before
publishing samples. Reset clears the server's timestamp check. Dashboards
clear their old trail when the next flight's first sample arrives.

```sh
curl --fail-with-body http://127.0.0.1:8000/api/telemetry/reset \
  -H 'Content-Type: application/json' -d '{}'
```

### What the dashboard does

The four views use one browser connection to `GET /api/telemetry/stream`
(Server-Sent Events). Producers only need POST. One producer owns a flight.
The relay keeps the newest sample in memory, so a slow or disconnected viewer
can skip intermediate samples. It is a display feed. Store a complete recording
at the producer if you need every sample later.

The dashboard holds the last pose and shows **Stale** after two seconds without
a valid update or when the connection drops. It reconnects automatically and
updates when a fresh sample arrives. Playback controls apply to replay and
simulation. The producer controls the real feed. An embedded host can select it
with `{action: 'source', source: 'telemetry'}`.

The server binds to loopback for local project integration. Run the producer
on the same machine and use `--port` if port 8000 is occupied. A remote producer
would need a deployment endpoint with appropriate access controls.

## Shared flight and independent views

The dashboard has four live Cesium viewers: follow, onboard nose camera, ground tracking,
and a body-mounted onboard tail camera. All remain visible and render the same flight time. There are
no snapshots, activation buttons, or iframe reloads. Play, pause and restart
control the single application flight state. Distance applies to the external cameras;
the two onboard cameras keep their fixed mounting positions.

The page fetches and validates the recording once. The first renderer prepares
the terrain height, epoch, position samples, attitude interpolation and path.
Other renderers reuse these properties and the same terrain provider. All four
receive the same ClockViewModel and Cesium Clock with automatic advancement
disabled. playback-coordinator.js advances elapsed time once per frame, then
updates and renders all four views. Hidden-document time is frozen. Each view
needs its own GPU context, model resources and render pass; shared data does not
eliminate those costs. Resolution scale is initially 0.8 per view.

The tail camera sits beside the upper body and looks down toward the tail.
The nose camera sits on the opposite side near the lower body and looks forward
toward the nose, giving a contrasting ascent view along the hull into the sky.
The cyan trajectory overlay is hidden in both onboard views for a clean camera image.
Its position and image roll follow the recorded rocket attitude each frame, with
manual camera input disabled in that panel. Mounting offsets are model-specific
meters in camera-controller.js; its field of view is 70 degrees. Ground tracking observes from a
fixed launch-relative location. Detailed terrain, imagery and model resources
may finish loading after the controls become ready. Terrain fallback remains
available. Ground clearance and physical model calibration are future work.

## Modules and embedding

The data, state, renderer and camera modules remain under phase1/js. The
renderer now accepts a container, shared trajectory resources, a shared clock
view model and resolution scale. Existing standalone usage at `/web/phase1/`
continues to create one viewer. mock-host/host.js orchestrates the four views.
The dashboard can itself be embedded in one iframe in Anders's UI.

Both pages use host-bridge.js and the `hpt-cesium` version 1 envelope. Send
`type: command`, a unique string `id`, and a payload. The dashboard supports
`play`, `pause`, `restart`, `status`, and `distance` actions. Distance requires a
finite number of meters between 20 and 100000. The standalone viewer additionally
supports `camera` and `snapshot`; these do not apply to the four-view dashboard.
Replies are `accepted` or `rejected` and echo the id. Events include `loading`,
`ready`, `status`, and `error`. Dashboard status includes a cameras array.

The bridge accepts only its parent window and the configured exact host origin.
For cross-origin embedding, configure allowedHostOrigin in config.js and send
host messages to the viewer's exact destination origin. Origin includes port
and scheme. Keep the iframe mounted across host layout changes.

Team backend integration is expected to use the local WebSocket described in
Notion's System Architecture. The Python HTTP relay here is a local producer
test path. A backend adapter should feed the same receiver once the WebSocket
envelope and coordinate conventions are confirmed.

## Verification

Run `node --test web/phase1/tests/core.test.mjs`. Tests cover data validation,
unchanged input, the recording, clock behavior, and four-view synchronization
through play, pause, restart and end. These do not replace browser tests or
measure hardware performance.

Run `python3 -B -m unittest discover -s tests -p test_telemetry_server.py` to
check HTTP validation, stream delivery, and flight reset on a temporary port.

In the browser check that all four models move, pause together, and restart at
zero. Exercise external-camera distance, onboard attitude following and Compact
layout. Check the console for missing assets or WebGL failures. Sustained FPS,
memory and latency measurements remain future performance work.

## Simulated live source

Choose **Simulated live** in the dashboard or outer host. The browser sends the
existing recording one sample at a time at its original cadence. The receiver
validates each sample using the recording's fields and units and rejects invalid,
duplicate, or out-of-order samples. Each accepted sample produces one shared
pose. The display uses the newest accepted timestamp and the external views
draw a trail of up to 256 received points.

Pause and end of recording mark the source stale immediately. A gap of two
seconds without an accepted sample also marks it stale. All four cameras hold
the last received pose and advance again when a new sample arrives. Restart
clears the receiver and trail and starts the simulation from the beginning.
Switching back to Recorded replay restores its paused position.

To test an interruption while the producer keeps running, choose **Disconnect
feed** during Simulated live. The display holds its last pose and the dropped
sample counter rises. Choose **Reconnect feed** before the recording ends.
The next valid sample resumes the views at its timestamp. Missed samples
are skipped. Restart resets the simulated link and its counter.

The embedding protocol also supports `{action: 'source', source: 'live'}` and
`{action: 'source', source: 'replay'}`. Live status adds `connection`, `ageMs`,
`accepted`, `rejected`, `linkConnected`, and `dropped`. In live mode the host
can send `{action: 'simulated-link', connected: false}` to cut delivery or
send the same action with `connected: true` to restore it.
The existing C++ checker remains separate.
