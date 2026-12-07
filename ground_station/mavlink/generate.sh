#!/usr/bin/env bash
# Regenerates the MAVLink C headers from our dialect (message_definitions/hpt.xml).
#
# Run this whenever hpt.xml changes. The output (mavlink/generated/c) is kept in
# the repo so that building the C++ code never requires Python. The same
# generated headers will later be used by the STM32 flight computer firmware.
#
# Requires the project's Python venv with pymavlink:
#   python3 -m venv .venv && .venv/bin/pip install pymavlink lxml
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
PY="${HERE}/../.venv/bin/python"
OUT="${HERE}/generated/c"

rm -rf "${OUT}"
"${PY}" -m pymavlink.tools.mavgen \
    --lang=C \
    --wire-protocol=2.0 \
    --output="${OUT}" \
    "${HERE}/message_definitions/hpt.xml"

echo "Generated MAVLink C headers in ${OUT}"
