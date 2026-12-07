// SPDX-License-Identifier: GPL-3.0-or-later
// Lanceur plein écran (style ChromeOS) : recherche en tête, grille d'applications.
import QtQuick
import QtQuick.Controls

Item {
    id: launcher

    // model : grille (AppFilterModel en production : rôles appId, name, icon, comment)
    // filterModel : objet exposant filterText et launch(row) ; le même que model en production.
    property var model: null
    property var filterModel: null
    property Item backdrop: null
    property bool open: false

    signal closeRequested()

    visible: opacity > 0
    opacity: open ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: Tokens.motionBaseMs; easing.type: Easing.OutCubic } }

    onOpenChanged: {
        if (open) {
            search.text = "";
            search.forceActiveFocus();
        }
    }

    // Voile sombre : un clic en dehors ferme le lanceur.
    Rectangle {
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, Tokens.dark ? 0.28 : 0.12)
        MouseArea {
            anchors.fill: parent
            onClicked: launcher.closeRequested()
        }
    }

    GlassSurface {
        id: panel
        backdrop: launcher.backdrop
        radius: Tokens.radiusLarge
        width: Math.min(parent.width - 96, 960)
        height: Math.min(parent.height - 140, 620)
        anchors.centerIn: parent
        scale: launcher.open ? 1 : 0.96
        Behavior on scale { NumberAnimation { duration: Tokens.motionBaseMs; easing.type: Easing.OutCubic } }

        TextField {
            id: search
            objectName: "searchField"
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 24
            height: 44
            placeholderText: qsTr("Rechercher une application")
            placeholderTextColor: Tokens.muted
            color: Tokens.text
            font.pixelSize: 16
            background: Rectangle {
                radius: 14
                color: Qt.rgba(1, 1, 1, Tokens.dark ? 0.08 : 0.5)
                border.width: 1
                border.color: search.activeFocus ? Tokens.cyan : Tokens.border
            }
            onTextChanged: {
                if (launcher.filterModel && launcher.filterModel.filterText !== undefined)
                    launcher.filterModel.filterText = text;
                grid.currentIndex = 0;
            }
            Keys.onEscapePressed: launcher.closeRequested()
            Keys.onReturnPressed: launcher.activateCurrent()
            Keys.onEnterPressed: launcher.activateCurrent()
            Keys.onDownPressed: grid.forceActiveFocus()
        }

        GridView {
            id: grid
            anchors.top: search.bottom
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 16
            anchors.topMargin: 12
            clip: true
            cellWidth: 148
            cellHeight: 136
            model: launcher.model
            currentIndex: 0
            keyNavigationWraps: false
            Keys.onEscapePressed: launcher.closeRequested()
            Keys.onReturnPressed: launcher.activateCurrent()
            Keys.onEnterPressed: launcher.activateCurrent()

            delegate: Item {
                id: cell
                required property int index
                required property string name
                required property string icon
                width: grid.cellWidth
                height: grid.cellHeight

                Rectangle {
                    anchors.fill: parent
                    anchors.margins: 6
                    radius: Tokens.radiusMedium
                    color: grid.currentIndex === cell.index ? Qt.rgba(1, 1, 1, Tokens.dark ? 0.12 : 0.55)
                                                            : "transparent"
                }
                Column {
                    anchors.centerIn: parent
                    spacing: 10
                    width: parent.width - 16
                    Image {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 64
                        height: 64
                        sourceSize: Qt.size(128, 128)
                        source: "image://icon/" + cell.icon
                        fillMode: Image.PreserveAspectFit
                        smooth: true
                    }
                    Text {
                        width: parent.width
                        horizontalAlignment: Text.AlignHCenter
                        text: cell.name
                        color: Tokens.text
                        font.pixelSize: 13
                        elide: Text.ElideRight
                        maximumLineCount: 1
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: {
                        grid.currentIndex = cell.index;
                        launcher.activateCurrent();
                    }
                }
            }
        }
    }

    function activateCurrent() {
        if (!launcher.filterModel)
            return;
        const row = grid.currentIndex;
        if (row >= 0 && launcher.filterModel.launch(row))
            launcher.closeRequested();
    }
}
