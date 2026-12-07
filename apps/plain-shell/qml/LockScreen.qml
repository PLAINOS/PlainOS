// SPDX-License-Identifier: GPL-3.0-or-later
// Écran de verrouillage. Il n'existe aucun contournement : Échap et les clics
// ne le ferment pas. Seul screenLock.tryUnlock() peut lever le verrou.
import QtQuick
import QtQuick.Controls

Item {
    id: lock

    // screen : ScreenLock (locked, message, lockoutSeconds, userName, tryUnlock(pw))
    property var screen: null
    property Item backdrop: null
    property string clockText: Qt.formatTime(new Date(), "HH:mm")
    property string dateText: Qt.formatDate(new Date(), Qt.locale().dateFormat(Locale.LongFormat))

    signal unlocked()

    Timer {
        interval: 1000
        running: lock.visible
        repeat: true
        onTriggered: {
            lock.clockText = Qt.formatTime(new Date(), "HH:mm");
            lock.dateText = Qt.formatDate(new Date(), Qt.locale().dateFormat(Locale.LongFormat));
        }
    }

    // Fond flouté : le fond d'écran est affiché sous un voile sombre.
    Rectangle {
        anchors.fill: parent
        color: Qt.rgba(0.035, 0.043, 0.094, Tokens.dark ? 0.72 : 0.5)
    }

    // Bloque toute interaction avec ce qui est dessous.
    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
        onWheel: (wheel) => wheel.accepted = true
    }

    Column {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        anchors.topMargin: parent.height * 0.14
        spacing: 4
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: lock.clockText
            color: Tokens.text
            font.pixelSize: 72
            font.weight: Font.DemiBold
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: lock.dateText
            color: Tokens.muted
            font.pixelSize: 17
        }
    }

    GlassSurface {
        id: card
        backdrop: lock.backdrop
        radius: Tokens.radiusLarge
        width: 340
        height: 300
        anchors.centerIn: parent
        anchors.verticalCenterOffset: 60

        Rectangle {
            id: avatar
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 28
            width: 72
            height: 72
            radius: 36
            gradient: Gradient {
                GradientStop { position: 0; color: Tokens.primaryStart }
                GradientStop { position: 1; color: Tokens.primaryEnd }
            }
            Text {
                anchors.centerIn: parent
                text: lock.screen && lock.screen.userName.length > 0 ? lock.screen.userName.charAt(0).toUpperCase() : "?"
                color: "#FFFFFF"
                font.pixelSize: 30
                font.bold: true
            }
        }

        Text {
            id: userLabel
            anchors.top: avatar.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 10
            text: lock.screen ? lock.screen.userName : ""
            color: Tokens.text
            font.pixelSize: 16
            font.bold: true
        }

        TextField {
            id: password
            objectName: "passwordField"
            anchors.top: userLabel.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 28
            anchors.topMargin: 14
            height: 44
            echoMode: TextInput.Password
            passwordCharacter: "•"
            placeholderText: qsTr("Mot de passe")
            placeholderTextColor: Tokens.muted
            color: Tokens.text
            enabled: !lock.lockedOut
            font.pixelSize: 15
            background: Rectangle {
                radius: 14
                color: Qt.rgba(1, 1, 1, Tokens.dark ? 0.08 : 0.5)
                border.width: 1
                border.color: password.activeFocus ? Tokens.cyan : Tokens.border
            }
            onAccepted: lock.submit()
        }

        Text {
            id: feedback
            anchors.top: password.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: 28
            anchors.rightMargin: 28
            anchors.topMargin: 10
            text: lock.screen ? lock.screen.message : ""
            color: Tokens.warning
            font.pixelSize: 13
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
        }

        Button {
            id: unlockButton
            objectName: "unlockButton"
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 22
            text: qsTr("Déverrouiller")
            highlighted: true
            enabled: !lock.lockedOut && password.text.length > 0
            onClicked: lock.submit()
        }
    }

    readonly property bool lockedOut: lock.screen ? lock.screen.lockoutSeconds > 0 : false

    function submit() {
        if (!lock.screen || password.text.length === 0)
            return;
        const ok = lock.screen.tryUnlock(password.text);
        password.clear();
        if (ok)
            lock.unlocked();
    }

    Keys.onEscapePressed: (event) => event.accepted = true
}
