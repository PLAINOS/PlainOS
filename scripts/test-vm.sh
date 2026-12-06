#!/usr/bin/env bash
# Test de démarrage sans clé USB : QEMU monte l'ISO comme un CD virtuel.
#   scripts/test-vm.sh [chemin.iso]          -> test automatique (sortie PASS/FAIL, console série)
#   scripts/test-vm.sh [chemin.iso] --gui    -> ouvre une fenêtre pour voir le bureau
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
iso="${1:-$root/artifacts/desktop/amd64/PlainOS-Desktop-AMD64.iso}"
[[ -f "$iso" ]] || { echo "ISO introuvable : $iso" >&2; exit 1; }
if [[ "${2:-}" == --gui ]]; then
  exec qemu-system-x86_64 -m 4096 -smp 2 -cdrom "$iso" -boot d -vga virtio -display gtk \
    $( [[ -w /dev/kvm ]] && echo -enable-kvm -cpu host )
fi
exec python3 "$root/tools/boot-smoke.py" "$iso" --timeout "${TIMEOUT:-420}"
