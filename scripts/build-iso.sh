#!/bin/bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
[[ "${1:-}" == --confirm-build ]] || { echo 'Usage: sudo scripts/build-iso.sh --confirm-build [minimal|lite|desktop] [amd64|arm64]'; exit 2; }
variant="${2:-desktop}"
arch="${3:-amd64}"
[[ "$variant" == minimal || "$variant" == desktop || "$variant" == lite ]] || exit 2
[[ "$arch" == amd64 || "$arch" == arm64 ]] || { echo 'Architectures prises en charge : amd64, arm64'; exit 2; }
[[ "$EUID" == 0 ]] || { echo 'live-build nécessite des privilèges administrateur.' >&2; exit 1; }
. /etc/os-release
host_arch="$(dpkg --print-architecture)"
[[ "$ID" == debian && "$VERSION_ID" == 13 ]] || { echo 'Construire depuis Debian 13 Trixie.' >&2; exit 1; }
[[ "$host_arch" == "$arch" ]] || { echo "Construction native requise : hôte $host_arch, cible $arch. Utilise une machine Debian $arch (ou une chaîne de cross-build QEMU validée)." >&2; exit 1; }
command -v lb >/dev/null || { echo 'Installe live-build et ses dépendances.' >&2; exit 1; }
work="$root/build/live-$variant-$arch"
mkdir -p "$root/artifacts/$variant/$arch" "$work"
# live-build caches package lists, chroots and staged sources. Reusing them can
# silently ship an old image after a source or package update.
if [[ -e "$work/.plainos-generated-build" ]]; then
    echo "Espace de construction existant : $work" >&2
    echo "Supprime ce dossier de construction uniquement, puis relance pour reconstruire avec les sources et paquets actuels." >&2
    exit 1
fi
if [[ ! -e "$work/.plainos-generated-build" ]]; then
    [[ -z "$(ls -A "$work")" ]] || { echo 'Refus de remplacer un dossier existant.' >&2; exit 2; }
    cp -a "$root/debian-live/auto" "$root/debian-live/config" "$work/"
    touch "$work/.plainos-generated-build"
    if [[ "$variant" != desktop ]]; then
        mv "$work/config/package-lists/plainos-extras.list.chroot" "$work/config/plainos-extras.list.disabled"
    fi
    if [[ "$variant" == minimal ]]; then
        mv "$work/config/package-lists/plainos-desktop.list.chroot" "$work/config/plainos-desktop.list.disabled"
        mv "$work/config/package-lists/plainos-desktop-lite.list.chroot" "$work/config/plainos-desktop-lite.list.disabled"
    elif [[ "$variant" == lite ]]; then
        mv "$work/config/package-lists/plainos-desktop.list.chroot" "$work/config/plainos-desktop.list.disabled"
        install -Dm644 "$root/debian-live/config/package-lists/plainos-desktop-lite.list.chroot" "$work/config/package-lists/plainos-desktop-lite.list.chroot"
    else
        mv "$work/config/package-lists/plainos-desktop-lite.list.chroot" "$work/config/plainos-desktop-lite.list.disabled"
        "$root/scripts/stage-desktop.sh" --target "$work/config/includes.chroot"
        install -Dm644 "$root/desktop/session/kdeglobals" "$work/config/includes.chroot/etc/xdg/kdeglobals"
        install -Dm644 "$root/desktop/session/plasmarc" "$work/config/includes.chroot/etc/xdg/plasmarc"
        # Raccourcis automatiques : copies des lanceurs installés sur le Bureau (variante desktop uniquement).
        install -Dm755 "$root/scripts/plain-desktop-shortcuts" "$work/config/includes.chroot/usr/local/bin/plain-desktop-shortcuts"
        install -Dm644 "$root/debian-live/config/includes.chroot/etc/xdg/autostart/plain-desktop-shortcuts.desktop" "$work/config/includes.chroot/etc/xdg/autostart/plain-desktop-shortcuts.desktop"
        "$root/scripts/stage-extras.sh" "$work/config/includes.chroot"
        for deb in "$root"/artifacts/plain-store_*_"$arch".deb; do
            [[ -e "$deb" ]] || { echo 'Plain Store absent : lancer scripts/package-store.sh.' >&2; exit 1; }
            install -Dm644 "$deb" "$work/config/includes.chroot_before_packages/opt/plainos-pkgs/$(basename "$deb")"
        done
    fi
    install -Dm755 "$root/scripts/system/plain-pkg" "$work/config/includes.chroot/usr/local/bin/plain-pkg"
    install -Dm755 "$root/scripts/system/plain-backup" "$work/config/includes.chroot/usr/local/bin/plain-backup"
    install -Dm644 "$root/docs/system/APPROCHE-MODULAIRE.md" "$work/config/includes.chroot/usr/share/doc/plainos/APPROCHE-MODULAIRE.md"
    install -Dm644 "$root/docs/system/SAUVEGARDE.md" "$work/config/includes.chroot/usr/share/doc/plainos/SAUVEGARDE.md"
    install -Dm644 "$root/docs/system/PERFORMANCES.md" "$work/config/includes.chroot/usr/share/doc/plainos/PERFORMANCES.md"
    install -Dm755 "$root/scripts/plain-game" "$work/config/includes.chroot/usr/local/bin/plain-game"
    install -Dm755 "$root/scripts/plain-driver-update" "$work/config/includes.chroot/usr/local/bin/plain-driver-update"
    sed -i "s/^linux-image-amd64$/linux-image-$arch/" "$work/config/package-lists/plainos-base.list.chroot"
