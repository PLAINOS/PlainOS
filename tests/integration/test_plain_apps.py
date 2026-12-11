"""Exercise the optional app launcher without invoking real APT or sudo."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / 'scripts/system/plain-apps'


class PlainAppsTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.log = Path(self.tmp.name) / 'calls'
        for tool in ('apt-get', 'sudo'):
            path = Path(self.tmp.name) / tool
            path.write_text('#!/bin/bash\nprintf "%s\\n" "' + tool + ' $*" >> "$CALL_LOG"\n')
            path.chmod(0o755)
        self.env = dict(os.environ, PATH=self.tmp.name + ':' + os.environ['PATH'], CALL_LOG=str(self.log))

    def run_tool(self, *args):
        return subprocess.run(['bash', str(SCRIPT), *args], env=self.env, text=True,
                              capture_output=True, stdin=subprocess.DEVNULL)

    def calls(self):
        return self.log.read_text() if self.log.exists() else ''

    def test_preview_simulates_selected_packages_only(self):
        result = self.run_tool('preview', 'vlc', 'obs', 'kdeconnect')
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(self.calls(), 'apt-get --simulate --no-remove install -- vlc obs-studio kdeconnect\n')

    def test_unknown_or_option_like_name_never_reaches_apt(self):
        for name in ('--allow-unauthenticated', 'bad', '../vlc'):
            self.assertNotEqual(self.run_tool('install', name).returncode, 0)
        self.assertEqual(self.calls(), '')

    def test_install_requires_interactive_confirmation(self):
        result = self.run_tool('install', 'vlc')
        self.assertNotEqual(result.returncode, 0)
        self.assertEqual(self.calls(), 'apt-get --simulate --no-remove install -- vlc\n')

    def test_list_does_not_invoke_apt(self):
        self.assertEqual(self.run_tool('list').returncode, 0)
        self.assertEqual(self.calls(), '')


if __name__ == '__main__':
    unittest.main()
