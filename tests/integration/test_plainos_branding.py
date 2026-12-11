"""Ensure the supplied-inspired branding is usable and consistently staged."""
from pathlib import Path
import tempfile
import unittest
import xml.etree.ElementTree as ET
import subprocess

ROOT = Path(__file__).resolve().parents[2]


class BrandingTests(unittest.TestCase):
    def test_vector_variants_are_valid_and_synchronized(self):
        dark = (ROOT / 'branding/plainos-mark.svg').read_text()
        light = (ROOT / 'branding/plainos-mark-light.svg').read_text()
        ET.fromstring(dark)
        ET.fromstring(light)
        self.assertEqual(light, dark.replace('#101010', '#f7f5f0'))
        for path in ('desktop/sddm/plainos/logo.svg', 'desktop/icons/plainos/scalable/apps/plainos.svg'):
            self.assertEqual((ROOT / path).read_text(), light)

    def test_sddm_logo_is_staged(self):
        with tempfile.TemporaryDirectory() as directory:
            subprocess.run([str(ROOT / 'scripts/stage-extras.sh'), directory], check=True)
            logo = Path(directory) / 'usr/share/sddm/themes/plainos/logo.svg'
            self.assertEqual(logo.read_text(), (ROOT / 'branding/plainos-mark-light.svg').read_text())


if __name__ == '__main__': unittest.main()
