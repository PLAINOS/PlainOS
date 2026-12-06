#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=/dev/null
. /etc/os-release
host_arch="$(dpkg --print-architecture)"
[[ ( "$ID" == debian && "${VERSION_ID:-}" == 13 || "$ID" == plainos && "${DEBIAN_CODENAME:-${VERSION_CODENAME:-}}" == trixie ) && ( "$host_arch" == amd64 || "$host_arch" == arm64 ) ]] || { echo 'Build on Debian 13 amd64 or arm64.' >&2; exit 1; }
cmake -S "$root/apps/plain-store" -B "$root/build/plain-store" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=/usr
cmake --build "$root/build/plain-store" --parallel "${PLAIN_BUILD_JOBS:-2}"
