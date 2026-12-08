// Disposition PlainOS : barre en bas, dock flottant au-dessus, widgets système.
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
