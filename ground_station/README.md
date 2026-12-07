# Ground Station

The laptop side of the SRAD telemetry link. It receives the flight computer's
telemetry (MAVLink packets), checks and decodes them, and streams them as JSON
over a WebSocket to any browser that connects: the Cesium dashboard, or the small
debug page included here.

Until the rocket and radio exist, a **replay sender** plays the part of the
rocket. It turns recorded or simulated flights into the same MAVLink bytes the
real flight computer will send.

**Sources of truth.** These two team docs win if the code disagrees with them:
- **"Defining the Data Contract Between Air Unit and Ground Station"**: what the rocket sends, field meanings, rates, message IDs.
- **"Ground → UI JSON Messages v1"**: the JSON the backend sends to the frontend.

---

## 1. Install

You need a C++17 compiler, CMake 3.20+, and an internet connection **the first
time you build**. The build downloads three libraries; after that, everything
works offline, including at the launch site.

| OS | Install the tools |
|---|---|
| macOS | `xcode-select --install` (compiler), then `brew install cmake` |
| Linux | `sudo apt install build-essential cmake` |
| Windows | Untested. Use WSL (Ubuntu) and follow the Linux line. |

Get the code and build it:

```bash
git clone https://github.com/legomyleg/byu-hpt-27-telemetry.git
cd byu-hpt-27-telemetry/ground_station

cmake -S . -B build          # configure (first time: downloads Asio, Crow, nlohmann/json)
cmake --build build -j       # compile
ctest --test-dir build       # run the tests (should say 100% passed)
```

Run every command in this README from inside `ground_station/`.

Building creates two programs:

| Program | What it is |
|---|---|
| `build/ground/backend/hpt_backend` | The ground station: receives packets and serves the web page and WebSocket. |
| `build/tools/replay_sender/hpt_replay_sender` | The fake rocket: plays a test flight and sends it to the backend. |

---

## 2. Run a test flight

Use two terminals. **Start the backend first**, or it will miss the start of the flight.

**Terminal 1: the ground station.**

```bash
./build/ground/backend/hpt_backend
```

Then open **http://localhost:8080** to see the debug page. Other laptops on the
same network can open `http://<this-laptop's-IP>:8080`.

| Flag | Default | Meaning |
|---|---|---|
| `--udp PORT` | `14550` | UDP port to listen on for MAVLink packets |
| `--http PORT` | `8080` | Port for the web page and the WebSocket (`ws://localhost:8080/ws`) |

While data is arriving, the backend prints link stats every 5 seconds: messages
received, lost packets (%), duplicate events dropped, JSON sent, connected
browsers, and a count per message type. Stop it with Ctrl+C.

**Terminal 2: the fake rocket.**

```bash
./build/tools/replay_sender/hpt_replay_sender --flight rocketpy --speed 4
```

| Flag | Default | Meaning |
|---|---|---|
| `--flight NAME` | `fake` | Which test flight to play. See the table below. |
| `--speed N` | `1` | Playback speed. `4` = 4× faster than real time, so the backend also gets 4× the packets per second. |
| `--loop` | off | After the flight ends, "reboot" (new `boot_id`) and fly again, forever. Stop with Ctrl+C. |
| `--host ADDR` | `127.0.0.1` | Address of the backend. Change it to send to another laptop. |
| `--port N` | `14550` | Backend UDP port. Must match the backend's `--udp`. |
| `--data-dir DIR` | `test_data/` | Folder with the Blue Raven CSV files. |
| `--trajectory FILE` | repo's `tests/fixtures/trajectories/escalante_spaceport_geodetic.json` | RocketPy trajectory to play. |
| `--pad-lat DEG`, `--pad-lon DEG` | Spaceport America | Launch site for `blueraven`, whose log has no GPS. The real site is unknown, so the default is a placeholder. |
| `--geoid-offset M` | `-23` | Correction from sea-level height to GPS (ellipsoid) height at the site. −23 m is right for Spaceport America. |
| `--help` | | List all of this. |

**Test flights:**

| `--flight` | Data | Length at 1× | What it exercises |
|---|---|---|---|
| `fake` | Made up in code, no files needed | ~4.5 min | Every case in the contract: startup with invalid (`null`) fields, accelerometer saturation, 2D GPS during boost, all 6 flight events. |
| `rocketpy` | RocketPy simulation, Spaceport America | ~1.5 min | A realistic trajectory to 8.9 km. Sensors are simulated from it. No parachutes in the sim, so no drogue/main events. |
| `blueraven` | Real Blue Raven flight log | ~6 min | Real sensor data to 7.1 km, with all 6 events at the logged times. **No GPS**: no `GNSS_FIX` messages, estimator "Degraded", position held at the pad. |

