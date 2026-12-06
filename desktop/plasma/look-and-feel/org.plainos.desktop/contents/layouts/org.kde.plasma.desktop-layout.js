// Used ONLY when the user explicitly selects the PlainOS desktop layout.
// Never run automatically on an existing session. No panels are removed here.
var top = new Panel;
top.location = "top";
top.height = 32;
top.lengthMode = "fill";
top.floating = false;
top.hiding = "none";
var launcher = top.addWidget("org.kde.plasma.kickoff");
launcher.currentConfigGroup = ["General"];
launcher.writeConfig("icon", "plainos");
top.addWidget("org.kde.plasma.panelspacer");
top.addWidget("org.kde.plasma.systemtray");
top.addWidget("org.kde.plasma.digitalclock");
var dock = new Panel;
dock.location = "bottom";
dock.height = 64;
dock.alignment = "center";
dock.lengthMode = "fit";
dock.floating = true;
dock.hiding = "dodgewindows";
var tasks = dock.addWidget("org.kde.plasma.icontasks");
tasks.currentConfigGroup = ["General"];
// Only real Debian desktop entries. Store pinning remains an explicit user choice.
tasks.writeConfig("launchers", ["applications:org.kde.dolphin.desktop", "applications:org.kde.konsole.desktop", "applications:systemsettings.desktop"]);
