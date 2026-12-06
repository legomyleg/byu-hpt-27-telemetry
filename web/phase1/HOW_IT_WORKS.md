# Understanding the rocket flight demo

> The viewer has since been split into JavaScript modules. See
> [the current embedding guide](../mock-host/README.md) for module boundaries,
> the mock host, camera panels, and the message contract. The explanations below
> describe the original replay concepts; the current application owns elapsed
> seconds and supplies Cesium's display time. Terrain now uses bounded sampling
> instead of waiting for rendered tiles to settle. For the live dashboard,
> use the [producer quick start](../mock-host/README.md#live-telemetry-for-project-integrations).

This guide explains the current local Cesium demo, including its data, animation,
coordinate systems, and estimated rotation pivot. It describes the files as
inspected on November 7, 2026. It also explains where your C++ timestamp checker
fits into the larger project—and where it is not connected yet.

## 1. What the demo actually does

The browser loads a saved recording of a simulated flight and draws a rocket at
the recorded positions and attitudes over time. Cesium supplies the globe,
terrain, camera, clock, and 3D rendering.

It is a replay, not a new physics simulation. Pressing **Launch** starts playback
of existing data. It does not calculate thrust, wind, drag, or a new trajectory.

There are three independent pieces:

| Piece | Language | Responsibility |
| --- | --- | --- |
| RocketPy tools | Python | Calculate simulated flights and export data |
| Browser demo | HTML, CSS, JavaScript | Load a saved flight and render it with Cesium |
| Timestamp checker | C++ | Find indices whose timestamps do not exceed the largest earlier timestamp |

The C++ checker runs separately. The standalone page replays the recording.
The four-camera dashboard also accepts telemetry through the local server.

## 2. Start and use the demo

Open Terminal in the repository root, the folder containing `CMakeLists.txt`.
Run:

```sh
python3 tools/telemetry_server.py
```

Open <http://127.0.0.1:8000/web/phase1/>. Leave the terminal running. Press
Control+C in that terminal when finished.

The Python command serves files; it does not run RocketPy. The browser needs HTTP
to load the JSON and model reliably. Opening the HTML directly as a local file
can run into browser restrictions.

Internet access is needed for Cesium ion imagery and world terrain. The Cesium
JavaScript library and rocket model are loaded from local files.

| Control | Actual behavior |
| --- | --- |
| Launch | Resets the playback clock to the start and plays the flight |
| Pause | Stops the clock at its current time |
| Follow rocket | Makes the camera track the rocket entity |
| Free camera | Stops tracking; leaves the camera available for manual movement |

Launch restarts playback rather than resuming from a paused point. The complete
cyan path is drawn in advance, including the part the rocket has not yet flown.

## 3. File map

Paths below are relative to the repository root.

| File or directory | What it contains |
| --- | --- |
| `web/phase1/index.html` | Page layout, buttons, data loading, coordinate conversion, and playback |
| `Cesium-1/Build/Cesium/` | Local Cesium runtime and supporting assets |
| `tests/fixtures/trajectories/escalante_spaceport_geodetic.json` | The specific saved flight currently loaded by the demo |
| `tests/fixtures/trajectories/README.md` | Field descriptions and provenance limitations for recordings |
| `Cesium-1/Explorer Jupiter-C Rocket.glb` | Original visual model |
| `Cesium-1/Explorer Jupiter-C Rocket-centered.glb` | Copy with the estimated pivot correction |
| `tools/center_rocket_model.py` | Rebuilds the corrected GLB from the original |
| `tools/rocketpy/run_flight.py` | Runs a new RocketPy simulation and exports JSON |
| `tools/rocketpy/Escalante.py` | Simulated rocket geometry, mass, motor, and aerodynamic configuration |
| `tools/rocketpy/SpaceportEnvironment.py` | Launch coordinates and atmospheric settings |
| `resources/sim_data/rocketpy_data.json` | Output location for new simulation runs; not the demo's current input |
| `src/data/sensor_check.cpp` | Your C++ ordering function |
| `tests/test_main.cpp` | Doctest cases for that C++ function |

The Jupiter-C model is a visual stand-in. It is not the same rocket as the
Escalante physics model. Its shape, scale, and estimated pivot should not be
treated as a physically accurate representation of Escalante.

## 4. Data flow and the missing connection

```text
Rocket configuration + environment
                |
                v
       RocketPy run_flight.py
                |
                v
resources/sim_data/rocketpy_data.json

      No automatic connection to the demo's selected recording

tests/fixtures/trajectories/escalante_spaceport_geodetic.json
                |
                v
     browser fetch -> position and attitude samples
                |
                v
        Cesium clock -> rocket rendering
```

Running a new simulation does not change the displayed flight. To display new
output, deliberately change the page's fetch path or select a new recording.
Keep stable test fixtures intact when experimenting with new runs.

The fixture directory name does not mean these trajectories are automatically
tested. Its README states that no automated test currently consumes them.

## 5. What one trajectory record means

The current JSON file contains an array of 1,693 records, covering approximately
0 to 87.03 seconds. Each record contains:

| Field | Meaning | Units |
| --- | --- | --- |
| `timestamp` | Time since the simulation began | Seconds |
| `latitude` | North/south position on Earth | Decimal degrees |
| `longitude` | East/west position on Earth | Decimal degrees |
| `altitude` | Recorded elevation, documented as above sea level | Meters |
| `qw`, `qx`, `qy`, `qz` | Rotation of the rocket body relative to local east/north/up | Unitless quaternion components |

The first record has latitude 32.94103529050622, longitude -106.92203686488024,
and altitude 1371 meters. Those values come from the recording, not constants
inside the page's launch-position calculation.

Position answers **where is the rocket?** Attitude answers **which way is it
pointing?** These are separate. A rocket can tilt while continuing along a
different direction of travel, especially during descent.

The current recording has strictly increasing timestamps. Its quaternion lengths
are close to one; the page normalizes the converted rotations before playback.

## 6. How the page starts

The HTML supplies a full-page container named `globe` and the control buttons.
CSS makes the globe fill the browser and places the controls over it. JavaScript
creates a `Cesium.Viewer` in that container.

The viewer requests aerial imagery and world terrain using a Cesium ion access
token configured in the page. The token is a service credential, not trajectory
data; this document intentionally does not reproduce it.

`loadFlightData` fetches the JSON asynchronously. Asynchronous means the browser
can keep working while a request is in progress. The function parses the JSON,
rejects an empty recording, and uses the first position to place the launch marker
and aim the initial camera.

The camera initially looks toward the launch area from about 18 kilometers away.
This camera setting changes the view, not the flight data.

## 7. Altitude and terrain alignment

A recorded altitude and Cesium's globe height are not automatically interchangeable.
In particular, mean-sea-level elevations and ellipsoid heights use different zero
surfaces. The demo applies a practical visual alignment at the launch point.

It requests terrain at the first latitude/longitude, then watches the rendered
terrain height while tiles load. It looks for a plausible rendered height close
to the sampled height and for stable frames. The terrain provider wait has a
10-second timeout; the subsequent settling loop is limited to 600 animation
frames, not 600 seconds. The loop can finish after its limit if it found a usable
height even without satisfying the preferred stability condition.

If terrain cannot be obtained, the page switches to a smooth ellipsoid globe
and uses a launch-ground height of zero.

The adjustment is:

```text
height offset = launch terrain height - first recorded altitude
displayed height = each recorded altitude + height offset
```

For example, if ground is 1400 and the first recorded altitude is 1371, every
point is shifted upward by 29 meters. Relative vertical changes are preserved.

This is one fixed adjustment for the flight. It is not a complete geoid conversion,
and it does not clamp every later point to terrain or detect terrain collisions.
It aligns the trajectory's reference point, not the bottom of the rocket model.
With a centered model, the lower half may initially intersect the ground. A
separate decision about pad clearance/reference height is needed to address that.

## 8. The coordinate systems

A coordinate system defines the directions and origin used to describe a point
or rotation. This demo crosses several systems:

| System | Used for |
| --- | --- |
| Geographic latitude/longitude/height | Storing trajectory positions in JSON |
| Earth-centered, Earth-fixed Cartesian coordinates | Cesium's 3D positions, measured in meters relative to Earth's center |
| Local ENU: east, north, up | Interpreting the recorded attitude near each position |
| Model-local coordinates | Vertices and pivot inside the GLB |

`Cartesian3.fromDegrees` converts longitude, latitude, and displayed height to a
3D globe position. Notice its argument order: longitude first, latitude second.

The local ENU frame changes as you move around the curved Earth. The page builds
an ENU-to-Earth-fixed transform at each recorded point, then extracts its rotation.

## 9. Attitude and quaternions

A quaternion is a four-number representation of rotation. It avoids some problems
with interpolating separate pitch, yaw, and roll angles. You do not need to derive
quaternion algebra to understand this pipeline.

The JSON names its scalar part `qw`. Cesium's quaternion constructor takes the
components in the order x, y, z, w, so the page explicitly rearranges them by name.

The page combines two rotations:

```text
rocket body -> local ENU -> Earth-fixed frame
```

It multiplies the ENU-to-fixed quaternion by the body-to-ENU quaternion, then
normalizes the result. Normalization keeps its length at one so it represents a
pure rotation. Multiplication order matters: rotations generally do not commute.

Cesium also performs its standard glTF axis conversion when loading the GLB.
The mesh's long axis is local Y in the asset. Correct physical attitude additionally
depends on matching the model/body axis conventions; this demo does not contain a
separate measured calibration for the NASA-style model against Escalante.

## 10. How playback moves smoothly

The recording contains discrete samples, but the screen refreshes between samples.
Interpolation fills those gaps.

Positions go into a `SampledPositionProperty`, which lets Cesium obtain a position
at a requested clock time. The page does not set a custom interpolation method;
the default is linear interpolation between position samples.

Attitude uses a `CallbackProperty`. Whenever Cesium asks for a rotation, the
callback determines the elapsed time, locates the two surrounding samples with
binary search, and computes how far between them playback has reached.

It uses quaternion **SLERP**, spherical linear interpolation, to blend the
rotations along a valid rotational path. Before the first or after the last
sample, it returns the respective endpoint attitude.

The browser's current date provides a convenient clock origin. Recorded timestamps
are added as offsets in seconds. This does not claim the simulated flight happened
on today's date. The clock runs at a multiplier of one and stops at the final time.

## 11. Why the rocket originally rotated around its base

An object's origin is its local zero point. Cesium places that origin at the
entity's trajectory position and applies the entity's orientation around it.
If most of the geometry is above local zero, the model appears to hinge at its base.

The source GLB's local Y bounds are approximately 1.36 to 18.83. Their midpoint is
about 10.10. We chose an estimated pivot at Y = 9.2, slightly closer to the base
than the midpoint—about 45% of the distance from the minimum Y to the maximum Y.

This is an artistic estimate. The actual center of mass depends on mass
distribution and can change as propellant burns. This change does not calculate
that center of mass or change RocketPy's physics.

The correction moves the model geometry by -9.2 in its original local Y direction.
The former point at Y = 9.2 therefore ends up at zero, the entity's rotation point.

The important hierarchy is:

```text
Cesium entity: trajectory position and attitude
    |
    +-- new unanimated parent: translation (0, -9.2, 0)
            |
            +-- original GLB root and its embedded animations
                    |
                    +-- meshes, materials, and textures
```

The first attempted correction shifted the original root. That root has an
embedded translation animation, and Cesium runs embedded model animations by
default. The animation could overwrite the shift. The new parent has no animation
channel targeting it, so its offset survives those updates.

`tools/center_rocket_model.py` creates this parent in the GLB's JSON chunk. It
updates the file length and padding and preserves the remaining binary chunks,
including compressed geometry, textures, and animation data. It starts from the
original each time, so rerunning it does not accumulate offsets.

To rebuild the corrected model from the repository root:

```sh
python3 tools/center_rocket_model.py
```

This overwrites the generated centered copy and preserves the original. The
page's model URL includes `?pivot=2` to distinguish it from an earlier cached
version. That suffix is a cache-version hint, not a pivot setting.

The correction script is specific to this asset. Its chosen axis and numerical
offset should be reconsidered if you replace the model.

## 12. What is hardcoded and what comes from data

| Item | Current source |
| --- | --- |
| Launch marker latitude and longitude | First JSON record |
| Positions and attitudes | JSON records |
| Displayed flight duration | Last JSON timestamp |
| Launch ground height | Terrain lookup, with ellipsoid fallback |
| Input JSON path | Fixed path in the page |
| Model choice | Fixed GLB URL in the page |
| Estimated pivot | Fixed Y = 9.2 in the model-generation script |
| Camera distance, colors, line width, terrain tolerances | Page settings |
| Simulation launch site and environment | Values in `SpaceportEnvironment.py` |
| Simulation rocket and launch conditions | `Escalante.py` and `run_flight.py` |

The renderer can follow data from another location, but the simulation setup
still selects a particular site. The model pivot is also deliberately specific
to this model. “Data-driven” does not mean there are no configuration constants.

The windy environment uses an external weather model for a selected future date.
New runs can differ from the saved recording. `run_flight.py` creates both windy
and constant environments but passes the windy environment to `Flight`.

## 13. Your C++ checker and the browser's input assumptions

Your checker accepts sensor samples by const reference and returns zero-based
indices. It keeps the largest earlier `t_us`, flags values less than or equal to
that maximum, and never flags the first sample. It makes one pass, leaves the
input unchanged, and uses constant working memory apart from the result.

Its timestamps are `std::chrono::microseconds`. Browser trajectory timestamps
are numbers in seconds. One second is 1,000,000 microseconds. The JSON schema
also has position and attitude fields absent from `SensorSample`. These inputs
are not interchangeable without an explicit conversion/adapter.

The page currently checks that the recording is nonempty but does not thoroughly
validate its fields, timestamp order, units, or coordinate conventions. Its
binary search assumes timestamps are ordered; interpolation needs distinct times.
Invalid data should be rejected or handled deliberately before rendering.

The C++ tests do not prove the browser's data path is valid. A future integration
would need a defined route from data loading through validation into rendering.
Neither a native C++ function nor its doctest executable runs automatically in
browser JavaScript.

## 14. Troubleshooting

| Symptom | First checks |
| --- | --- |
| Page not found | Start the HTTP server from the repository root; use the full `/web/phase1/` URL |
| Address already in use | Another server may already be running on port 8000 |
| Globe appears but no rocket | Wait for data/terrain loading; inspect browser Console and Network for missing JSON/GLB or decoder requests |
| Globe is smooth or imagery is missing | Check internet/service availability and token configuration; terrain fallback is intentional |
| New simulation changes nothing | The page reads the saved fixture, not `resources/sim_data/rocketpy_data.json` |
| Rocket has the old pivot | Check the centered model URL, rebuild the asset, and reload with a new cache-version suffix if necessary |
| Rocket points the wrong way | Check quaternion component order and body/model frame conventions |
| Rocket starts partly underground | The trajectory reference point is aligned to ground; the centered mesh extends below that reference |
| Flight jumps or spins | Check ordered timestamps, quaternion validity, and coordinate/unit conventions |

The current loader lacks a user-facing error panel and comprehensive request
status checks. A failed request may mainly be visible in the browser's developer
console. Terrain collision, stage separation driven by flight events, and a
changing center of mass are outside the scope of this replay guide.

## 15. How to explain this project accurately

You can describe it in your own words using these points:

> The browser replays a recorded RocketPy flight on a Cesium globe. Each record
> supplies position and a quaternion describing attitude. The page aligns the
> initial height with terrain, converts geographic positions into globe coordinates,
> and converts local attitude into Earth's coordinate frame. Cesium's clock drives
> position interpolation, while a callback uses quaternion SLERP for attitude.
> The rocket mesh has a separate estimated pivot offset so it rotates near its
> middle. My C++ function checks timestamp order, but it is not yet wired into
> this browser playback pipeline.

Questions you should be able to answer:

1. Does Launch run RocketPy? No; it starts the saved replay.
2. Does changing the trajectory move the launch marker? Yes; its location comes
   from the first record.
3. Does changing the model change the physics? No; the visible asset and physics
   model are separate.
4. Why use quaternions? They represent rotations and support smooth SLERP blending.
5. Why did the first pivot fix fail? An embedded root animation could reset it.
6. Is Y = 9.2 a measured center of mass? No; it is a model-specific visual estimate.
7. Are browser timestamps microseconds? No; they are seconds. The C++ sample uses
   microseconds.
8. Does a passing CTest run test Cesium? No; it tests the C++ executable.

## 16. Checking changes and ownership

For browser changes, reload the demo, check the developer console, launch a replay,
and inspect camera following, terrain alignment, and attitude at several times.
For pivot changes, check the model in flight; the ground view can hide part of a
centered model. A screenshot shows appearance at one instant, not a complete
validation of every attitude or physical frame convention.

The separate C++ workflow is:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

These commands do not build or verify the HTML demo.

At the time of writing, `web/`, `Cesium-1/`, and the pivot-generation script are
untracked in the local Git working tree. Local functionality does not imply those
assets are committed, published, or available to a teammate. Review which assets
belong in version control before sharing; the Cesium directory includes a large
third-party distribution.
