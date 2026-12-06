import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import PlainOS.Design as Design
Rectangle {
 id: side
 required property var colors
 required property string current
 signal navigate(string page)
 color: colors.panel
 radius: Design.Theme.radius.large
 ColumnLayout {
  anchors.fill: parent; anchors.margins: 14; spacing: 7
  Label { text: "PLAINOS"; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale; font.letterSpacing: 3; color: colors.muted; Layout.leftMargin: 12; Layout.bottomMargin: 16 }
  Repeater {
   model: [
    {key:"home",symbol:"⌂",label:qsTr("Home")},
    {key:"categories",symbol:"▦",label:qsTr("Categories")},
    {key:"recent",symbol:"✧",label:qsTr("Recent releases")},
    {key:"installed",symbol:"✓",label:qsTr("Installed apps")},
    {key:"updates",symbol:"↻",label:qsTr("Updates")},
    {key:"downloads",symbol:"↓",label:qsTr("Activity")},
    {key:"history",symbol:"◷",label:qsTr("History")}
   ]
   delegate: Design.NavigationItem {
    required property var modelData
    Layout.fillWidth: true; Layout.preferredHeight: 45
    text: modelData.label
    iconName: modelData.key==="downloads"?"download":modelData.key
    selected: side.current===modelData.key
    Accessible.name: modelData.label
    onClicked: side.navigate(modelData.key)
   }
  }
  Item { Layout.fillHeight: true }
  Rectangle { Layout.fillWidth: true; height: 1; color: colors.border; Layout.bottomMargin: 8 }
  Design.NavigationItem { iconName: "settings"; selected: side.current==="settings"; text: qsTr("Settings"); Layout.fillWidth: true; flat: true; onClicked: side.navigate("settings") }
  Label { text: qsTr("Debian 13 · amd64\nAPT + Flatpak"); color: colors.muted; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale; lineHeight: 1.5; Layout.margins: 12 }
 }
}
