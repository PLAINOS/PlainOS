// SPDX-License-Identifier: GPL-3.0-or-later
// Pile de notifications en haut à droite. Le texte est affiché brut ; l'expiration
// est gérée par NotificationCenter côté C++.
import QtQuick
import QtQuick.Controls

Item {
    id: toasts

    // model : NotificationCenter (rôles notificationId, app, summary, body, urgency)
    property var model: null
    property Item backdrop: null

    ListView {
        id: list
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 16
        anchors.rightMargin: 16
        width: 360
        height: parent.height - 32
        spacing: 10
        interactive: false
        model: toasts.model

        add: Transition {
            NumberAnimation { properties: "opacity,x"; from: 0; to: 1; duration: Tokens.motionBaseMs; easing.type: Easing.OutCubic }
        }
        remove: Transition {
            NumberAnimation { property: "opacity"; to: 0; duration: Tokens.motionFastMs }
        }

        delegate: GlassSurface {
            id: toast
            required property int notificationId
            required property string app
            required property string summary
            required property string body
            required property int urgency

            width: list.width
            height: column.implicitHeight + 28
            radius: Tokens.radiusMedium
            backdrop: toasts.backdrop

            Column {
                id: column
                anchors.left: parent.left
                anchors.right: closeButton.left
                anchors.top: parent.top
                anchors.margins: 14
                spacing: 4

                Text {
                    width: parent.width
                    text: toast.app
                    color: Tokens.muted
                    font.pixelSize: 11
                    elide: Text.ElideRight
                }
                Text {
                    width: parent.width
                    text: toast.summary
                    color: toast.urgency >= 2 ? Tokens.warning : Tokens.text
                    font.pixelSize: 14
                    font.bold: true
                    wrapMode: Text.WordWrap
                }
                Text {
                    width: parent.width
                    visible: toast.body.length > 0
                    text: toast.body
                    color: Tokens.text
                    font.pixelSize: 13
                    wrapMode: Text.WordWrap
                    maximumLineCount: 4
                    elide: Text.ElideRight
                }
            }

            ToolButton {
                id: closeButton
                anchors.top: parent.top
                anchors.right: parent.right
                anchors.margins: 6
                text: "×"
                font.pixelSize: 18
                Accessible.name: qsTr("Fermer la notification")
                onClicked: toasts.model.dismiss(toast.notificationId)
                background: Rectangle { color: "transparent" }
                contentItem: Text {
                    text: closeButton.text
                    color: Tokens.muted
                    font: closeButton.font
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }
}