fi

# Never feed a DEB for the wrong CPU architecture into live-build.
# Only the disposable generated workspace is changed; source artifacts stay untouched.
for staged_deb in "$work"/config/packages.chroot/plain-store_*.deb; do
    [[ -e "$staged_deb" ]] || continue
    staged_arch="$(dpkg-deb -f "$staged_deb" Architecture 2>/dev/null || true)"
    if [[ "$staged_arch" != "$arch" ]]; then
        echo "Skipping staged Plain Store DEB for $staged_arch in the $arch image."
        rm -- "$staged_deb"
    fi
done

export PLAINOS_ARCH="$arch"
if [[ "$arch" == arm64 ]]; then export PLAINOS_BOOTLOADERS="grub-efi"; else export PLAINOS_BOOTLOADERS="syslinux grub-efi"; fi
unshare --mount --propagation private bash -euo pipefail -c 'cd "$1"; lb config; lb build' bash "$work"
mapfile -t built_isos < <(find "$work" -maxdepth 1 -type f -name '*.iso' -print)
(( ${#built_isos[@]} > 0 )) || { echo 'live-build finished without producing an ISO; refusing to publish checksums.' >&2; exit 1; }
for iso in "${built_isos[@]}"; do
    cp --reflink=auto "$iso" "$root/artifacts/$variant/$arch/"
done
find "$work" -maxdepth 1 -type f -name '*.packages' -exec cp {} "$root/artifacts/$variant/$arch/" \;
[[ -f "$work/chroot/usr/share/plainos/package-manifest.tsv" ]] || { echo 'Package manifest missing from live chroot.' >&2; exit 1; }
cp "$work/chroot/usr/share/plainos/package-manifest.tsv" "$root/artifacts/$variant/$arch/image-packages.tsv"
# Stable, predictable name matching the documentation: PlainOS-<Variant>-<ARCH>.iso
for iso in "$root/artifacts/$variant/$arch"/*.iso; do
    pretty="PlainOS-${variant^}-${arch^^}.iso"
    [[ "$(basename "$iso")" == "$pretty" ]] || mv -f "$iso" "$root/artifacts/$variant/$arch/$pretty"
    break
done
(cd "$root/artifacts/$variant/$arch" && sha256sum ./*.iso > SHA256SUMS)
echo "ISO produite dans artifacts/$variant/$arch/ — vérifier SHA256SUMS et tester en VM avant toute installation."
