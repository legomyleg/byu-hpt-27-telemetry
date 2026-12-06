"""Create a pivot-adjusted GLB while preserving its meshes and animations."""

import json
from pathlib import Path
import struct


def main():
    project = Path(__file__).resolve().parents[1]
    source = project / "Cesium-1/Explorer Jupiter-C Rocket.glb"
    target = project / "Cesium-1/Explorer Jupiter-C Rocket-centered.glb"
    raw = source.read_bytes()
    magic, version, total = struct.unpack_from("<4sII", raw)
    assert magic == b"glTF" and version == 2 and total == len(raw)
    size, kind = struct.unpack_from("<II", raw, 12)
    assert kind == 0x4E4F534A
    model = json.loads(raw[20:20 + size])

    # Local Y bounds are approximately 1.36..18.83. Y=9.2 is slightly
    # below their midpoint. An unanimated parent keeps this offset intact
    # when the model's embedded animations update their original nodes.
    for scene in model["scenes"]:
        parent_index = len(model["nodes"])
        model["nodes"].append({
            "name": "EstimatedCenterOfMassPivot",
            "translation": [0.0, -9.2, 0.0],
            "children": scene["nodes"],
        })
        scene["nodes"] = [parent_index]

    encoded = json.dumps(model, separators=(",", ":")).encode()
    encoded += b" " * (-len(encoded) % 4)
    remainder = raw[20 + size:]
    output = struct.pack("<4sII", magic, version, 20 + len(encoded) + len(remainder))
    output += struct.pack("<II", len(encoded), kind) + encoded + remainder
    target.write_bytes(output)
    print(f"Created {target.name} with an unanimated Y=-9.2 pivot offset")


if __name__ == "__main__":
    main()
