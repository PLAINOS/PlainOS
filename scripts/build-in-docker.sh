#!/usr/bin/env bash
# Construit l'ISO PlainOS depuis N'IMPORTE QUEL Linux/WSL/macOS ayant Docker,
# sans installer Debian 13. Usage : scripts/build-in-docker.sh [desktop|lite|minimal]
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
variant="${1:-desktop}"
command -v docker >/dev/null || { echo 'Docker est requis (https://docs.docker.com/get-docker/).' >&2; exit 1; }
docker run --rm --privileged -v "$root":/src -w /src debian:trixie bash -euxc "
  apt-get update
  apt-get install -y --no-install-recommends live-build debootstrap xorriso squashfs-tools \
    debian-archive-keyring ca-certificates git python3 dpkg-dev syslinux syslinux-common \
    isolinux grub-efi-amd64-bin grub-pc-bin mtools dosfstools zstd
  if [ $variant = desktop ]; then
    apt-get install -y --no-install-recommends build-essential cmake ninja-build pkg-config file \
      qt6-base-dev qt6-declarative-dev qt6-tools-dev qt6-tools-dev-tools qt6-svg-dev libxkbcommon-dev \
      libpackagekitqt6-dev libappstreamqt-dev libflatpak-dev
    scripts/package-store.sh
  fi
  scripts/build-iso.sh --confirm-build $variant amd64
"
echo "ISO : $root/artifacts/$variant/amd64/PlainOS-${variant^}-AMD64.iso"
