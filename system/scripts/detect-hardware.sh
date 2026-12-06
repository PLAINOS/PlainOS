#!/usr/bin/env bash
set -euo pipefail
uname -srmo
command -v lscpu >/dev/null && lscpu
command -v lsblk >/dev/null && lsblk -o NAME,TYPE,SIZE,FSTYPE,MOUNTPOINTS
command -v lspci >/dev/null && lspci -k
