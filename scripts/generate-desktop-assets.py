from pathlib import Path
import json,shutil
r=Path(__file__).resolve().parents[1]
tokens=json.loads((r/'design-system/tokens.json').read_text())
def put(p,s):
 p=r/p;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s)
meta={'KPlugin':{'Id':'org.plainos.midnight','Name':'PlainOS Midnight','Name[fr]':'PlainOS Minuit','Description':'Original PlainOS midnight, violet and cyan desktop surfaces','Version':'1.0.0','License':'MIT','Authors':[{'Name':'PlainOS contributors'}]},'X-Plasma-API':'5.0'}
base='desktop/plasma/desktoptheme/org.plainos.midnight/'
put(base+'metadata.json',json.dumps(meta,indent=2)+'\n')
put(base+'plasmarc','''[Settings]
FallbackTheme=breeze
[BlurBehindEffect]
enabled=true
[ContrastEffect]
enabled=false
''')
# Qt's nine-slice naming conventions. Rounded original corners, transparent center,
# expanded opaque fallback on systems where compositing is unavailable.
def nine_slice(opaque=False):
 c=tokens['dark']['panel'];alpha='1' if opaque else str(tokens['effects']['panelOpacity'])
 pieces=[]
 # SVG nine-patch in 100x100 space; corners stay 16 px at any panel size.
 coords={'topleft':(0,0,16,16),'top':(16,0,68,16),'topright':(84,0,16,16),'left':(0,16,16,68),'center':(16,16,68,68),'right':(84,16,16,68),'bottomleft':(0,84,16,16),'bottom':(16,84,68,16),'bottomright':(84,84,16,16)}
 for name,(x,y,w,h) in coords.items():
  if name in ['topleft','topright','bottomleft','bottomright']:
   d={'topleft':'M16 0A16 16 0 0 0 0 16h16Z','topright':'M84 0a16 16 0 0 1 16 16H84Z','bottomleft':'M0 84a16 16 0 0 0 16 16V84Z','bottomright':'M100 84a16 16 0 0 1-16 16V84Z'}[name]
   pieces.append(f'<path id="{name}" d="{d}" fill="{c}" fill-opacity="{alpha}"/>')
  else:pieces.append(f'<rect id="{name}" x="{x}" y="{y}" width="{w}" height="{h}" fill="{c}" fill-opacity="{alpha}"/>')
  # mask uses same geometric footprint, fully opaque.
  pieces.append(pieces[-1].replace('id="'+name+'"','id="mask-'+name+'"').replace('fill="'+c+'"','fill="#fff"').replace('fill-opacity="'+alpha+'"','fill-opacity="1"'))
 pieces+=['<rect id="hint-top-margin" width="1" height="10" x="110" y="0"/>','<rect id="hint-bottom-margin" width="1" height="10" x="112" y="0"/>','<rect id="hint-left-margin" width="10" height="1" x="114" y="0"/>','<rect id="hint-right-margin" width="10" height="1" x="114" y="2"/>','<rect id="hint-stretch-borders" width="1" height="1" x="130" y="0"/>']
 return '<svg xmlns="http://www.w3.org/2000/svg" width="132" height="102" viewBox="0 0 132 102">'+''.join(pieces)+'</svg>\n'
for name in ['widgets/panel-background.svg','dialogs/background.svg','widgets/tooltip.svg']:
 put(base+name,nine_slice());put(base+'opaque/'+name,nine_slice(True))
