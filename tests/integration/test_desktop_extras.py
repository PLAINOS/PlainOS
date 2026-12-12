"""Extras de la variante desktop : fichiers déposés dans l'image."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


class DesktopExtrasTests(unittest.TestCase):
    def test_stage_extras(self):
        with tempfile.TemporaryDirectory() as d:
            subprocess.run([str(ROOT / "scripts/stage-extras.sh"), d], check=True)
            target = Path(d)
            for name in ["usr/local/bin/plain-welcome", "usr/local/sbin/plain-setup-gaming",
                         "usr/share/sddm/themes/plainos/Main.qml", "etc/sddm.conf.d/10-plainos.conf",
                         "usr/local/bin/plain-update-ui", "usr/lib/systemd/user/plain-update-check.timer",
                         "usr/share/applications/plain-update-ui.desktop"]:
                self.assertTrue((target / name).is_file(), name)
            timer_link = target / 'etc/systemd/user/timers.target.wants/plain-update-check.timer'
            self.assertTrue(timer_link.is_symlink())
            self.assertEqual(timer_link.readlink().as_posix(), '/usr/lib/systemd/user/plain-update-check.timer')
            defaults = (target / "etc/xdg/mimeapps.list").read_text()
            self.assertIn("application/x-msi=plain-open-exe.desktop", defaults)
            self.assertIn("application/vnd.debian.binary-package=plain-open-deb.desktop", defaults)


if __name__ == "__main__":
    unittest.main()
