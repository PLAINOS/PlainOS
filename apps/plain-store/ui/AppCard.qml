import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import PlainOS.Design as Design
Rectangle {
 id: card
 required property var appData
 required property var colors
 signal openRequested(string key)
 radius: Design.Theme.radius.card; color: tap.hovered?colors.hover:colors.panel; border.color: tap.hovered?Design.Theme.brand.violet:colors.border
 HoverHandler { id: tap }
 ColumnLayout {
  anchors.fill: parent; anchors.margins: 17; spacing: 12
  RowLayout {
   Layout.fillWidth: true; spacing: 12
   Image { source: "image://apps/"+encodeURIComponent(card.appData.icon||card.appData.package||""); sourceSize.width: 48; sourceSize.height: 48; Layout.preferredWidth: 48; Layout.preferredHeight: 48 }
   ColumnLayout {
    Layout.fillWidth: true; spacing: 5
    Label { text: card.appData.name||""; font.bold: true; font.pixelSize: (Design.Theme.typography.body+1)*Design.Theme.textScale; color: colors.text; elide: Text.ElideRight; Layout.fillWidth: true; textFormat: Text.PlainText }
    Label { text: card.appData.summary||qsTr("Description not available"); color: colors.muted; elide: Text.ElideRight; Layout.fillWidth: true; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale; textFormat: Text.PlainText }
   }
  }
  Item { Layout.fillHeight: true }
  RowLayout {
   Layout.fillWidth: true
   Rectangle { color: colors.tag; radius: Design.Theme.radius.small; implicitWidth: sourceLabel.implicitWidth+15; implicitHeight: 23
    Label { id: sourceLabel; anchors.centerIn: parent; text: card.appData.format||""; font.pixelSize: (Design.Theme.typography.caption-1)*Design.Theme.textScale; color: colors.muted }
   }
   Label { visible: !!card.appData.installed; text: "✓ "+qsTr("Installed"); color: colors.cyan; font.pixelSize: (Design.Theme.typography.caption-1)*Design.Theme.textScale }
   Item { Layout.fillWidth: true }
   StoreButton { text: qsTr("Details"); font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale; onClicked: card.openRequested(card.appData.key); Accessible.name: qsTr("Details for %1").arg(card.appData.name||"") }
  }
 }
}
