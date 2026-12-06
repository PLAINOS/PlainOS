import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import PlainOS.Design as Design
Design.Window {
 id: window
 width: 1320; height: 850; minimumWidth: 840; minimumHeight: 600
 visible: true; title: qsTr("Plain Store — Applications for PlainOS")
 property string page: "home"
 property string category: ""
 property string categoryName: ""
 readonly property var colors: Design.Theme.colors
 color: colors.background
 property var categories: [
  {id:"Utility",name:qsTr("Accessories"),glyph:"✧"},{id:"Network",name:qsTr("Internet"),glyph:"◎"},
  {id:"Office",name:qsTr("Office"),glyph:"▣"},{id:"Game",name:qsTr("Games"),glyph:"✜"},
  {id:"Graphics",name:qsTr("Graphics"),glyph:"◈"},{id:"AudioVideo",name:qsTr("Multimedia"),glyph:"♫"},
  {id:"Development",name:qsTr("Development"),glyph:"‹/›"},{id:"Education",name:qsTr("Education"),glyph:"◇"},
  {id:"Science",name:qsTr("Science"),glyph:"△"},{id:"System",name:qsTr("System tools"),glyph:"⚙"},
  {id:"Accessibility",name:qsTr("Accessibility"),glyph:"⊕"},{id:"Settings",name:qsTr("Configuration"),glyph:"☷"}
 ]
 function navigate(p) { category="";categoryName="";searchBox.clear();page=p;store.search("","",p==="categories"?"catalog":p) }
 function openDetails(key) { store.openApp(key);page="details" }
 onClosing: function(close) { if(store.busy) { close.accepted=false; closeWarning.open() } }
 header: Rectangle {
  height: 84; color: colors.background
  RowLayout {
   anchors.fill: parent; anchors.leftMargin: 24; anchors.rightMargin: 24; spacing: 14
   Design.Icon { name:"store"; Layout.preferredWidth: 43; Layout.preferredHeight: 43 }
   ColumnLayout { spacing: 3; Layout.preferredWidth: 170
    Label { text: "Plain Store"; font.pixelSize: (Design.Theme.typography.section-1)*Design.Theme.textScale; font.bold: true; color: colors.text }
    Label { text: qsTr("Your software, your choice."); font.pixelSize: (Design.Theme.typography.caption-1)*Design.Theme.textScale; color: colors.muted }
   }
   Design.SearchField { id: searchBox; Layout.fillWidth: true; Layout.preferredHeight: 43; placeholderText: qsTr("Search applications…"); color: colors.text; placeholderTextColor: colors.muted; rightPadding: 15; selectByMouse: true; Accessible.name: qsTr("Search applications")
    onTextEdited: {page="catalog";searchDelay.restart()}
    Keys.onEscapePressed: {clear();navigate("home")}
   }
   StoreButton { Layout.preferredWidth: 43; text: Design.Appearance.darkMode?"☀":"☾"; Accessible.name: qsTr("Switch appearance"); onClicked: Design.Appearance.darkMode=!Design.Appearance.darkMode }
   StoreButton { Layout.preferredWidth: 43; text: "↻"; Accessible.name: qsTr("Reload local catalog"); enabled: !store.loading&&!store.busy; onClicked: store.reload() }
  }
 }
 Timer { id: searchDelay; interval: 180; onTriggered: store.search(searchBox.text,category,"catalog") }
 ColumnLayout {
  anchors.fill: parent; anchors.leftMargin: 18; anchors.rightMargin: 18; anchors.bottomMargin: 12; spacing: 10
  Rectangle {
   visible: !!store.error; color: Design.Theme.colors.errorBackground; radius: Design.Theme.radius.control; Layout.fillWidth: true; implicitHeight: errorRow.implicitHeight+18
   RowLayout { id: errorRow; anchors.fill: parent; anchors.margins: 9
    Label { text: store.error; color: colors.text; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true; textFormat: Text.PlainText }
    StoreButton { text: "×"; Accessible.name: qsTr("Dismiss error"); onClicked: store.clearError() }
   }
  }
  RowLayout {
   Layout.fillWidth: true; Layout.fillHeight: true; spacing: 22
   Sidebar { colors: window.colors; current: page; Layout.preferredWidth: window.width<1000?177:202; Layout.fillHeight: true; onNavigate: function(p) { window.navigate(p) } }
   ColumnLayout {
    Layout.fillWidth: true; Layout.fillHeight: true; spacing: 15
    RowLayout {
     visible: page!=="home"; Layout.fillWidth: true
     StoreButton { visible: page==="details"; text: "‹ "+qsTr("Back"); onClicked: window.navigate("home") }
     Label { text: page==="categories"?qsTr("Explore categories"):page==="installed"?qsTr("Installed applications"):page==="updates"?qsTr("Available updates"):page==="downloads"?qsTr("Downloads & activity"):page==="history"?qsTr("Operation history"):page==="settings"?qsTr("Store settings"):page==="details"?qsTr("Application details"):page==="recent"?qsTr("Recent releases in the catalog"):categoryName||qsTr("Explore applications"); color: colors.text; font.pixelSize: (Design.Theme.typography.title-1)*Design.Theme.textScale; font.bold: true; Layout.fillWidth: true; elide: Text.ElideRight }
     StoreButton { visible: page==="updates"; text: qsTr("Check updates"); enabled: !store.busy&&!store.loading; onClicked: store.scanUpdates() }
    }
    Rectangle {
     visible: page==="home"; Layout.fillWidth: true; Layout.preferredHeight: window.height<760?195:246; radius: Design.Theme.radius.large; clip: true
     gradient: Gradient { orientation: Gradient.Horizontal; GradientStop { position:0;color:Design.Theme.colors.heroStart } GradientStop { position:0.62;color:Design.Theme.colors.heroMid } GradientStop { position:1;color:Design.Theme.colors.heroEnd } }
     Rectangle { width: 360; height: 360; radius: 90; rotation: 35; color:Design.Theme.brand.violet; opacity: .55; anchors.right: parent.right; anchors.rightMargin: -100; anchors.top: parent.top; anchors.topMargin: -180 }
     Rectangle { width: 210; height: 210; radius: 52; rotation: 35; color:Design.Theme.colors.cyan; opacity: .15; anchors.right: parent.right; anchors.rightMargin: 40; anchors.bottom: parent.bottom; anchors.bottomMargin: -130 }
     Design.Icon { visible: window.width>1050; name: "store"; width: 137; height: 137; anchors.right: parent.right; anchors.rightMargin: 55; anchors.verticalCenter: parent.verticalCenter; rotation: -7 }
     ColumnLayout {
      anchors.left: parent.left; anchors.top: parent.top; anchors.bottom: parent.bottom; anchors.margins: 29; spacing: 9; width: parent.width*(window.width>1050?.67:.92)
      Label { text: qsTr("THE PLAINOS SELECTION"); font.pixelSize: (Design.Theme.typography.caption-1)*Design.Theme.textScale; font.letterSpacing: 2.5; color: Design.Theme.colors.heroMuted }
      Label { text: qsTr("Good software.\nSimply yours."); font.pixelSize: (window.height<760?Design.Theme.typography.title:Design.Theme.typography.display)*Design.Theme.textScale; font.bold: true; color: Design.Theme.colors.onPrimary; lineHeight: 1.05; Layout.fillWidth: true; wrapMode: Text.Wrap }
      Label { text: qsTr("Discover Debian applications and choose your sources."); color: Design.Theme.colors.heroMuted; font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale; wrapMode: Text.Wrap; Layout.fillWidth: true }
      Item { Layout.fillHeight: true }
      StoreButton { text: qsTr("Explore the catalog")+"  →"; highlighted: true; onClicked: window.navigate("catalog") }
     }
    }
    Flow {
     visible: page==="home"; Layout.fillWidth: true; spacing: 8
     Repeater { model: categories.slice(0,6)
      delegate: StoreButton { required property var modelData; text:modelData.glyph+"  "+modelData.name; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale; onClicked: {window.category=modelData.id;window.categoryName=modelData.name;page="catalog";store.search("",window.category,"catalog")} }
     }
    }
    RowLayout {
     visible: page==="home"; Layout.fillWidth: true
     Label { text: qsTr("Worth discovering"); font.pixelSize: (Design.Theme.typography.section+2)*Design.Theme.textScale; font.bold: true; color: colors.text; Layout.fillWidth: true }
     Label { text: qsTr("Editorial picks · no paid rankings"); font.pixelSize: (Design.Theme.typography.caption-1)*Design.Theme.textScale; color: colors.muted }
    }
    Loader { Layout.fillWidth: true; Layout.fillHeight: true; active: true
     sourceComponent: page==="details"?detailComponent:page==="settings"?settingsComponent:page==="categories"?categoriesComponent:page==="history"?historyComponent:page==="downloads"?activityComponent:catalogComponent
    }
   }
  }
  RowLayout {
   Layout.fillWidth: true
   BusyIndicator { running: store.loading||store.busy; visible: running; Layout.preferredWidth: 20; Layout.preferredHeight: 20 }
   Label { text: store.status||qsTr("Ready to explore your applications"); color: colors.muted; font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale; Layout.fillWidth: true; elide: Text.ElideRight; textFormat: Text.PlainText }
   Label { text: qsTr("%1 catalog entries").arg(store.catalogCount); color: colors.muted; font.pixelSize: (Design.Theme.typography.caption-1)*Design.Theme.textScale }
  }
 }
 Component { id: detailComponent; DetailsPage { colors: window.colors } }
 Component { id: settingsComponent; SettingsPage { colors: window.colors } }
 Component { id: catalogComponent
  Item {
   GridView {
    id: grid; anchors.fill: parent; clip: true; model: store.apps
    property int columns: Math.max(2,Math.floor(width/270))
    cellWidth: width/columns; cellHeight: 158
    ScrollBar.vertical: ScrollBar {}
    delegate: AppCard { required property var modelData; width: grid.cellWidth-12; height: grid.cellHeight-12; colors: window.colors; appData: modelData; onOpenRequested: function(key) { window.openDetails(key) } }
   }
   Label { visible: !store.loading&&store.apps.length===0; anchors.centerIn: parent; width: parent.width*.8; horizontalAlignment: Text.AlignHCenter; wrapMode: Text.Wrap; color: colors.muted
    text: page==="updates"?qsTr("Check for updates to read the package managers' current results. No update will be installed automatically."):page==="recent"?qsTr("No release dates are available in this catalog."):qsTr("No application matches this view. Try another search or reload the catalog.") }
  }
 }
 Component { id: categoriesComponent
  GridView {
   id: catGrid; clip: true; model: window.categories; cellWidth: width/Math.max(2,Math.floor(width/205)); cellHeight: 140
   delegate: StoreButton { required property var modelData; width:catGrid.cellWidth-12;height:128
    contentItem: Column { spacing: 11; topPadding: 17
     Label { text:modelData.glyph; color: Design.Theme.brand.violet; font.pixelSize: Design.Theme.typography.display*Design.Theme.textScale; anchors.horizontalCenter: parent.horizontalCenter }
     Label { text:modelData.name; color:colors.text; anchors.horizontalCenter: parent.horizontalCenter }
    }
    background: Rectangle {radius: Design.Theme.radius.card;color:parent.hovered?colors.hover:colors.panel;border.color:colors.border}
    onClicked: {window.category=modelData.id;window.categoryName=modelData.name;page="catalog";store.search("",window.category,"catalog")}
   }
  }
 }
 Component { id: activityComponent
  ScrollView {
   clip: true
   ColumnLayout { width: parent.availableWidth; spacing: 16
    Label { text: store.busy?qsTr("A package-manager operation is running"):qsTr("No active package transaction"); color: colors.text; font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale; wrapMode: Text.Wrap; Layout.fillWidth: true }
    Label { text: qsTr("Progress and messages below come from the package manager. An unknown percentage is shown as indeterminate, never estimated by the interface."); color: colors.muted; wrapMode: Text.Wrap; Layout.fillWidth: true }
    Design.ProgressBar { Layout.fillWidth: true; from:0;to:100;value:Math.max(0,store.progress);indeterminate:store.busy&&store.progress<0 }
    Label { text:store.status;color:colors.cyan;wrapMode:Text.WrapAnywhere;Layout.fillWidth:true;textFormat:Text.PlainText }
    StoreButton {text:qsTr("Request cancellation");enabled:store.busy;onClicked:store.cancel()}
    Design.TextArea {text:store.output||qsTr("No transaction output yet.");readOnly:true;selectByMouse:true;wrapMode:Text.WrapAnywhere;Layout.fillWidth:true;font.family:"monospace";font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale}
   }
  }
 }
 Component { id: historyComponent
  ColumnLayout {
   Label { text:qsTr("Stored locally. Interrupted or failed operations are never reported as successful.");color:colors.muted;wrapMode:Text.Wrap;Layout.fillWidth:true }
   ListView { Layout.fillWidth:true;Layout.fillHeight:true;spacing:9;clip:true;model:store.history;ScrollBar.vertical:ScrollBar{}
    delegate: Rectangle { required property var modelData; width:ListView.view.width;height:100;radius: Design.Theme.radius.control;color:colors.panel;border.color:colors.border
     ColumnLayout {anchors.fill:parent;anchors.margins:12;spacing:5
      Label {text:(modelData.application||modelData.package||"")+" · "+modelData.action;color:colors.text;font.bold:true;textFormat:Text.PlainText}
      Label {text:modelData.time+" · "+modelData.source;color:colors.muted;font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale;textFormat:Text.PlainText}
      Label {text:modelData.result==="success"?qsTr("Completed"):modelData.result==="failed"?qsTr("Failed"):modelData.result==="interrupted"?qsTr("Interrupted — check the system state"):qsTr("Started");color:modelData.result==="success"?colors.cyan:colors.warning;font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale}
      Label {text:modelData.error||"";visible:!!modelData.error;color:colors.warning;Layout.fillWidth:true;elide:Text.ElideRight;textFormat:Text.PlainText}
     }
    }
   }
   StoreButton {text:qsTr("Clear local history…");enabled:!store.busy;onClicked:clearHistoryDialog.open()}
  }
 }
 Design.Dialog { id:clearHistoryDialog;anchors.centerIn:Overlay.overlay;modal:true;title:qsTr("Clear operation history?");standardButtons:Dialog.Ok|Dialog.Cancel;onAccepted:store.clearHistory() }
 Design.Dialog { id:closeWarning;anchors.centerIn:Overlay.overlay;modal:true;title:qsTr("An operation is still running");standardButtons:Dialog.Ok
  Label {text:qsTr("Wait for the package manager or request cancellation in Activity. Closing the window must not interrupt dpkg.");width:380;wrapMode:Text.Wrap}
 }
 Popup {
  id:confirmation; anchors.centerIn:Overlay.overlay; width:Math.min(window.width-70,760);height:Math.min(window.height-70,690)
  modal:true;closePolicy:Popup.NoAutoClose;visible:Object.keys(store.pending).length>0;padding:22
  background:Rectangle {color:colors.panel;radius: Design.Theme.radius.large;border.color:Design.Theme.brand.violet}
  ColumnLayout {
   anchors.fill:parent;spacing:14
   Label {text:store.pending.title||qsTr("Confirm changes");font.pixelSize: (Design.Theme.typography.section+2)*Design.Theme.textScale;font.bold:true;color:colors.text;wrapMode:Text.Wrap;Layout.fillWidth:true;textFormat:Text.PlainText}
   Label {text:store.pending.warning||"";color:colors.warning;wrapMode:Text.Wrap;Layout.fillWidth:true}
   Label {text:qsTr("Exact changes proposed by the package manager:");color:colors.muted}
   ScrollView {Layout.fillWidth:true;Layout.fillHeight:true;clip:true
    ColumnLayout {width:confirmation.width-65;spacing:9
     Repeater {model:store.pending.operations||[]
      delegate: Label {required property var modelData;text:(modelData.action||"")+"  "+(modelData.id||"")+(modelData.downloadBytes?"  · "+Number(modelData.downloadBytes/1048576).toFixed(1)+" MiB":"");color:colors.text;wrapMode:Text.WrapAnywhere;Layout.fillWidth:true;font.family:"monospace";font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale;textFormat:Text.PlainText}
     }
     Design.TextArea {visible:!!store.pending.permissions;text:store.pending.permissions||"";readOnly:true;selectByMouse:true;wrapMode:Text.WrapAnywhere;Layout.fillWidth:true;font.family:"monospace";font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale}
    }
   }
   Label {text:qsTr("This approval expires after two minutes. Nothing is installed until you authorize it.");color:colors.muted;font.pixelSize: Design.Theme.typography.caption*Design.Theme.textScale;wrapMode:Text.Wrap;Layout.fillWidth:true}
   RowLayout {Layout.alignment:Qt.AlignRight;spacing:12
    StoreButton {text:qsTr("Cancel");onClicked:store.reject()}
    StoreButton {text:qsTr("Authorize changes");highlighted:true;onClicked:store.approve(store.pending.token||"")}
   }
  }
 }
}
