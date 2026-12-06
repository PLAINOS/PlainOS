#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"
cargo test --workspace --locked --offline
QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software ctest --test-dir build/native --output-on-failure
python3 -m unittest discover -s tests/integration -v
