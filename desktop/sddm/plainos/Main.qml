import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: root
    width: 1920
    height: 1080
    color: "#101225"

    property color ink: "#f7f7ff"
    property color muted: "#b9bdd8"
    property color accent: "#6d75ff"
    property color accent2: "#b66cff"
    property string message: ""
    property bool busy: false

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#11152d" }
            GradientStop { position: 0.55; color: "#25224e" }
            GradientStop { position: 1.0; color: "#111629" }
        }
    }

    Rectangle {
        width: Math.min(parent.width * 0.62, 900)
        height: Math.min(parent.height * 0.72, 690)
        anchors.centerIn: parent
        radius: 32
        color: "#e8171b3b"
        border.width: 1
        border.color: "#45ffffff"

        RowLayout {
            anchors.fill: parent
            anchors.margins: 34
            spacing: 34

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1
                spacing: 18

                Item { Layout.fillHeight: true }

                Rectangle {
                    Layout.preferredWidth: 76
                    Layout.preferredHeight: 76
                    radius: 24
                    gradient: Gradient {
                        GradientStop { position: 0; color: "#267cf5" }
                        GradientStop { position: 1; color: "#a34be8" }
                    }
                    Text {
                        anchors.centerIn: parent
                        text: "P"
                        color: "white"
                        font.pixelSize: 42
                        font.bold: true
                    }
                }

                Label {
                    text: "Bienvenue."
                    color: ink
                    font.pixelSize: 38
                    font.weight: Font.DemiBold
                }
                Label {
                    text: "Connecte-toi à PlainOS"
                    color: muted
                    font.pixelSize: 17
                }

                TextField {
                    id: username
                    Layout.fillWidth: true
                    placeholderText: "Nom d'utilisateur"
                    text: userModel.lastUser
                    selectByMouse: true
                    color: ink
                    font.pixelSize: 16
                    leftPadding: 18
                    background: Rectangle {
                        radius: 14
                        color: "#302d4568"
                        border.color: username.activeFocus ? accent : "#526b7195"
                    }
                    Keys.onReturnPressed: password.forceActiveFocus()
                }

                TextField {
                    id: password
                    Layout.fillWidth: true
                    placeholderText: "Mot de passe"
                    echoMode: TextInput.Password
                    selectByMouse: true
                    color: ink
                    font.pixelSize: 16
                    leftPadding: 18
                    background: Rectangle {
                        radius: 14
                        color: "#302d4568"
                        border.color: password.activeFocus ? accent : "#526b7195"
                    }
                    Keys.onReturnPressed: root.submit()
                }

                ComboBox {
                    id: session
                    Layout.fillWidth: true
                    model: sessionModel
                    textRole: "name"
                    currentIndex: sessionModel.lastIndex
                    font.pixelSize: 15
                    contentItem: Text {
                        leftPadding: 14
                        text: session.displayText
                        color: ink
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                    }
                    background: Rectangle {
                        radius: 14
                        color: "#302d4568"
                        border.color: session.activeFocus ? accent : "#526b7195"
                    }
                }

                Label {
                    Layout.fillWidth: true
                    visible: message.length > 0
                    text: message
                    color: "#ffb8c2"
                    wrapMode: Text.WordWrap
                }

                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 54
                    enabled: !busy && username.text.trim().length > 0
                    onClicked: root.submit()
                    contentItem: Text {
                        text: root.busy ? "Connexion…" : "Se connecter"
                        color: "white"
                        font.pixelSize: 16
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle {
                        radius: 16
                        gradient: Gradient {
                            GradientStop { position: 0; color: "#287df5" }
                            GradientStop { position: 1; color: "#9254ef" }
                        }
                        opacity: parent.enabled ? 1 : 0.55
                    }
                }

                Item { Layout.fillHeight: true }
            }

            Rectangle {
                Layout.fillHeight: true
                Layout.preferredWidth: 1
                width: 1
                color: "#32ffffff"
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 0.8
                spacing: 14

                Item { Layout.fillHeight: true }
                Text {
                    text: "PLAINOS"
                    color: "#f7f7ff"
                    font.pixelSize: 36
                    font.weight: Font.Bold
                    font.letterSpacing: 5
                }
                Text {
                    text: "Simple. Powerful. Yours."
                    color: "#c5c8e7"
                    font.pixelSize: 17
                }
                Rectangle {
                    Layout.preferredWidth: 180
                    Layout.preferredHeight: 5
                    radius: 3
                    gradient: Gradient {
                        GradientStop { position: 0; color: accent }
                        GradientStop { position: 1; color: accent2 }
                    }
                }
                Text {
                    Layout.fillWidth: true
                    text: "Un espace à ton image.\nUn système qui te ressemble."
                    color: "#d8daf0"
                    font.pixelSize: 21
                    lineHeight: 1.35
                }
                Item { Layout.fillHeight: true }
                Label {
                    text: Qt.formatDateTime(new Date(), "dddd d MMMM")
                    color: "#aeb4d5"
                    font.pixelSize: 14
                }
            }
        }
    }

    function submit() {
        if (username.text.trim().length === 0 || busy)
            return
        message = ""
        busy = true
        sddm.login(username.text.trim(), password.text, session.currentIndex)
    }

    Connections {
        target: sddm
        function onLoginSucceeded() {
            root.busy = false
            password.text = ""
        }
        function onLoginFailed() {
            root.busy = false
            root.message = "Connexion impossible. Vérifie ton nom d'utilisateur et ton mot de passe."
            password.text = ""
            password.forceActiveFocus()
        }
    }

    Component.onCompleted: password.forceActiveFocus()
}
