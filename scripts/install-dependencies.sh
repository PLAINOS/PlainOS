#!/bin/bash
set -euo pipefail
[[ "${1:-}" == --confirm ]] || { echo 'Usage: sudo scripts/install-dependencies.sh --confirm'; exit 2; }
[[ "$EUID" == 0 ]] || { echo 'Run using sudo after reviewing this script.'; exit 2; }
# shellcheck source=/dev/null
. /etc/os-release
[[ "$ID" == debian && "${VERSION_ID:-}" == 13 || "$ID" == plainos && "${DEBIAN_CODENAME:-${VERSION_CODENAME:-}}" == trixie ]] || { echo 'Debian 13 is required.' >&2; exit 1; }
apt-get update
apt-get install --no-install-recommends \
  build-essential cmake ninja-build rustc cargo qt6-base-dev qt6-declarative-dev \
  qt6-tools-dev-tools qt6-svg-dev qml6-module-qtcore qml6-module-qttest qml6-module-qtquick qml6-module-qtquick-controls \
  qml6-module-qtquick-layouts qml6-module-qtquick-window qml6-module-qtqml-workerscript \
  qml6-module-qtquick-templates python3 python3-cairosvg shellcheck \
  libpackagekitqt6-dev libappstreamqt-dev libflatpak-dev qt6-tools-dev qt6-svg-plugins libxkbcommon-dev clang-format desktop-file-utils \
  packagekit packagekit-tools appstream flatpak polkitd \
  live-build debootstrap debian-archive-keyring xorriso squashfs-tools zstd \
  isolinux syslinux-common grub-pc-bin grub-efi-amd64-bin mtools dosfstools \
  qemu-system-x86 ovmf fakeroot dpkg-dev
