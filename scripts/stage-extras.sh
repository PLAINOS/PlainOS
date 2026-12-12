#!/usr/bin/env bash
# Copie les extras de la variante desktop dans l'arborescence de l'image.
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
target="${1:?Usage: stage-extras.sh DOSSIER}"
[[ "$(realpath -m -- "$target")" != / ]] || exit 2

for tool in plain-welcome plain-open-exe plain-open-deb plain-apps plain-update-check plain-update-ui plain-system plain-performance; do
    install -Dm755 "$root/scripts/system/$tool" "$target/usr/local/bin/$tool"
done
install -Dm755 "$root/scripts/system/plain-setup-gaming" "$target/usr/local/sbin/plain-setup-gaming"
install -Dm644 "$root/desktop/systemd/plain-update-check.service" "$target/usr/lib/systemd/user/plain-update-check.service"
install -Dm644 "$root/desktop/systemd/plain-update-check.timer" "$target/usr/lib/systemd/user/plain-update-check.timer"
mkdir -p "$target/etc/systemd/user/timers.target.wants"
ln -sfn /usr/lib/systemd/user/plain-update-check.timer "$target/etc/systemd/user/timers.target.wants/plain-update-check.timer"

for file in Main.qml metadata.desktop background.png logo.svg; do
    install -Dm644 "$root/desktop/sddm/plainos/$file" "$target/usr/share/sddm/themes/plainos/$file"
done
mkdir -p "$target/etc/sddm.conf.d" "$target/etc/xdg/autostart" "$target/usr/share/applications"
printf '[Theme]\nCurrent=plainos\n' > "$target/etc/sddm.conf.d/10-plainos.conf"

entry() { printf '[Desktop Entry]\nType=Application\n%s\n' "$2" > "$1"; }
apps="$target/usr/share/applications"
entry "$apps/plain-update-ui.desktop" $'Name=Vérifier les releases PlainOS\nComment=Vérification GitHub en lecture seule\nExec=plain-update-ui\nIcon=system-software-update\nCategories=System;'
entry "$apps/plain-welcome.desktop" $'Name=Bienvenue sur PlainOS\nExec=plain-welcome\nIcon=plainos\nCategories=System;'
entry "$apps/plain-open-exe.desktop" $'Name=Programme Windows\nExec=plain-open-exe %f\nIcon=wine\nNoDisplay=true\nMimeType=application/x-ms-dos-executable;application/x-msdownload;application/vnd.microsoft.portable-executable;application/x-msi;application/x-ms-ne-executable;'
entry "$apps/plain-open-deb.desktop" $'Name=Installer le paquet\nExec=plain-open-deb %f\nIcon=system-software-install\nNoDisplay=true\nMimeType=application/vnd.debian.binary-package;application/x-deb;'
entry "$target/etc/xdg/autostart/plain-welcome.desktop" $'Name=Bienvenue sur PlainOS\nExec=plain-welcome --autostart\nOnlyShowIn=KDE;'

{
    echo '[Default Applications]'
    for type in application/x-ms-dos-executable application/x-msdownload application/vnd.microsoft.portable-executable application/x-msi application/x-ms-ne-executable; do
        echo "$type=plain-open-exe.desktop"
    done
    for type in application/vnd.debian.binary-package application/x-deb; do
        echo "$type=plain-open-deb.desktop"
    done
} > "$target/etc/xdg/mimeapps.list"
printf '[Formats]\nLANG=fr_FR.UTF-8\n[Translations]\nLANGUAGE=fr\n' > "$target/etc/xdg/plasma-localerc"

# Animations des fenêtres (visibles seulement avec l'accélération graphique).
printf '[Plugins]\nwobblywindowsEnabled=true\nmagiclampEnabled=true\nsquashEnabled=false\n' > "$target/etc/xdg/kwinrc"
# Pas d'indexation des fichiers en arrière-plan : moins de mémoire et de disque.
printf '[Basic Settings]\nIndexing-Enabled=false\n' > "$target/etc/xdg/baloofilerc"
# NetworkManager gère aussi les cartes déclarées par l'installateur.
mkdir -p "$target/etc/NetworkManager/conf.d"
printf '[ifupdown]\nmanaged=true\n' > "$target/etc/NetworkManager/conf.d/10-plainos.conf"
