"""Regression checks for the live ISO's VM display and rebuild configuration."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]


class LiveBootConfigTests(unittest.TestCase):
    def test_installer_does_not_force_legacy_video_mode(self):
        config = (ROOT / 'debian-live/auto/config').read_text()
        self.assertNotIn('vga=791', config)
        self.assertNotIn('video=1024x768', config)
        self.assertIn('--debian-installer live', config)

    def test_graphical_variants_include_vmsvga_driver(self):
        for variant in ('desktop', 'desktop-lite'):
            packages = (ROOT / f'debian-live/config/package-lists/plainos-{variant}.list.chroot').read_text().splitlines()
            with self.subTest(variant=variant):
                self.assertIn('xserver-xorg-video-vmware', packages)

    def test_desktop_includes_requested_terminal_tools(self):
        packages = (ROOT / 'debian-live/config/package-lists/plainos-desktop.list.chroot').read_text().splitlines()
        for package in ('fastfetch', 'btop', 'ncdu', 'micro', 'zoxide', 'fzf',
                        'eza', 'bat', 'ripgrep', 'tldr', 'tmux', 'htop'):
            with self.subTest(package=package):
                self.assertIn(package, packages)

    def test_rebuild_does_not_silently_reuse_generated_workspace(self):
        script = (ROOT / 'scripts/build-iso.sh').read_text()
        guard = script.index('if [[ -e "$work/.plainos-generated-build" ]]')
        self.assertLess(guard, script.index('lb config; lb build'))
        self.assertIn('exit 1', script[guard:script.index('fi', guard)])


if __name__ == '__main__':
    unittest.main()
