// SPDX-License-Identifier: GPL-3.0-or-later
// Plain Shell — fenêtre principale. Pile de couches : fond d'écran, bureau, dock,
// notifications, lanceur, assistant, verrou, écran de démarrage.
import QtQuick
import QtQuick.Window

Window {
    id: shell
    title: "Plain Shell"
    visible: true
    width: 1280
    height: 800
    color: Tokens.background

    // Thème : suit le réglage enregistré (sombre par défaut).
    Binding {
        target: Tokens
        property: "dark"
        value: shellSettings.appearance !== "light"
    }

    // Éléments de dock issus des réglages et du catalogue (ordre des réglages).
    readonly property var dockItems: {
        const ids = shellSettings.pinnedApps;
        appCatalog.count;  // dépendance : recalcul quand le catalogue change
        const out = [];
        for (let i = 0; i < ids.length; ++i) {
            const row = appCatalog.indexForId(ids[i]);
            if (row >= 0)
                out.push(appCatalog.entryAt(row));
        }
        return out;
    }

    // Couche 1 : fond d'écran.
    Image {
        id: wallpaper
        anchors.fill: parent
        source: Qt.resolvedUrl("../assets/wallpaper.svg")
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
    }

    // Couche 2 : bureau — carte d'accueil translucide.
    GlassSurface {
        id: welcome
        backdrop: wallpaper
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.leftMargin: 48
        anchors.topMargin: 48
        width: 420
        height: 190
        radius: Tokens.radiusLarge
        Column {
            anchors.fill: parent
            anchors.margins: 28
            spacing: 8
            Text {
                text: qsTr("Bonjour, %1").arg(screenLock.userName)
                color: Tokens.text
                font.pixelSize: 26
                font.bold: true
            }
            Text {
                width: parent.width
                text: qsTr("Votre bureau est prêt. Ouvrez les applications depuis le dock.")
                color: Tokens.muted
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }
        }
    }

    // Couche 3 : notifications.
    NotificationToasts {
        anchors.fill: parent
        model: notifications
        backdrop: wallpaper
        z: 20
    }

    // Couche 4 : dock.
    Dock {
        id: dock
        backdrop: wallpaper
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 18
        items: shell.dockItems
        z: 10
        onLaunchRequested: (appId) => {
            const row = appCatalog.indexForId(appId);
            if (row >= 0)
                appCatalog.launch(row);
        }
        onLauncherRequested: launcher.open = !launcher.open
    }

    // Couche 5 : lanceur plein écran.
    Launcher {
        id: launcher
        anchors.fill: parent
        backdrop: wallpaper
        model: launcherModel
        filterModel: launcherModel
        z: 30
        onCloseRequested: launcher.open = false
    }

    // Couche 6 : assistant de première configuration.
    SetupWizard {
        id: wizard
        anchors.fill: parent
        visible: !shellSettings.wizardCompleted
        backdrop: wallpaper
        settings: shellSettings
        apps: shell.dockCandidates()
        z: 40
    }

    // Couche 7 : verrou d'écran.
    LockScreen {
        id: lockScreen
        anchors.fill: parent
        visible: screenLock.locked
        backdrop: wallpaper
        screen: screenLock
        z: 60
    }

    // Couche 8 : écran de démarrage, par-dessus tout.
    Splash {
        id: splash
        anchors.fill: parent
        durationMs: 2200
        z: 100
    }

    // Raccourci : Super ouvre ou ferme le lanceur.
    Shortcut {
        sequence: "Meta"
        onActivated: launcher.open = !launcher.open
    }
    Shortcut {
        sequence: "Escape"
        onActivated: launcher.open = false
    }

    // Applications proposées dans l'assistant : catalogue entier, trié par nom.
    function dockCandidates() {
        const out = [];
        for (let i = 0; i < appCatalog.count; ++i)
            out.push(appCatalog.entryAt(i));
        return out;
    }
}
