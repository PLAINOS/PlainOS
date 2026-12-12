"""Vérifie que les références de version du dépôt ne se contredisent pas."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def read(name):
    return (ROOT / name).read_text(encoding="utf-8")


class VersionConsistency(unittest.TestCase):
    def setUp(self):
        self.version = read("VERSION").strip()

    def test_version_format(self):
        self.assertRegex(self.version, r"^\d+\.\d+\.\d+(-[0-9A-Za-z.]+)?$")

    def test_readme_announces_current_version(self):
        self.assertIn(f"version {self.version})", read("README.md"))

    def test_changelog_top_entry(self):
        match = re.search(r"^## (\S+)", read("CHANGELOG.md"), re.M)
        self.assertIsNotNone(match)
        self.assertEqual(match.group(1), self.version)

    def test_live_image_name(self):
        self.assertIn(f"--image-name plainos-{self.version}", read("debian-live/auto/config"))

    def test_install_guide_uses_store_package_version(self):
        cmake = read("apps/plain-store/CMakeLists.txt")
        store = re.search(r"project\(PlainStore VERSION (\d+\.\d+\.\d+)", cmake).group(1)
        install = read("INSTALL.md")
        debs = set(re.findall(r"plain-store_(\d+\.\d+\.\d+)-\d+_", install))
        self.assertTrue(debs, "INSTALL.md ne mentionne aucun paquet plain-store")
        self.assertEqual(debs, {store})
        self.assertIn(f"plain-store_{store}-1_", read("scripts/integrate-store-iso.sh"))


if __name__ == "__main__":
    unittest.main()
