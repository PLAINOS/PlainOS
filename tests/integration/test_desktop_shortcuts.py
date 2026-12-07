"""Tests de plain-desktop-shortcuts : sélection, sécurité et idempotence."""
from pathlib import Path
import os
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "scripts/plain-desktop-shortcuts"


def entry(name: str, extra: str = "", exec_line: str = "Exec=/usr/bin/true") -> str:
    return f"[Desktop Entry]\nType=Application\nName={name}\n{exec_line}\n{extra}\n"


class DesktopShortcutTests(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.base = Path(self._tmp.name)
        self.sources = self.base / "applications"
        self.sources.mkdir()
        self.desktop = self.base / "Desktop"
        self.home = self.base / "home"
        self.home.mkdir()

    def tearDown(self):
        self._tmp.cleanup()

    def run_script(self, *args: str) -> subprocess.CompletedProcess:
        env = {
            "PATH": os.environ.get("PATH", "/usr/bin:/bin"),
            "HOME": str(self.home),
            "PLAIN_SHORTCUTS_SOURCES": str(self.sources),
            "PLAIN_SHORTCUTS_DESKTOP": str(self.desktop),
        }
        return subprocess.run(["python3", str(SCRIPT), *args], env=env,
                              capture_output=True, text=True, timeout=30)

    def write_source(self, name: str, content: str) -> Path:
        path = self.sources / name
        path.write_text(content, encoding="utf-8")
        return path

    def test_copies_visible_applications_only(self):
        self.write_source("good.desktop", entry("Good"))
        self.write_source("hidden.desktop", entry("Hidden", "Hidden=true"))
        self.write_source("nodisplay.desktop", entry("NoDisplay", "NoDisplay=true"))
        self.write_source("noexec.desktop", "[Desktop Entry]\nType=Application\nName=X\n")
        self.write_source("link.desktop", entry("Link", "Type=Link"))
        self.write_source("plain-desktop-shortcuts.desktop", entry("Self"))
        result = self.run_script()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue((self.desktop / "good.desktop").is_file())
        for name in ["hidden", "nodisplay", "noexec", "link", "plain-desktop-shortcuts"]:
            self.assertFalse((self.desktop / f"{name}.desktop").exists(), name)

    def test_never_overwrites_user_file(self):
        self.write_source("app.desktop", entry("System"))
        self.desktop.mkdir()
        user_file = self.desktop / "app.desktop"
        user_file.write_text("mine", encoding="utf-8")
        self.run_script()
        self.assertEqual(user_file.read_text(encoding="utf-8"), "mine")

    def test_idempotent(self):
        self.write_source("app.desktop", entry("App"))
        self.run_script()
        first = sorted(p.name for p in self.desktop.iterdir())
        self.run_script()
        self.assertEqual(sorted(p.name for p in self.desktop.iterdir()), first)

    def test_never_executes_launcher_content(self):
        marker = self.base / "pwned"
        self.write_source("evil.desktop",
                          entry("Evil", exec_line=f"Exec=/bin/sh -c 'touch {marker}'"))
        self.run_script()
        self.assertTrue((self.desktop / "evil.desktop").is_file())
        self.assertFalse(marker.exists())

    def test_skips_symlinked_source(self):
        real = self.base / "real.desktop"
        real.write_text(entry("Real"), encoding="utf-8")
        (self.sources / "link.desktop").symlink_to(real)
        self.run_script()
        self.assertFalse((self.desktop / "link.desktop").exists())

    def test_invalid_utf8_is_skipped_without_crash(self):
        (self.sources / "bad.desktop").write_bytes(b"[Desktop Entry]\nName=\xff\xfe\nExec=x\n")
        self.write_source("ok.desktop", entry("Ok"))
        result = self.run_script()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue((self.desktop / "ok.desktop").is_file())
        self.assertFalse((self.desktop / "bad.desktop").exists())

    def test_default_run_exits_without_watch(self):
        result = self.run_script()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue(self.desktop.is_dir())


if __name__ == "__main__":
    unittest.main()
