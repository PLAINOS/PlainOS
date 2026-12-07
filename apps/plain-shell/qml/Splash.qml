// SPDX-License-Identifier: GPL-3.0-or-later
// Écran de démarrage : logo, barre de progression, puis fondu. Aucun réseau.
import QtQuick

Rectangle {
    id: splash

    property int durationMs: 2200
    property bool running: true
    property real progressValue: 0

    signal finished()

    color: Tokens.background

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: Qt.rgba(0.565, 0.278, 1, 0.22) }
            GradientStop { position: 1; color: "transparent" }
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 26

        Image {
            anchors.horizontalCenter: parent.horizontalCenter
            source: Qt.resolvedUrl("../assets/plainos.svg")
            width: 112
            height: 112
            sourceSize: Qt.size(224, 224)
            fillMode: Image.PreserveAspectFit
            smooth: true
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "PlainOS"
            color: Tokens.text
            font.pixelSize: 30
            font.weight: Font.DemiBold
        }
        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            width: 220
            height: 4
            radius: 2
            color: Qt.rgba(1, 1, 1, 0.12)
            Rectangle {
                id: bar
                height: parent.height
                radius: 2
                width: parent.width * splash.progressValue
                gradient: Gradient {
                    orientation: Gradient.Horizontal
                    GradientStop { position: 0; color: Tokens.primaryStart }
                    GradientStop { position: 1; color: Tokens.cyan }
                }
            }
        }
    }

    // Progression linéaire de 0 à 1 sur durationMs.
    NumberAnimation {
        id: progress
        target: splash
        property: "progressValue"
        from: 0
        to: 1
        duration: splash.durationMs
        running: splash.running
        easing.type: Easing.InOutQuad
        onFinished: fade.start()
    }

    NumberAnimation {
        id: fade
        target: splash
        property: "opacity"
        to: 0
        duration: Tokens.motionSlowMs
        easing.type: Easing.OutCubic
        onFinished: {
            splash.visible = false;
            splash.finished();
        }
    }
}
