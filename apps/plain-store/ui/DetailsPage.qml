import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import PlainOS.Design as Design
ScrollView {
 id: details
 required property var colors
 property var app: store.selected
 clip: true
 ColumnLayout {
  width: details.availableWidth; spacing: 18
  RowLayout {
   Layout.fillWidth: true; spacing: 22
   Image { source:"image://apps/"+encodeURIComponent(details.app.icon||details.app.package||""); sourceSize.width: 88; sourceSize.height: 88; Layout.preferredWidth: 88; Layout.preferredHeight: 88 }
   ColumnLayout { Layout.fillWidth: true
    Label { text: details.app.name||qsTr("Application"); font.pixelSize: (Design.Theme.typography.title+4)*Design.Theme.textScale; font.bold: true; color: colors.text; wrapMode: Text.Wrap; Layout.fillWidth: true; textFormat: Text.PlainText }
    Label { text: details.app.summary||""; color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true; textFormat: Text.PlainText }
    Label { text: details.app.publisher?qsTr("Publisher: %1").arg(details.app.publisher):qsTr("Publisher not provided by the catalog"); color: colors.muted; font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale; textFormat: Text.PlainText }
   }
  }
  Rectangle { Layout.fillWidth: true; implicitHeight: trustLabel.implicitHeight+24; radius: Design.Theme.radius.control; color: colors.tag
   Label { id: trustLabel; anchors.fill: parent; anchors.margins: 12; text: qsTr("Publisher identity has not been independently verified by PlainOS. A signed repository is not a guarantee about an application's behavior."); wrapMode: Text.Wrap; color: colors.muted; font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale }
  }
  RowLayout {
   Layout.fillWidth: true
   Label { text: qsTr("Source"); color: colors.muted }
   Design.ComboBox { Layout.fillWidth: true; model: details.app.sources||[]; textRole:"label"; onActivated: store.openApp(model[currentIndex].key)
    currentIndex: { let s=details.app.sources||[]; for(let i=0;i<s.length;i++)if(s[i].key===details.app.key)return i;return 0; }
   }
   StoreButton { text: (details.app.packageId||details.app.updateAvailable)?qsTr("Update"):details.app.installed?qsTr("Remove"):qsTr("Install"); highlighted: true
    enabled: !!details.app.key&&!store.busy&&!store.loading&&Object.keys(store.pending).length===0
    onClicked: store.prepare((details.app.packageId||details.app.updateAvailable)?"update":details.app.installed?"remove":"install",details.app.key)
   }
  }
  GridLayout {
   columns: 2; columnSpacing: 30; rowSpacing: 9; Layout.fillWidth: true
   Label { text: qsTr("Package / ref"); color: colors.muted }
   Label { text: details.app.package||"—"; color: colors.text; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true; textFormat: Text.PlainText }
   Label { text: qsTr("Version"); color: colors.muted }
   Label { text: details.app.version||qsTr("Not provided"); color: colors.text; textFormat: Text.PlainText }
   Label { text: qsTr("Download size"); color: colors.muted }
   Label { text: details.app.downloadSize||qsTr("Resolved by the package manager"); color: colors.text }
   Label { text: qsTr("Installed size"); color: colors.muted }
   Label { text: details.app.installedSize||qsTr("Not provided"); color: colors.text }
   Label { text: qsTr("Maintainer"); color: colors.muted }
   Label { text: details.app.maintainer||qsTr("Not provided"); color: colors.text; wrapMode: Text.Wrap; Layout.fillWidth: true; textFormat: Text.PlainText }
   Label { text: qsTr("License"); color: colors.muted }
   Label { text: details.app.license||qsTr("See package documentation"); color: colors.text; wrapMode: Text.Wrap; Layout.fillWidth: true; textFormat: Text.PlainText }
  }
  Label { text: qsTr("About this application"); font.bold: true; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; color: colors.text }
  Label { text: details.app.description||qsTr("No detailed description is available in the local metadata."); wrapMode: Text.Wrap; Layout.fillWidth: true; color: colors.muted; lineHeight: 1.4; textFormat: Text.PlainText }
  Label { text: qsTr("Screenshots"); font.bold: true; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; color: colors.text }
  Label { visible: !(details.app.screenshots||[]).length; text: qsTr("No supported screenshot was supplied by the catalog. No preview has been fabricated."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
  StoreButton { visible: (details.app.screenshots||[]).length>0&&!store.remoteImages; text: qsTr("Allow images from catalog servers"); onClicked: store.remoteImages=true }
  Repeater { model: store.remoteImages?(details.app.screenshots||[]):[]
   delegate: ColumnLayout { required property var modelData; Layout.fillWidth: true
    Image { source: modelData.url; Layout.fillWidth: true; Layout.preferredHeight: 280; fillMode: Image.PreserveAspectFit; asynchronous: true }
    Label { text: modelData.caption||""; visible: !!text; color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true; textFormat: Text.PlainText; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale }
   }
  }
  Label { text: details.app.format==="Flatpak"?qsTr("Flatpak permissions and metadata"):qsTr("Dependencies"); font.bold: true; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; color: colors.text }
  Design.TextArea { text: details.app.format==="Flatpak"?(details.app.permissions||details.app.error||qsTr("Permissions are also shown during transaction resolution.")):(details.app.dependencies||qsTr("Dependency details not provided.")); readOnly: true; selectByMouse: true; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true; font.family: "monospace"; font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale }
  Label { visible: details.app.format!=="Flatpak"; text: qsTr("APT source and candidate policy"); font.bold: true; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; color: colors.text }
  Design.TextArea { visible: details.app.format!=="Flatpak"; text: details.app.policy||qsTr("Loading package metadata…"); readOnly: true; selectByMouse: true; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true; font.family: "monospace"; font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale }
  Label { visible: !!details.app.error; text: details.app.error||""; color: colors.warning; wrapMode: Text.Wrap; Layout.fillWidth: true; textFormat: Text.PlainText }
  Item { height: 16 }
 }
}
