#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
"$root/scripts/build-store.sh"
mkdir -p "$root/artifacts"
(cd "$root/build/plain-store" && cpack -G DEB -B "$root/build/store-package")
cp "$root/build/store-package/"plain-store_*.deb "$root/artifacts/"
(cd "$root/artifacts" && sha256sum plain-store_*.deb > plain-store.SHA256SUMS)
