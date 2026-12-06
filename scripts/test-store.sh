#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software ctest --test-dir "$root/build/plain-store" --output-on-failure
"$root/build/plain-store/store-integration"
"$root/build/plain-store/store-integration" --updates-only
# No mutation occurs above. The hello cycle is deliberately NOT part of default tests.