shutil.copyfile(r/'desktop/color-schemes/PlainOSDark.colors',r/base/'colors')
# Light desktop style has its own opaque and translucent colors; it shares geometry.
light='desktop/plasma/desktoptheme/org.plainos.daylight/'
met= json.loads(json.dumps(meta));met['KPlugin'].update({'Id':'org.plainos.daylight','Name':'PlainOS Daylight','Name[fr]':'PlainOS Clair'})
put(light+'metadata.json',json.dumps(met,indent=2)+'\n');put(light+'plasmarc',(r/base/'plasmarc').read_text())
for p in (r/base).rglob('*.svg'):put(light+str(p.relative_to(r/base)),p.read_text().replace(tokens['dark']['panel'],tokens['light']['panel']))
shutil.copyfile(r/'desktop/color-schemes/PlainOSLight.colors',r/light/'colors')
# Original vector wallpaper, no generated bitmap or copied marks.
wall='desktop/wallpapers/PlainOS-Aurora/'
put(wall+'metadata.json',json.dumps({'KPlugin':{'Id':'PlainOS-Aurora','Name':'PlainOS Aurora','License':'MIT','Authors':[{'Name':'PlainOS contributors'}]}},indent=2)+'\n')
put(wall+'contents/images/3840x2160.svg','''<svg xmlns="http://www.w3.org/2000/svg" width="3840" height="2160" viewBox="0 0 3840 2160">
<defs>
 <linearGradient id="bg" x2="1" y2="1"><stop stop-color="#090B18"/><stop offset="1" stop-color="#101B3E"/></linearGradient>
 <linearGradient id="ribbon"><stop stop-color="#242165"/><stop offset=".48" stop-color="#7547FF"/><stop offset=".75" stop-color="#1677FF"/><stop offset="1" stop-color="#39C9FF"/></linearGradient>
 <linearGradient id="edge" x2=".8" y2="1"><stop stop-color="#39C9FF" stop-opacity=".7"/><stop offset="1" stop-color="#7547FF" stop-opacity="0"/></linearGradient>
</defs>
<path fill="url(#bg)" d="M0 0h3840v2160H0z"/>
<path fill="url(#ribbon)" opacity=".7" d="M-300 2020C620 1920 890 280 2040 520S3140 1660 4200 180L4040 670C3250 1990 2410 850 1900 890S780 2260-100 2380Z"/>
<path fill="url(#edge)" d="M-300 2020C620 1920 890 280 2040 520S3140 1660 4200 180L4200 210C3140 1690 2360 540 2040 550S620 1950-300 2050Z"/>
<path fill="#090B18" opacity=".42" d="M-100 400C900 1400 1380-360 2540-60L2700-200H-100Z"/>
</svg>\n''')
look='desktop/plasma/look-and-feel/org.plainos.desktop/'
met=json.loads(json.dumps(meta));met['KPlugin'].update({'Id':'org.plainos.desktop','Name':'PlainOS','Name[fr]':'PlainOS'});met['KPackageStructure']='Plasma/LookAndFeel';met.pop('X-Plasma-API',None)
put(look+'metadata.json',json.dumps(met,indent=2)+'\n')
put(look+'contents/defaults','''[kdeglobals][General]
ColorScheme=PlainOSDark
font=Noto Sans,10,-1,5,50,0,0,0,0,0
[kdeglobals][Icons]
Theme=plainos
[plasmarc][Theme]
name=org.plainos.midnight
[Wallpaper]
Image=PlainOS-Crepuscule
[kwinrc][org.kde.kdecoration2]
library=org.kde.breeze
theme=Breeze
''')
put(look+'contents/layouts/org.kde.plasma.desktop-layout.js','''// Disposition PlainOS : barre en bas, dock flottant au-dessus, widgets système.
// Appliquée aux nouveaux comptes. Tout reste modifiable (clic droit > mode édition).
var bar = new Panel;
bar.location = "bottom";
bar.height = 40;
bar.lengthMode = "fill";
bar.floating = false;
var menu = bar.addWidget("org.kde.plasma.kickoff");
menu.currentConfigGroup = ["General"];
menu.writeConfig("icon", "plainos");
bar.addWidget("org.kde.plasma.panelspacer");
bar.addWidget("org.kde.plasma.systemtray");
bar.addWidget("org.kde.plasma.digitalclock");
var dock = new Panel;
dock.location = "bottom";
dock.height = 62;
dock.alignment = "center";
dock.lengthMode = "fit";
dock.floating = true;
dock.hiding = "dodgewindows";
var tasks = dock.addWidget("org.kde.plasma.icontasks");
tasks.currentConfigGroup = ["General"];
tasks.writeConfig("launchers", ["applications:org.kde.dolphin.desktop", "applications:org.plainos.Store.desktop", "applications:org.kde.konsole.desktop", "applications:firefox-esr.desktop", "applications:systemsettings.desktop"]);
var all = desktops();
for (var i = 0; i < all.length; ++i) {
    var d = all[i];
    d.wallpaperPlugin = "org.kde.image";
    d.currentConfigGroup = ["Wallpaper", "org.kde.image", "General"];
    d.writeConfig("Image", "file:///usr/share/wallpapers/PlainOS-Crepuscule/");
    var screen = screenGeometry(d.screen);
    var x = Math.max(0, screen.width - 336);
    d.addWidget("org.kde.plasma.systemmonitor.cpu", x, 16, 320, 176);
    d.addWidget("org.kde.plasma.systemmonitor.memory", x, 208, 320, 176);
}
''')
# Standard freedesktop icons: explicit canonical names only, fallback for all others.
put('desktop/icons/plainos/index.theme','''[Icon Theme]
Name=PlainOS
Comment=Original PlainOS geometric icons with Breeze fallback
Inherits=breeze-dark,breeze,hicolor
FollowsColorScheme=true
Directories=scalable/apps,scalable/places
[scalable/apps]
Size=48
Type=Scalable
MinSize=16
MaxSize=512
Context=Applications
[scalable/places]
Size=48
Type=Scalable
MinSize=16
MaxSize=512
Context=Places
''')
aliases={'plainos':'plainos','org.plainos.Store':'store','org.plainos.Files':'files','org.plainos.Terminal':'terminal','org.plainos.AI':'ai','org.plainos.Config':'config','org.plainos.Gaming':'gaming','org.plainos.Settings':'settings','org.plainos.Monitor':'monitor','org.plainos.Security':'security'}
for alias,n in aliases.items():put('desktop/icons/plainos/scalable/apps/'+alias+'.svg',(r/f'design-system/icons/{n}.svg').read_text())
print('Generated desktop assets; nothing applied to the session')
