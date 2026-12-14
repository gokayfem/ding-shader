#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
"${ZIG:-zig}" c++ -target wasm32-wasi -mexec-model=reactor -std=c++17 -O3 -fno-rtti -fno-exceptions -DNDEBUG -Wl,--strip-all -Wl,--export=frame -Wl,--export=data_ptr -Wl,--export=scene -Wl,--export=batches rig/scene.cpp -o scene.wasm
