import http.client
import json
import threading
import unittest

from tools.telemetry_server import TelemetryServer


class TelemetryHttpTest(unittest.TestCase):
    def setUp(self):
        self.server = TelemetryServer(("127.0.0.1", 0))
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()
        self.addCleanup(self.server.server_close)
        self.addCleanup(self.thread.join)
        self.addCleanup(self.server.shutdown)

    def connection(self):
        connection = http.client.HTTPConnection("127.0.0.1", self.server.server_port, timeout=5)
        self.addCleanup(connection.close)
        return connection

    def post(self, data, path="/api/telemetry"):
        connection = self.connection()
        connection.request("POST", path, json.dumps(data), {"Content-Type": "application/json"})
        with connection.getresponse() as response:
            response.read()
            return response.status

    def test_sample_validation_stream_and_flight_reset(self):
        sample = dict(timestamp=5, latitude=32.94, longitude=-106.92, altitude=1390,
                      qw=1, qx=0, qy=0, qz=0)
        self.assertEqual(self.post({}), 400)
        self.assertEqual(self.post(sample), 200)
        self.assertEqual(self.post(sample), 409)
        connection = self.connection()
        connection.request("GET", "/api/telemetry/stream")
        stream = connection.getresponse()
        self.addCleanup(stream.close)
        self.assertEqual(stream.headers["Content-Type"], "text/event-stream")
        self.assertEqual(stream.readline(), b"retry: 1000\n")
        self.assertEqual(stream.readline(), b"\n")

        def read_sample():
            flight_id = stream.readline()
            self.assertTrue(flight_id.startswith(b"id: "))
            payload = json.loads(stream.readline().removeprefix(b"data: "))
            self.assertEqual(stream.readline(), b"\n")
            return flight_id, payload

        first_id, first = read_sample()
        self.assertEqual(first, sample)
        self.assertEqual(self.post({}, "/api/telemetry/reset"), 200)
        self.assertEqual(self.post({**sample, "timestamp": 0}), 200)
        next_id, next_sample = read_sample()
        self.assertNotEqual(first_id, next_id)
        self.assertEqual(next_sample["timestamp"], 0)


if __name__ == "__main__":
    unittest.main()
