"""Design source contracts. Native interactions are covered by Qt Quick Test."""
from pathlib import Path
import json
import subprocess
import tempfile
import unittest
import xml.etree.ElementTree as ET
ROOT=Path(__file__).resolve().parents[2]

def _build_dir():
    # build/ is absent from a fresh clone; create it so the tests do not depend on prior builds.
    path=ROOT/'build'
    path.mkdir(parents=True,exist_ok=True)
    return path
class DesignTests(unittest.TestCase):
    def test_generated_assets_are_reproducible(self):
        paths=[ROOT/'design-system/Theme.qml', *list((ROOT/'desktop').rglob('*'))]
        before={p:p.read_bytes() for p in paths if p.is_file()}
        subprocess.run(['python3',str(ROOT/'scripts/generate-design-tokens.py')],check=True,capture_output=True)
        for p,data in before.items():self.assertEqual(data,p.read_bytes(),str(p))
    def test_engine_unchanged(self):
        subprocess.run(['sha256sum','-c','docs/design-system/engine-before.sha256'],cwd=ROOT,check=True,capture_output=True)
    def test_palette_readability(self):
        t=json.loads((ROOT/'design-system/tokens.json').read_text())
        def lum(c):
            v=[int(c[i:i+2],16)/255 for i in (1,3,5)]
            v=[x/12.92 if x<=.04045 else ((x+.055)/1.055)**2.4 for x in v]
            return sum(a*b for a,b in zip(v,[.2126,.7152,.0722]))
        for mode in ['dark','light']:
            for fg,bg in [('text','background'),('text','panel'),('muted','panel'),('onPrimary','primaryStart'),('onPrimary','primaryEnd')]:
                a,b=sorted([lum(t[mode][fg]),lum(t[mode][bg])])
                self.assertGreaterEqual((b+.05)/(a+.05),4.5,(mode,fg,bg))
    def test_svg_and_theme_metadata(self):
        for p in [*list((ROOT/'design-system/icons').glob('*.svg')),*list((ROOT/'desktop').rglob('*.svg'))]:ET.parse(p)
        for p in (ROOT/'desktop/plasma').rglob('metadata.json'):
            m=json.loads(p.read_text());self.assertEqual(m['KPlugin']['Id'],p.parent.name)
        for mode in ['midnight','daylight']:
            root=ET.parse(ROOT/f'desktop/plasma/desktoptheme/org.plainos.{mode}/widgets/panel-background.svg')
            ids={e.get('id') for e in root.iter()}
            self.assertTrue({'center','topleft','top','left','right','bottom','bottomright','mask-center'}.issubset(ids))
    def test_translations_complete(self):
        root=ET.parse(ROOT/'design-system/i18n/design_fr.ts')
        self.assertGreater(len(root.findall('.//message')),20)
        for m in root.findall('.//message'):
            self.assertTrue(m.findtext('translation'),m.findtext('source'))
            self.assertNotEqual(m.find('translation').get('type'),'unfinished')
    def test_no_local_palette_in_store_qml(self):
        for p in (ROOT/'apps/plain-store/ui').glob('*.qml'):
            self.assertNotRegex(p.read_text(),r'#[0-9a-fA-F]{6}')
    def test_safe_staging_idempotence_and_refusal(self):
        # Script intentionally only stages inside this workspace.
        with tempfile.TemporaryDirectory(dir=_build_dir()) as d:
            command=[str(ROOT/'scripts/stage-desktop.sh'),'--target',d]
            subprocess.run(command,check=True,capture_output=True)
            subprocess.run(command,check=True,capture_output=True)
            p=Path(d)/'usr/share/icons/plainos/index.theme';p.write_text('preserve me')
            result=subprocess.run(command,capture_output=True)
            self.assertNotEqual(result.returncode,0);self.assertEqual(p.read_text(),'preserve me')
    def test_symlink_staging_refused(self):
        with tempfile.TemporaryDirectory(dir=_build_dir()) as d:
            target=Path(d);(target/'usr').symlink_to(_build_dir(),target_is_directory=True)
            result=subprocess.run([str(ROOT/'scripts/stage-desktop.sh'),'--target',d],capture_output=True)
            self.assertNotEqual(result.returncode,0)
if __name__=='__main__':unittest.main()
