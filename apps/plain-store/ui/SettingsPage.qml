import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import PlainOS.Design as Design
ScrollView {
 id: settings
 required property var colors
 clip: true
 ColumnLayout {
  width: settings.availableWidth; spacing: 18
  Label { text: qsTr("Make it yours"); color: colors.text; font.pixelSize: (Design.Theme.typography.title+2)*Design.Theme.textScale; font.bold: true }
  Design.Switch { text: qsTr("Dark appearance"); checked: Design.Appearance.darkMode; onToggled: Design.Appearance.darkMode=checked }
  Label { text: qsTr("Shared by PlainOS native applications. Desktop colors are selected separately in Plasma System Settings."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
  Design.Switch { text: qsTr("Reduce animations"); checked: Design.Appearance.reducedMotion; onToggled: Design.Appearance.reducedMotion=checked }
  Design.Switch { text: qsTr("Stronger outlines"); checked: Design.Appearance.highContrast; onToggled: Design.Appearance.highContrast=checked }
  RowLayout {
   Label { text: qsTr("Text size"); color: colors.text }
   Design.ComboBox { model: ["85%","100%","115%","130%","160%"]; currentIndex: [0.85,1,1.15,1.3,1.6].indexOf(Design.Appearance.textScale); onActivated: Design.Appearance.textScale=[0.85,1,1.15,1.3,1.6][currentIndex] }
  }
  Label { text: Design.Appearance.lastError; visible: text.length>0; color: colors.warning; wrapMode: Text.Wrap; Layout.fillWidth: true }
  Design.Switch { text: qsTr("Load remote screenshots"); checked: store.remoteImages; onToggled: store.remoteImages=checked }
  Label { text: qsTr("Remote images are off by default. Enabling them contacts the catalog's image servers. There is no telemetry or rating service."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
  Label { text: qsTr("Repositories and trust"); color: colors.text; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; font.bold: true }
  Label { text: qsTr("APT uses the system's configured repositories and Debian's authenticated metadata chain. Plain Store never adds an APT repository. Flatpak remotes must have signature verification enabled."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
  Flow { Layout.fillWidth: true; spacing: 10
   StoreButton { text: qsTr("Configure Flathub for this user…"); enabled: !store.busy&&!store.loading; onClicked: store.requestFlathub() }
   StoreButton { text: qsTr("Refresh repository metadata…"); enabled: !store.busy&&!store.loading; onClicked: store.requestRefresh() }
   StoreButton { text: qsTr("Reload local catalog"); enabled: !store.busy&&!store.loading; onClicked: store.reload() }
  }
  Design.TextArea { text: store.repositories||qsTr("The catalog has not loaded yet."); readOnly: true; selectByMouse: true; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true; font.family: "monospace"; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale }
  Label { text: qsTr("Plasma integration"); color: colors.text; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; font.bold: true }
  Label { text: qsTr("The Applications menu entry is installed with the DEB package. Pinning is optional and preserves your current dock layout."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
  StoreButton { text: qsTr("Pin Plain Store to my Plasma dock…"); onClicked: pinDialog.open() }
  Label { text: qsTr("Plain Store 0.3 · Debian 13 · Qt 6\nOriginal PlainOS interface. Package transactions: PackageKit/APT and libflatpak."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
 }
 Design.Dialog { id: pinDialog; width: 440; anchors.centerIn: Overlay.overlay; modal: true; title: qsTr("Pin to your dock?"); standardButtons: Dialog.Ok|Dialog.Cancel; onAccepted: store.pinToDock()
  Label { text: qsTr("Add Plain Store to the existing icon-only task manager. No panel will be created or removed."); width: 360; wrapMode: Text.Wrap }
 }
}
