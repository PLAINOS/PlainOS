// SPDX-License-Identifier: GPL-3.0-or-later
// Assistant de première configuration. Aucun mot de passe n'est demandé ici :
// la création de compte reste dans les réglages système.
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: wizard

    // settings : ShellSettings (wizardCompleted, appearance, pinnedApps, setPinned)
    // catalog : AppCatalog (count, data via model) ; apps : tableau { appId, name }
    property var settings: null
    property var apps: []
    property Item backdrop: null
    property int step: 0
    readonly property int lastStep: 3

    signal finished()

    function nextStep() {
        if (step < lastStep)
            step += 1;
    }
    function previousStep() {
        if (step > 0)
            step -= 1;
    }
    function complete() {
        if (settings)
            settings.wizardCompleted = true;
        wizard.finished();
    }

    Rectangle {
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, Tokens.dark ? 0.35 : 0.15)
    }

    GlassSurface {
        id: card
        backdrop: wizard.backdrop
        radius: Tokens.radiusLarge
        width: Math.min(parent.width - 96, 680)
        height: Math.min(parent.height - 120, 520)
        anchors.centerIn: parent

        // Indicateur d'étapes.
        Row {
            id: dots
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 22
            spacing: 8
            Repeater {
                model: wizard.lastStep + 1
                delegate: Rectangle {
                    required property int index
                    width: 8
                    height: 8
                    radius: 4
                    color: index === wizard.step ? Tokens.cyan : Tokens.muted
                    opacity: index === wizard.step ? 1 : 0.5
                }
            }
        }

        StackLayout {
            id: pages
            anchors.top: dots.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: buttons.top
            anchors.margins: 36
            currentIndex: wizard.step

            // 0 — Bienvenue
            Column {
                spacing: 14
                Image {
                    source: Qt.resolvedUrl("../assets/plainos.svg")
                    width: 72; height: 72
                    sourceSize: Qt.size(144, 144)
                    fillMode: Image.PreserveAspectFit
                }
                Text {
                    text: qsTr("Bienvenue sur PlainOS")
                    color: Tokens.text
                    font.pixelSize: 28
                    font.bold: true
                }
                Text {
                    width: pages.width - 72
                    text: qsTr("Quelques réglages pour démarrer. Vous pourrez tout modifier plus tard dans les paramètres.")
                    color: Tokens.muted
                    font.pixelSize: 15
                    wrapMode: Text.WordWrap
                }
            }

            // 1 — Apparence
            Column {
                spacing: 16
                Text {
                    text: qsTr("Choisissez l'apparence")
                    color: Tokens.text
                    font.pixelSize: 22
                    font.bold: true
                }
                Row {
                    spacing: 16
                    Repeater {
                        model: [
                            { mode: "dark", label: qsTr("Sombre") },
                            { mode: "light", label: qsTr("Clair") }
                        ]
                        delegate: GlassSurface {
                            required property var modelData
                            width: 200
                            height: 120
                            radius: Tokens.radiusMedium
                            backdrop: wizard.backdrop
                            elevated: false
                            Text {
                                anchors.centerIn: parent
                                text: modelData.label
                                color: Tokens.text
                                font.pixelSize: 16
                            }
                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    if (wizard.settings)
                                        wizard.settings.appearance = modelData.mode;
                                    Tokens.dark = (modelData.mode === "dark");
                                }
                            }
                            Rectangle {
                                anchors.fill: parent
                                radius: Tokens.radiusMedium
                                color: "transparent"
                                border.width: 2
                                border.color: (wizard.settings && wizard.settings.appearance === modelData.mode)
                                              ? Tokens.cyan : "transparent"
                            }
                        }
                    }
                }
            }

            // 2 — Applications épinglées au dock
            Column {
                spacing: 10
                Text {
                    text: qsTr("Applications épinglées au dock")
                    color: Tokens.text
                    font.pixelSize: 22
                    font.bold: true
                }
                Text {
                    text: qsTr("Cochez les applications à garder sous la main.")
                    color: Tokens.muted
                    font.pixelSize: 14
                }
                ListView {
                    width: pages.width
                    height: 220
                    clip: true
                    model: wizard.apps
                    delegate: CheckBox {
                        required property var modelData
                        text: modelData.name
                        checked: wizard.settings ? wizard.settings.pinnedApps.indexOf(modelData.appId) >= 0 : false
                        onToggled: {
                            if (wizard.settings)
                                wizard.settings.setPinned(modelData.appId, checked);
                        }
                    }
                }
            }

            // 3 — Raccourcis et fin
            Column {
                spacing: 14
                Text {
                    text: qsTr("Raccourcis du Bureau")
                    color: Tokens.text
                    font.pixelSize: 22
                    font.bold: true
                }
                Text {
                    width: pages.width
                    text: qsTr("Un raccourci est créé automatiquement sur le Bureau pour chaque application installée. Aucun raccourci existant n'est remplacé.")
                    color: Tokens.muted
                    font.pixelSize: 15
                    wrapMode: Text.WordWrap
                }
            }
        }

        Row {
            id: buttons
            anchors.bottom: parent.bottom
            anchors.right: parent.right
            anchors.margins: 28
            spacing: 12
            Button {
                text: qsTr("Précédent")
                visible: wizard.step > 0
                onClicked: wizard.previousStep()
            }
            Button {
                text: wizard.step === wizard.lastStep ? qsTr("Terminer") : qsTr("Suivant")
                highlighted: true
                onClicked: wizard.step === wizard.lastStep ? wizard.complete() : wizard.nextStep()
            }
        }
    }
}
