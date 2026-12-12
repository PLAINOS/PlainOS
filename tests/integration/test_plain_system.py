"""Check diagnostic dispatch without consulting or changing the host."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / 'scripts/system/plain-system'


class SystemTests(unittest.TestCase):
    def test_dispatch_is_read_only_and_fixed(self):
        with tempfile.TemporaryDirectory() as tmp:
            log = Path(tmp) / 'calls'
            for name in ('systemctl', 'lsusb', 'apt'):
                p = Path(tmp) / name
                p.write_text('#!/bin/bash\nprintf "%s\\n" "' + name + ' $*" >> "$CALLS"\n')
                p.chmod(0o755)
            env = dict(os.environ, PATH=tmp + ':' + os.environ['PATH'], CALLS=str(log))
            for command in ('usb', 'services', 'updates', 'firewall'):
                result = subprocess.run(['bash', str(SCRIPT), command], env=env, capture_output=True, text=True)
                self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(log.read_text().splitlines(), [
                'lsusb ', 'systemctl list-units --type=service --all --no-pager',
                'apt list --upgradable', 'systemctl status nftables.service --no-pager'])
            result = subprocess.run(['bash', str(SCRIPT), 'services', 'stop'], env=env, capture_output=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertEqual(len(log.read_text().splitlines()), 4)


if __name__ == '__main__': unittest.main()
