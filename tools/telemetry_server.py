"""Run with python3 tools/telemetry_server.py from the repository root.

Producers POST one recording-format JSON sample to /api/telemetry.
Dashboards subscribe to /api/telemetry/stream. POST {} to /api/telemetry/reset
before a new flight. See web/mock-host/README.md for the sample contract.
"""

import argparse
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
import json
import math
from pathlib import Path
from threading import Condition
from time import monotonic
from urllib.parse import unquote, urlsplit
from uuid import uuid4

ROOT = Path(__file__).resolve().parents[1]
SAMPLE_PATH = "/api/telemetry"
FIELDS = ("timestamp", "latitude", "longitude", "altitude", "qw", "qx", "qy", "qz")
STATIC_FILES = {
    "/Cesium-1/Explorer Jupiter-C Rocket-centered.glb",
    "/tests/fixtures/trajectories/escalante_spaceport_geodetic.json",
}


def validate_sample(data):
    """Return the eight display fields as a new object or reject the request."""
    if not isinstance(data, dict):
        raise ValueError("Send one JSON object per request.")
    sample = {}
    for field in FIELDS:
        value = data.get(field)
        if type(value) not in (int, float) or not math.isfinite(value):
            raise ValueError(f"{field} must be a finite number.")
        sample[field] = value
    if sample["timestamp"] < 0:
        raise ValueError("timestamp must be nonnegative.")
    if abs(sample["latitude"]) > 90 or abs(sample["longitude"]) > 180:
        raise ValueError("Latitude or longitude is outside its range.")
    norm = math.hypot(*(sample[key] for key in ("qx", "qy", "qz", "qw")))
    if abs(norm - 1) > 0.01:
        raise ValueError("Attitude quaternion must have length within 0.01 of one.")
    return sample


class Telemetry:
    """Share the latest sample between request threads with bounded memory."""

    def __init__(self):
        self.changed = Condition()
        # The flight ID changes on reset. The sequence counts updates across flights.
        self.generation = uuid4().hex
        self.sequence = 0
        self.sample = None
        self.received_at = 0

    def publish(self, sample):
        """Accept only timestamps newer than the last sample of this flight."""
        with self.changed:
            if self.sample and sample["timestamp"] <= self.sample["timestamp"]:
                return False
            self.sample = sample
            self.received_at = monotonic()
            self.sequence += 1
            self.changed.notify_all()
            return True

    def reset(self):
        """Allow the next flight to start at zero with a new stream event ID."""
        with self.changed:
            self.generation = uuid4().hex
            self.sample = None


class TelemetryServer(ThreadingHTTPServer):
    def __init__(self, address):
        self.telemetry = Telemetry()
        super().__init__(address, Handler)


class Handler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(ROOT), **kwargs)

    def json_response(self, status, data):
        body = json.dumps(data).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def send_head(self):
        path = unquote(urlsplit(self.path).path)
        target = Path(self.translate_path(self.path)).resolve()
        directories = (
            (ROOT / "web", "/web/"),
            (ROOT / "Cesium-1/Build/Cesium", "/Cesium-1/Build/Cesium/"),
        )
        allowed = any(
            path.startswith(prefix) and target.is_relative_to(directory)
            for directory, prefix in directories
        )
        if not allowed and not (path in STATIC_FILES and target == ROOT / path.lstrip("/")):
            self.send_error(404)
            return None
        return super().send_head()

    def list_directory(self, path):
        self.send_error(404)
        return None

    def do_POST(self):
        path = urlsplit(self.path).path
        if path not in (SAMPLE_PATH, SAMPLE_PATH + "/reset"):
            self.json_response(404, {"error": "Unknown telemetry endpoint."})
            return
        if self.headers.get_content_type() != "application/json":
            self.json_response(415, {"error": "Use Content-Type: application/json."})
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            length = 0
        if not 0 < length <= 4096:
            self.json_response(400, {"error": "Send between 1 and 4096 JSON bytes."})
            return
        self.connection.settimeout(5)
        try:
            data = json.loads(self.rfile.read(length))
            if path.endswith("/reset"):
                if data != {}:
                    raise ValueError("Send an empty JSON object to reset the flight.")
                self.server.telemetry.reset()
            elif not self.server.telemetry.publish(validate_sample(data)):
                self.json_response(409, {"error": "timestamp must increase within a flight."})
                return
        except (ValueError, OverflowError, OSError) as error:
            self.json_response(400, {"error": str(error)})
            return
        self.json_response(200, {"ok": True})

    def do_GET(self):
        if urlsplit(self.path).path != SAMPLE_PATH + "/stream":
            super().do_GET()
            return
        self.stream_telemetry()

    def stream_telemetry(self):
        """Send current updates to one dashboard using Server-Sent Events."""
        self.send_response(200)
        self.send_header("Content-Type", "text/event-stream")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        self.connection.settimeout(5)
        telemetry = self.server.telemetry
        with telemetry.changed:
            last_sequence = telemetry.sequence
            # A newly connected dashboard can start with a still-fresh sample.
            if telemetry.sample and monotonic() - telemetry.received_at < 2:
                last_sequence -= 1
        try:
            self.wfile.write(b"retry: 1000\n\n")
            while True:
                with telemetry.changed:
                    available = telemetry.changed.wait_for(
                        lambda: telemetry.sequence != last_sequence, timeout=2
                    )
                    sample = telemetry.sample
                    generation = telemetry.generation
                    last_sequence = telemetry.sequence
                # Write outside the lock so one slow viewer cannot block publishing.
                if available and sample:
                    payload = json.dumps(sample, separators=(",", ":"))
                    self.wfile.write(f"id: {generation}\ndata: {payload}\n\n".encode())
                else:
                    # Heartbeats keep the connection open without updating flight state.
                    self.wfile.write(b": heartbeat\n\n")
        except OSError:
            pass


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8000)
    args = parser.parse_args()
    with TelemetryServer(("127.0.0.1", args.port)) as server:
        print(f"Dashboard: http://127.0.0.1:{server.server_port}/web/integration-host/", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
