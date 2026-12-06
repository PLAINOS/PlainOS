#!/bin/bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=/dev/null
. /etc/os-release
[[ "$ID" == debian && "${VERSION_ID:-}" == 13 || "$ID" == plainos && "${DEBIAN_CODENAME:-${VERSION_CODENAME:-}}" == trixie ]] || { echo 'Use Debian 13 amd64.' >&2; exit 1; }
[[ "$(dpkg --print-architecture)" == amd64 ]] || exit 1
for cmd in cmake ninja cargo rustc g++ python3 lb debootstrap; do command -v "$cmd"; done
printf 'Development tools found. Install missing dependencies explicitly with:\n  sudo %s/scripts/install-dependencies.sh --confirm\n' "$root"
