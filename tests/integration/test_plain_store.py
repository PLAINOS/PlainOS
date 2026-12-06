"""Source consistency checks, not a substitute for native/integration tests."""
import pathlib
import re
import unittest
import xml.etree.ElementTree as ET
ROOT = pathlib.Path(__file__).resolve().parents[2]
class PlainStoreSourceTests(unittest.TestCase):
    def test_french_translations_complete(self):
        tree = ET.parse(ROOT / 'apps/plain-store/i18n/plain-store_fr.ts')
        messages = tree.findall('.//message')
        self.assertGreater(len(messages), 100)
        for m in messages:
            tr = m.find('translation')
            if tr.get('type') in ('obsolete', 'vanished'):
                continue
            self.assertNotEqual(tr.get('type'), 'unfinished', m.findtext('source'))
            self.assertTrue(tr.text, m.findtext('source'))
            self.assertEqual(sorted(re.findall(r'%[1-9]',m.findtext('source'))), sorted(re.findall(r'%[1-9]',tr.text)))
    def test_native_code_has_no_shell_execution(self):
        for file in (ROOT/'apps/plain-store/src').glob('*.cpp'):
            self.assertIsNone(re.search(r'(?<!QLocale::)\b(?:system|popen)\s*\(',file.read_text()), str(file))
    def test_desktop_entry(self):
        text=(ROOT/'apps/plain-store/packaging/org.plainos.Store.desktop').read_text()
        self.assertIn('Exec=plain-store\n',text)
        self.assertIn('Terminal=false',text)
    def test_original_branding_is_valid_svg(self):
        tree=ET.parse(ROOT/'apps/plain-store/assets/plain-store.svg')
        self.assertTrue(tree.getroot().tag.endswith('svg'))
if __name__ == '__main__': unittest.main()
