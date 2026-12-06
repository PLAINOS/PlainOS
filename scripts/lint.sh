#!/bin/bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"
find scripts tools system/scripts debian-live -type f \( -name '*.sh' -o -path '*/auto/*' -o -name '*.hook.chroot' \) -print0 | xargs -0 -r shellcheck
python3 - <<'PY'
import pathlib, tomllib, xml.etree.ElementTree as ET
for p in pathlib.Path('config').glob('*.toml'): tomllib.loads(p.read_text())
for p in pathlib.Path('branding').rglob('*.svg'): ET.parse(p)
print('TOML and SVG validation OK')
PY