The debug page clears itself whenever a new flight starts.

---

## 3. How the data flows

```
  SOURCE                           BACKEND (hpt_backend)                    FRONTEND(S)

  Test: hpt_replay_sender          1. read bytes                            Cesium dashboard
    flight data                    2. find each packet, check its CRC,      debug page (/)
    → contract structs                drop corrupted ones                   any other client
    → MAVLink packets              3. count lost packets (sequence gaps)
         │                         4. drop repeat copies of events          Every connected
         │ UDP                     5. decode → JSON (null for invalid       browser gets
         ▼                            fields)                               every message
  ─────────────────────────►       6. send to all browsers  ──────────►
         ▲                                                  WebSocket
         │ USB or Ethernet                                  ws://<host>:8080/ws
         │
  Real: STM32 flight computer
    → UART → HM30 air unit
    ~~ 5 GHz radio ~~
    → HM30 ground unit
```

- The **backend doesn't know or care** whether bytes come from the fake rocket
  or the real radio. Only the input changes (UDP today; serial for the HM30's
  USB cable is still to come).
- **One MAVLink packet = one message** (e.g. one barometer reading). The
  sender groups the packets due at the same moment into one UDP send; the real
  radio delivers a continuous stream of bytes. Either way, the backend finds each
  packet by its start byte (`0xFD`) and checks each one separately.
- **One packet in = at most one JSON object out.** Each WebSocket message is
  one flat JSON object.

---

## 4. The data contract: what each packet carries

The rocket sends these messages. They are defined in
`mavlink/message_definitions/hpt.xml`, which mirrors the data contract.

| MAVLink message | ID | Rate | JSON `type` | What's in it |
|---|---|---|---|---|
| `HPT_ESTIMATED_STATE` | 62000 | 30 Hz | `ESTIMATED_STATE` | The flight computer's best estimate of where the rocket is: lat/lon/height, velocity (east/north/up), orientation (quaternion), spin rate. **Drives the 3D view.** |
| `HPT_ESTIMATE_UNCERTAINTY` | 62001 | 5 Hz | *(not forwarded yet)* | How unsure that estimate is (standard deviations). The JSON spec lists it as "later". |
| `HPT_RAW_INERTIAL` | 62002 | 30 Hz | `RAW_INERTIAL` | Accelerometers (standard and high-g) and gyro, straight from the chips, in each chip's own axes. |
| `HPT_INERTIAL` | 62003 | 30 Hz | `INERTIAL` | The same sensors after calibration, in rocket axes (+Z out the nose). Gravity is not removed. |
| `HPT_BAROMETER` | 62004 | 10 Hz | `BAROMETER` | Air pressure (Pa) and temperature (°C). |
| `HPT_MAGNETOMETER` | 62005 | logged only | — | Magnetic field. Saved on the rocket, not sent over the radio. |
| `HPT_GNSS_FIX` | 62006 | 5 Hz | `GNSS_FIX` | GPS position, velocity, satellite count, accuracy. Independent of the estimate. |
| `HPT_SYSTEM_STATUS` | 62007 | 2 Hz | `SYSTEM_STATUS` | Flight phase (0 Unknown, 1 OnPad, 2 Boost, 3 Coast, 4 Descent, 5 Landed), logging status, battery voltage, board temperature, faults. |
| `HPT_FLIGHT_EVENT` | 62008 | on event, sent 3× | `FLIGHT_EVENT` | A one-off moment: 1 Launch, 2 Burnout, 3 Apogee, 4 DrogueDeployment, 5 MainDeployment, 6 Landed, 7/8 fault raised/cleared. |
| `HEARTBEAT` (standard MAVLink) | 0 | 1 Hz | — | "I'm alive." Not forwarded to the frontend. |

Total: about 7 KB/s.

**Rules that apply to every message:**

- **Timing.** Every message carries `boot_id` (a random number the flight
  computer picks each time it powers on) and `time_us` (microseconds since that
  power-on). A new `boot_id` means the flight computer rebooted, or a new test
  flight started.
- **Valid bits and `null`.** Each message has a `valid_fields` number whose bits
  say which readings are good. A reading whose bit is off becomes `null` in the
  JSON, so the frontend never has to guess whether a `0` is real.
- **Units are in the names:** `_m` meters, `_mps` m/s, `_mps2` m/s², `_radps`
  rad/s, `_deg` degrees, `_pa` pascals, `_c` °C, `_v` volts, `_us` microseconds.
