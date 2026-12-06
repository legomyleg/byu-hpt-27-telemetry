# Outer host integration test

Download the Cesium runtime using the [first-run setup](../mock-host/README.md#first-run).
Then start `python3 tools/telemetry_server.py` in the repository root.
Open <http://127.0.0.1:8000/web/integration-host/>. Stop the server with Control+C.
For the producer API and a sample request, see the
[live telemetry integration guide](../mock-host/README.md#live-telemetry-for-project-integrations).

This page stands in for Anders's frontend. It loads the complete four-camera
dashboard inside one iframe. Its controls communicate exclusively through the
documented postMessage interface; they do not access Cesium or child state.

Controls stay disabled until the dashboard sends ready. Host play, pause and
restart control all cameras. Send distance changes the external-camera distance;
onboard mounts stay fixed. The status line shows the elapsed time and camera
distance settings returned by the dashboard. Test rejection sends an invalid
distance and should report a rejection without interrupting playback.

Resize embed changes the iframe dimensions while retaining the running dashboard.
Reload embed deliberately reloads it, repeats the readiness handshake, and resets
playback. Pending commands have a five-second timeout and are cleared on reload.
Both sides validate exact origins and the source window. See
[the dashboard guide](../mock-host/README.md) for message fields and module roles.

Run `node --test web/phase1/tests/core.test.mjs` for automated validation, playback,
synchronization and bridge sender/version/reply tests.

## Milestone acceptance

- Reusable data, state, rendering, camera and communication modules exist.
- A mock host embeds the dashboard without knowing Cesium internals.
- Readiness, status, commands and command rejection cross the iframe boundary.
- Layout changes preserve the flight and its shared playback clock.
- The standalone viewer and four-camera dashboard remain independently usable.

This completes the local November 20 prototype milestone. The local telemetry
endpoint is available for producers. Anders's frontend connection and deployment
startup remain later work. Files must still be
reviewed and committed before they are available to teammates; do not blindly
stage the entire large Cesium distribution or unrelated generated artifacts.
