#!/bin/sh
# Usage: ./run.sh /path/to/Mai-Core-V2.5 [output.png]
# Needs: g++ (C++17) and Python 3 with Pillow (pip install pillow)
set -e
PROJECT="${1:?usage: ./run.sh /path/to/project [output.png]}"
OUT="${2:-preview.png}"
HERE="$(cd "$(dirname "$0")" && pwd)"
g++ -std=c++17 -w -ffunction-sections -fdata-sections -Wl,--gc-sections -DESP_ARDUINO_VERSION_MAJOR=3 -I"$HERE/stubs" -I"$PROJECT" "$HERE/harness.cpp" -o "$HERE/harness"
"$HERE/harness" > "$HERE/frames.txt"
cd "$HERE" && python3 render.py "$OUT"
echo "wrote $OUT"
