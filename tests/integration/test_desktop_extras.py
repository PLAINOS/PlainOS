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
                         "usr/share/sddm/themes/plainos/Main.qml", "etc/sddm.conf.d/10-plainos.conf"]:
                self.assertTrue((target / name).is_file(), name)
            defaults = (target / "etc/xdg/mimeapps.list").read_text()
            self.assertIn("application/x-msi=plain-open-exe.desktop", defaults)
            self.assertIn("application/vnd.debian.binary-package=plain-open-deb.desktop", defaults)


if __name__ == "__main__":
    unittest.main()
