# BYU HPT Telemetry

## Cesium dashboard review

This branch adds an embeddable four-camera flight dashboard. All four views
follow the same flight state during recorded replay and simulated live playback.

- **Try the demo.** Follow the [first-run setup](web/mock-host/README.md#first-run),
  then open the [embedded demo](http://127.0.0.1:8000/web/integration-host/).
  Choose **Recorded replay** or **Simulated live** from the **Source** menu.
- **Try a telemetry producer.** The [local telemetry guide](web/mock-host/README.md#live-telemetry-for-project-integrations)
  has the JSON fields and a sample request for the HTTP relay.
- **Review the integration.** See the [iframe and host controls](web/integration-host/README.md)
  and [test commands](web/mock-host/README.md#verification).

Connecting Anders's frontend and the team's WebSocket feed are follow-up work.
