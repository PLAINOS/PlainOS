#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
stage="${1:-$root/debian-live}"
[[ -d "$stage/config/package-lists" && -f "$stage/auto/config" ]] || { echo 'Expected a Debian live-build configuration.' >&2; exit 2; }

host_arch="$(dpkg --print-architecture)"
[[ "$host_arch" == amd64 || "$host_arch" == arm64 ]] || { echo "Unsupported native architecture: $host_arch" >&2; exit 2; }
deb="$root/artifacts/plain-store_0.3.0-1_${host_arch}.deb"
[[ -f "$deb" ]] || { echo "Build the Plain Store ${host_arch} DEB first with scripts/package-store.sh." >&2; exit 1; }
[[ "$(dpkg-deb -f "$deb" Package)" == plain-store && "$(dpkg-deb -f "$deb" Architecture)" == "$host_arch" ]] || { echo 'Plain Store package metadata does not match the host architecture.' >&2; exit 1; }

mkdir -p "$stage/config/packages.chroot"
for existing in "$stage/config/packages.chroot/"plain-store_*.deb; do
    [[ -e "$existing" ]] || continue
    existing_arch="$(dpkg-deb -f "$existing" Architecture 2>/dev/null || true)"
    if [[ "$existing_arch" != "$host_arch" ]]; then
        echo "Refusing to overwrite/remove staged package for $existing_arch: $existing" >&2
        echo "Inspect and remove it explicitly before staging the ${host_arch} package." >&2
        exit 2
    fi
    if [[ "$existing" != "$stage/config/packages.chroot/$(basename "$deb")" ]]; then
        echo "Inspect and explicitly remove the obsolete staged package first: $existing" >&2
        exit 2
    fi
done
dest="$stage/config/packages.chroot/$(basename "$deb")"
if [[ -e "$dest" ]] && ! cmp -s "$deb" "$dest"; then
    echo "The staged DEB differs: inspect $dest before replacing it explicitly." >&2
    exit 2
fi
cp --no-clobber "$deb" "$stage/config/packages.chroot/"
printf 'Staged %s for %s; no host package was installed. Rebuild the ISO in a fresh generated workspace.\\n' "$deb" "$host_arch"
