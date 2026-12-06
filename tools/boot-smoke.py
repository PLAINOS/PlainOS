#!/usr/bin/env python3
"""Boot an actual ISO via QEMU. No disks are attached; no host changes occur."""
import argparse, subprocess, pathlib, time, sys
p=argparse.ArgumentParser()
p.add_argument('iso', type=pathlib.Path)
p.add_argument('--firmware', choices=['bios','uefi'], default='bios')
p.add_argument('--timeout', type=int, default=240)
p.add_argument('--log', type=pathlib.Path, default=pathlib.Path('artifacts/boot.log'))
a=p.parse_args()
if not a.iso.is_file(): p.error('ISO does not exist')
a.log.parent.mkdir(parents=True,exist_ok=True)
cmd=['qemu-system-x86_64','-machine','q35,accel=kvm:tcg','-m','2048','-smp','2',
     '-cdrom',str(a.iso.resolve()),'-boot','d','-display','none','-serial','stdio',
     '-monitor','none','-nic','none','-no-reboot']
if a.firmware == 'uefi':
    firmware=next((pathlib.Path(f) for f in ['/usr/share/OVMF/OVMF_CODE_4M.fd','/usr/share/edk2/x64/OVMF_CODE.4m.fd'] if pathlib.Path(f).exists()),None)
    if firmware is None: p.error('OVMF firmware not found')
    cmd+=['-drive',f'if=pflash,format=raw,readonly=on,file={firmware}']
with a.log.open('wb') as log:
    proc=subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT)
    try:
        end=time.monotonic()+a.timeout
        while time.monotonic()<end and proc.poll() is None:
            if b'PLAINOS_DEBIAN_BOOT_OK version=' in a.log.read_bytes():
                print(f'PASS: actual {a.firmware} ISO boot; serial evidence: {a.log}');sys.exit(0)
            time.sleep(0.5)
        tail=a.log.read_bytes()[-2500:].decode(errors='replace');print('--- last console output ---\n'+tail,file=sys.stderr);print(f'FAIL: no boot marker; inspect {a.log}',file=sys.stderr);sys.exit(1)
    finally:
        if proc.poll() is None:
            proc.terminate()
            try: proc.wait(timeout=10)
            except subprocess.TimeoutExpired: proc.kill();proc.wait()
