"""Validate package-inspection dispatch without accessing host package state."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / 'scripts/system/plain-pkg'


class PlainPkgTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.log = Path(self.tmp.name) / 'calls'
        for name in ('apt-cache', 'apt-get', 'apt'):
            tool = Path(self.tmp.name) / name
            tool.write_text('#!/bin/bash\nprintf "%s\\n" "' + name + ' $*" >> "$CALLS"\n')
            tool.chmod(0o755)
        self.env = dict(os.environ, PATH=self.tmp.name + ':' + os.environ['PATH'], CALLS=str(self.log))

    def run_cmd(self, *args):
        return subprocess.run(['bash', str(SCRIPT), *args], env=self.env, capture_output=True, text=True)

    def test_inspection_dispatch(self):
        for args in [('search', 'vlc'), ('info', 'vlc'), ('depends', 'vlc'),
                     ('plan', 'vlc', 'libgl1:amd64'), ('updates',)]:
            result = self.run_cmd(*args)
            self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(self.log.read_text().splitlines(), [
            'apt-cache search -- vlc', 'apt-cache policy -- vlc', 'apt-cache show -- vlc',
            'apt-cache depends -- vlc', 'apt-get --simulate --no-remove install -- vlc libgl1:amd64',
            'apt list --upgradable'])

    def test_rejects_options_and_unexpected_arguments(self):
        for args in [('plan', '--allow-unauthenticated'), ('search', '--help'),
                     ('info', 'vlc;id'), ('updates', 'extra'), ('plan',), ('history', 'extra')]:
            self.assertNotEqual(self.run_cmd(*args).returncode, 0, args)
        self.assertFalse(self.log.exists())

    def test_all_image_variants_stage_tool_and_docs(self):
        build = (ROOT / 'scripts/build-iso.sh').read_text()
        self.assertIn('scripts/system/plain-pkg', build)
        self.assertIn('usr/share/doc/plainos/APPROCHE-MODULAIRE.md', build)


if __name__ == '__main__': unittest.main()
