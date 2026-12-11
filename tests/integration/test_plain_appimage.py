"""Tests AppImage : uniquement des fichiers factices dans un répertoire temporaire."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / "scripts/system/plain-appimage"


class PlainAppImageTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.home = Path(self.temp.name)
        self.source = self.home / "demo.AppImage"
        self.source.write_bytes(b"\x7fELF" + b"\x00" * 4 + b"AI\x02" + b"fake-payload")
        self.source.chmod(0o755)

    def run_cli(self, *args, answer=""):
        env = os.environ.copy()
        env["HOME"] = str(self.home)
        return subprocess.run(
            ["python3", str(SCRIPT), *map(str, args)],
            input=answer, text=True, capture_output=True, env=env,
        )

    def test_rejects_non_appimage(self):
        other = self.home / "not-appimage"
        other.write_bytes(b"not an executable")
        other.chmod(0o755)
        result = self.run_cli("install", other, answer="oui\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((self.home / ".local/opt/plain-appimages").exists())

    def test_install_cancelled_without_copy(self):
        result = self.run_cli("install", self.source, answer="non\n")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertFalse((self.home / ".local/opt/plain-appimages").exists())

    def test_install_and_remove(self):
        result = self.run_cli("install", self.source, answer="oui\n")
        self.assertEqual(result.returncode, 0, result.stderr)
        apps = self.home / ".local/share/applications"
        entries = list(apps.glob("plain-appimage-*.desktop"))
        self.assertEqual(len(entries), 1)
        self.assertIn("X-PlainOS-AppImage=true", entries[0].read_text())
        result = self.run_cli("remove", entries[0].name)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertFalse(entries[0].exists())
        self.assertFalse(list((self.home / ".local/opt/plain-appimages").glob("*.AppImage")))

    def test_refuses_symlink(self):
        link = self.home / "link.AppImage"
        link.symlink_to(self.source)
        result = self.run_cli("install", link, answer="oui\n")
        self.assertNotEqual(result.returncode, 0)


if __name__ == "__main__":
    unittest.main()
