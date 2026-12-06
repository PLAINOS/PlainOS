#!/usr/bin/env bash
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
usage() { echo "Usage: $0 --target DIRECTORY | --user --confirm" >&2; exit 2; }
[[ $# -eq 2 ]] || usage
case "$1" in
 --target)
  [[ -n "$2" && "$2" != / ]] || usage
  destination="$(realpath -m -- "$2")/usr/share"
  # Staging must never write system paths or implicitly become a real installation.
  [[ "$destination" == "$root"/* || "$destination" == /home/user/* ]] || { echo 'Use a workspace directory for staging.' >&2; exit 2; }
  ;;
 --user)
  [[ "$2" == --confirm && "$EUID" -ne 0 ]] || usage
  destination="${XDG_DATA_HOME:-$HOME/.local/share}"
  ;;
 *) usage ;;
esac
python3 - "$root" "$destination" <<'PY'
import pathlib,sys,shutil
root=pathlib.Path(sys.argv[1]);dest=pathlib.Path(sys.argv[2])
files=[]
for directory in ['color-schemes','plasma','wallpapers','icons']:
 for source in (root/'desktop'/directory).rglob('*'):
  if source.is_file():
   target=dest/source.relative_to(root/'desktop')
   # Refuse symlinks anywhere in the destination path.
   if any(p.is_symlink() for p in [target,*target.parents]):raise SystemExit('Refusing symlink: '+str(target))
   if target.exists() and (not target.is_file() or source.read_bytes()!=target.read_bytes()):raise SystemExit('Refusing to replace existing different file: '+str(target))
   files.append((source,target))
for source,target in files:
 target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(source,target)
print(f'{len(files)} desktop assets copied into {dest}. No session settings changed.')
PY
