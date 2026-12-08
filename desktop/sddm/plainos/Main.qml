import QtQuick
import QtQuick.Controls.Basic

// Écran de connexion PlainOS. Objets fournis par SDDM : sddm, userModel, sessionModel.
Rectangle {
    id: root
    width: 1280; height: 720
    color: "#141243"
    property date now: new Date()
    property string message: ""

    function login() { root.message = ""; sddm.login(user.text, password.text, session.currentIndex) }

    Image { anchors.fill: parent; source: "background.png"; fillMode: Image.PreserveAspectCrop }
    Timer { interval: 1000; running: true; repeat: true; onTriggered: root.now = new Date() }
    Connections {
        target: sddm
        function onLoginFailed() { root.message = "Mot de passe incorrect"; password.clear(); password.forceActiveFocus() }
    }

    Column {
        anchors.horizontalCenter: parent.horizontalCenter
        y: root.height * 0.07
        Text { anchors.horizontalCenter: parent.horizontalCenter; text: Qt.formatTime(root.now, "HH:mm"); color: "white"; font.pixelSize: 76; font.weight: Font.Light }
        Text { anchors.horizontalCenter: parent.horizontalCenter; text: root.now.toLocaleDateString(Qt.locale("fr_FR"), "dddd d MMMM"); color: "#e8e4ff"; font.pixelSize: 20 }
    }

    component Field: TextField {
        width: 300; height: 46
        color: "white"; placeholderTextColor: "#b9b4e0"; font.pixelSize: 15; leftPadding: 16
        background: Rectangle { radius: 12; color: "#33ffffff"; border.color: parent.activeFocus ? "#7fb2ff" : "#40ffffff"; border.width: parent.activeFocus ? 2 : 1 }
        onAccepted: root.login()
    }

    Rectangle {
        anchors.horizontalCenter: parent.horizontalCenter
        y: root.height * 0.34
        width: 380; height: form.implicitHeight + 64
        radius: 24; color: "#c01a1850"; border.color: "#40ffffff"
        Column {
            id: form
            anchors.centerIn: parent
            spacing: 14
            Image { anchors.horizontalCenter: parent.horizontalCenter; source: "logo.svg"; sourceSize: Qt.size(76, 76) }
            Text { anchors.horizontalCenter: parent.horizontalCenter; text: "PlainOS"; color: "white"; font.pixelSize: 24; font.bold: true }
            Field { id: user; placeholderText: "Nom d'utilisateur"; text: userModel.lastUser }
            Field { id: password; placeholderText: "Mot de passe"; echoMode: TextInput.Password }
            Button {
                width: 300; height: 46
                onClicked: root.login()
                contentItem: Text { text: "Se connecter  →"; color: "white"; font.pixelSize: 15; font.bold: true; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                background: Rectangle { radius: 12; color: parent.down ? "#1f4fd6" : parent.hovered ? "#4a86ff" : "#2f6bff" }
            }
            Text { anchors.horizontalCenter: parent.horizontalCenter; text: root.message; visible: text !== ""; color: "#ffb4c0"; font.pixelSize: 13 }
        }
    }

    ComboBox {
        id: session
        anchors { left: parent.left; bottom: parent.bottom; margins: 24 }
        width: 230
        model: sessionModel; textRole: "name"
        currentIndex: sessionModel.lastIndex
    }
    Row {
        anchors { right: parent.right; bottom: parent.bottom; margins: 24 }
        spacing: 12
        Button { text: "Redémarrer"; onClicked: sddm.reboot() }
        Button { text: "Éteindre"; onClicked: sddm.powerOff() }
    }
    Component.onCompleted: (user.text === "" ? user : password).forceActiveFocus()
}
