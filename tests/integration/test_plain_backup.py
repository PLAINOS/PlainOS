"""End-to-end backup tests in disposable directories only."""
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
import zipfile

SCRIPT = Path(__file__).resolve().parents[2] / 'scripts/system/plain-backup'


class BackupTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.source = self.root / 'personal'
        self.source.mkdir()
        (self.source / 'note.txt').write_text('Bonjour PlainOS', encoding='utf-8')
        (self.source / '.settings').write_text('paramètres', encoding='utf-8')
        self.backup = self.root / 'backup.zip'

    def run_cli(self, *args):
        return subprocess.run(['python3', str(SCRIPT), *map(str, args)], text=True, capture_output=True)

    def test_create_verify_restore_and_no_overwrite(self):
        result = self.run_cli('create', '--output', self.backup, self.source)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(self.backup.stat().st_mode & 0o777, 0o600)
        self.assertEqual(self.run_cli('verify', self.backup).returncode, 0)
        restored = self.root / 'restored'
        result = self.run_cli('restore', self.backup, '--to', restored)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual((restored / '0/personal/note.txt').read_text(), 'Bonjour PlainOS')
        self.assertEqual((restored / '0/personal/.settings').read_text(), 'paramètres')
        self.assertNotEqual(self.run_cli('restore', self.backup, '--to', restored).returncode, 0)
        self.assertNotEqual(self.run_cli('create', '--output', self.backup, self.source).returncode, 0)
        self.assertEqual(self.run_cli('verify', self.backup).returncode, 0)

    def test_selected_personal_and_system_config_sources(self):
        config = self.root / 'example.conf'
        config.write_text('config choisie')
        result = self.run_cli('create', '--output', self.backup, self.source, config)
        self.assertEqual(result.returncode, 0, result.stderr)
        destination = self.root / 'restored'
        self.assertEqual(self.run_cli('restore', self.backup, '--to', destination).returncode, 0)
        self.assertEqual((destination / '1/example.conf').read_text(), 'config choisie')

    def test_refuses_symlink_and_backup_inside_source(self):
        (self.source / 'link').symlink_to(self.source / 'note.txt')
        self.assertNotEqual(self.run_cli('create', '--output', self.backup, self.source).returncode, 0)
        self.assertFalse(self.backup.exists())
        self.assertNotEqual(self.run_cli('create', '--output', self.source / 'archive.zip', self.source).returncode, 0)

    def test_tampered_archive_fails_before_restore(self):
        self.assertEqual(self.run_cli('create', '--output', self.backup, self.source).returncode, 0)
        with zipfile.ZipFile(self.backup) as z:
            manifest = z.read('plain-backup-manifest.json')
            files = {name: z.read(name) for name in z.namelist() if name != 'plain-backup-manifest.json'}
        name = next(iter(files))
        files[name] = b'corrompu'
        with zipfile.ZipFile(self.backup, 'w') as z:
            z.writestr('plain-backup-manifest.json', manifest)
            for name, data in files.items(): z.writestr(name, data)
        destination = self.root / 'restored'
        self.assertNotEqual(self.run_cli('verify', self.backup).returncode, 0)
        self.assertNotEqual(self.run_cli('restore', self.backup, '--to', destination).returncode, 0)
        self.assertFalse(destination.exists())

    def test_rejects_archive_path_traversal(self):
        manifest = {'format': 'plain-backup-v1', 'files': [{'name': 'files/0/../../escape', 'size': 0, 'sha256': '0' * 64}]}
        with zipfile.ZipFile(self.backup, 'w') as z:
            z.writestr('plain-backup-manifest.json', json.dumps(manifest))
            z.writestr('files/0/../../escape', b'')
        dest = self.root / 'restored'
        self.assertNotEqual(self.run_cli('restore', self.backup, '--to', dest).returncode, 0)
        self.assertFalse(dest.exists())
        self.assertFalse((self.root / 'escape').exists())


if __name__ == '__main__': unittest.main()
