#!/usr/bin/env bash
set -euo pipefail
for path in /etc/os-release /proc/meminfo /proc/loadavg; do
    printf '\n--- %s ---\n' "$path"; cat "$path"
done
if command -v systemctl >/dev/null && [[ -d /run/systemd/system ]]; then
    systemctl --failed --no-pager
fi
