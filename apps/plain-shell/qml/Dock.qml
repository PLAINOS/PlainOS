// SPDX-License-Identifier: GPL-3.0-or-later
// Dock : applications épinglées, agrandissement au survol (style étagère ChromeOS).
// Une seule zone de pointeur, au-dessus des boutons, gère survol et clic.
import QtQuick

GlassSurface {
    id: dock

    // items : tableau de { appId, name, icon }
    property var items: []
    property real iconSize: Tokens.dockIconSize
    property real maxScale: Tokens.dockMaxScale
    property real pointerX: -1

    signal launchRequested(string appId)
    signal launcherRequested()

    radius: Tokens.radiusLarge
    width: row.width + 28
    height: Tokens.dockHeight

    // Facteur d'échelle d'une icône centrée en centerX (coordonnées du dock).
    function scaleFor(centerX) {
        if (pointerX < 0)
            return 1.0;
        const distance = Math.abs(centerX - pointerX);
        const reach = iconSize * 2.2;
        if (distance >= reach)
            return 1.0;
        const t = 0.5 + 0.5 * Math.cos(Math.PI * distance / reach);
        return 1.0 + (maxScale - 1.0) * t;
    }

    Row {
        id: row
        anchors.centerIn: parent
        spacing: 10

        // Lanceur : toujours présent, à gauche.
        DockButton {
            iconSource: Qt.resolvedUrl("../assets/icons/apps.svg")
            label: qsTr("Applications")
            onActivated: dock.launcherRequested()
        }

        Repeater {
            model: dock.items
            delegate: DockButton {
                required property var modelData
                iconSource: "image://icon/" + modelData.icon
                label: modelData.name
                onActivated: dock.launchRequested(modelData.appId)
            }
        }
    }

    // Zone de pointeur unique, déclarée en dernier : elle reçoit survol et clic.
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.LeftButton
        cursorShape: Qt.PointingHandCursor
        onPositionChanged: (mouse) => dock.pointerX = mouse.x
        onExited: dock.pointerX = -1
        onClicked: (mouse) => {
            const target = row.childAt(mouse.x - row.x, mouse.y - row.y);
            if (target && target.activate)
                target.activate();
        }
    }

    // Bouton d'étagère. Pas de MouseArea propre : le dock route les clics.
    component DockButton: Item {
        id: button
        property url iconSource
        property string label
        readonly property real centerInDock: x + width / 2 + row.x
        readonly property bool hovered: dock.pointerX >= x + row.x && dock.pointerX <= x + row.x + width
        readonly property real scaleValue: dock.scaleFor(centerInDock)

        signal activated()
        function activate() { button.activated(); }

        width: dock.iconSize + 8
        height: dock.iconSize + 8
        anchors.bottom: row.bottom

        Image {
            anchors.centerIn: parent
            width: dock.iconSize
            height: dock.iconSize
            sourceSize: Qt.size(dock.iconSize * 2, dock.iconSize * 2)
            source: button.iconSource
            fillMode: Image.PreserveAspectFit
            smooth: true
            scale: button.scaleValue
            transformOrigin: Item.Bottom
            Behavior on scale { NumberAnimation { duration: Tokens.motionFastMs; easing.type: Easing.OutCubic } }
        }

        Text {
            anchors.bottom: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 6
            text: button.label
            color: Tokens.text
            font.pixelSize: 12
            opacity: button.hovered ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: Tokens.motionFastMs } }
        }

        Accessible.role: Accessible.Button
        Accessible.name: button.label
    }
}