- **Heights** are GPS-style (WGS84 ellipsoid), not sea level. At Spaceport
  America the ellipsoid is 23 m below sea level, so a 1371 m pad reads 1348 m.
- **Events are sent 3 times** in case the radio drops one. The backend forwards
  only the first copy of each.

---

## 5. For frontend developers

Connect a WebSocket to `ws://<backend-host>:8080/ws`. You'll get one JSON object
per message, mixed types, in arrival order:

```json
{"type":"BAROMETER","v":1,"boot_id":3,"time_us":84000000,"link_seq":3,
 "ground_rx_unix_us":1813500084041900,"sensor_id":0,"valid_fields":3,
 "pressure_pa":86250.0,"temperature_c":31.4}
```

- The first six keys (the **envelope**) are on every message: `type`, `v`
  (format version), `boot_id`, `time_us`, `link_seq` (packet sequence number,
  0–255), `ground_rx_unix_us` (when the laptop received it).
- Ignore `type`s and keys you don't recognize.
- Every field of every type is listed in the "Ground → UI JSON Messages v1" doc.
  In code, `ground/backend/json_encoder.cpp` builds each type, one function per type.
- Any number of browsers can connect at once, and each gets every message.
- `ground/frontend/app.js` is the smallest working client.

---

## 6. Folder layout

| Path | What it is |
|---|---|
| `ground/backend/` | **The ground station.** `main.cpp` wires it up. `udp_source.*` reads UDP (`byte_source.hpp` is the interface, so serial can be added later). `telemetry_pipeline.*` is the receive loop and link stats. `json_encoder.*` converts packets to JSON. `broadcaster.hpp` is the list of connected browsers. |
| `ground/frontend/` | Debug page (plain HTML/JS, works offline): flight events, latest message per type, raw log. |
| `tools/replay_sender/` | **The fake rocket.** `main.cpp` sends at the contract rates. `fake_flight.*`, `rocketpy_flight.*` and `blueraven_flight.*` are the three test flights. `synthetic_sensors.*` makes pretend sensor readings for flights without real ones. |
| `mavlink/message_definitions/hpt.xml` | **Our MAVLink messages** (IDs 62000–62008). `common.xml` etc. are MAVLink's standard ones, which ours builds on. |
| `mavlink/generated/c/` | Code generated from `hpt.xml` (don't edit by hand): packing, parsing, CRC checks. The STM32 firmware will use the same files. |
| `shared/include/hpt/` | `telemetry.hpp`: the data-contract structs. `mavlink_pack.hpp`: struct → MAVLink packet. Shared by the sender, the backend, and later the firmware. |
| `tests/` | `mavlink_roundtrip.cpp` (pack → parse → corrupted packets rejected), `json_encoder_test.cpp` (the JSON rules). |
| `test_data/` | Blue Raven flight logs, trimmed to the columns the replay uses and 100 rows/s for the high-rate file (3.4 MB instead of 23 MB). `tools/trim_blueraven.py` recreates them from the full exports. The RocketPy trajectory is shared with the rest of the repo in `../tests/fixtures/trajectories/`. |

**Permanent vs. test-only:** `ground/backend`, `mavlink/` and `shared/` are
the real system. `tools/replay_sender` and `test_data` are for testing without
a rocket. `ground/frontend` is a debug view to use alongside the Cesium dashboard.

---

## 7. Changing the MAVLink messages

Only needed if you edit `hpt.xml`. Regenerate the C headers, then commit them:

```bash
python3 -m venv .venv && .venv/bin/pip install pymavlink lxml   # once
./mavlink/generate.sh
```

## 8. Troubleshooting

| Problem | Fix |
|---|---|
| `can't open UDP port 14550` | Another `hpt_backend` is already running. Stop it, or use `--udp` with another port (and the same `--port` on the sender). |
| Build errors after moving or renaming the folder | Delete `build/` and run the build commands again. CMake remembers absolute paths. |
| Events missing at the start of a flight | Start the backend before the sender. |
| Page says "Disconnected" | The backend isn't running, or you're on the wrong port. The page reconnects by itself. |

## 9. Libraries

Asio, Crow and nlohmann/json are downloaded automatically by CMake at pinned versions (into `build/`, not the repo). The MAVLink code is generated from `hpt.xml` and kept in the repo.

| Library | Used for |
|---|---|
| MAVLink C library (generated) | Packing, parsing and checksum-checking packets |
| [Asio](https://think-async.com/Asio/) (standalone) | UDP sockets now, serial ports later |
| [Crow](https://crowcpp.org) | Web server for the page files, plus the WebSocket |
| [nlohmann/json](https://github.com/nlohmann/json) | Building the JSON |
