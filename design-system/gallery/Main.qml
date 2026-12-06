import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import PlainOS.Design as Design
Design.Window {
 id:window
 width:1200;height:850;minimumWidth:800;minimumHeight:650;visible:true
 title:qsTr("PlainOS — Design system")
 property int actions:0
 header:Rectangle {
  height:68;color:Design.Theme.colors.panel
  RowLayout {anchors.fill:parent;anchors.margins:16;spacing:12
   Design.Icon {name:"plainos";Layout.preferredWidth:32;Layout.preferredHeight:32}
   Label {text:"PlainOS";font.bold:true;font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale;color:Design.Theme.colors.text}
   Label {text:qsTr("Native component library");color:Design.Theme.colors.muted;Layout.fillWidth:true}
   Design.Switch {text:qsTr("Dark appearance");checked:Design.Appearance.darkMode;onToggled:Design.Appearance.darkMode=checked}
   Design.Button {text:qsTr("Menu");onClicked:mainMenu.popup();Design.Menu {id:mainMenu;Design.MenuItem {text:qsTr("Reset appearance");onTriggered:Design.Appearance.resetAppearance()}}}
  }
 }
 RowLayout {
  anchors.fill:parent;anchors.margins:24;spacing:24
  Design.Surface {
   Layout.preferredWidth:205;Layout.fillHeight:true
   ColumnLayout {anchors.fill:parent;anchors.margins:12;spacing:8
    Label {text:qsTr("COMPONENTS");font.letterSpacing:2;color:Design.Theme.colors.muted;Layout.margins:8}
    Design.NavigationItem {text:qsTr("Overview");iconName:"home";selected:true;Layout.fillWidth:true;onClicked:content.flickableItem.contentY=0}
    Design.NavigationItem {text:qsTr("Appearance");iconName:"settings";Layout.fillWidth:true;onClicked:appearanceDialog.open()}
    Item {Layout.fillHeight:true}
    Label {text:"1.0 · Qt 6 / QML";color:Design.Theme.colors.muted;Layout.margins:8}
   }
  }
  ScrollView {id:content;Layout.fillWidth:true;Layout.fillHeight:true;clip:true
   ColumnLayout {width:content.availableWidth;spacing:20
    Rectangle {Layout.fillWidth:true;implicitHeight:154;radius:Design.Theme.radius.large
     gradient:Gradient {orientation:Gradient.Horizontal;GradientStop {position:0;color:Design.Theme.colors.heroStart}GradientStop {position:.6;color:Design.Theme.colors.heroMid}GradientStop {position:1;color:Design.Theme.colors.heroEnd}}
     ColumnLayout {anchors.fill:parent;anchors.margins:24;spacing:8
      Label {text:qsTr("One identity. Every surface.");color:Design.Theme.colors.heroText;font.pixelSize: (Design.Theme.typography.title+4)*Design.Theme.textScale;font.bold:true}
      Label {text:qsTr("Shared tokens, real controls, no simulated applications.");color:Design.Theme.colors.heroMuted;wrapMode:Text.Wrap;Layout.fillWidth:true}
      Label {text:"PlainOS — Simple Outside. Powerful Inside.";color:Design.Theme.colors.heroMuted;font.pixelSize: (Design.Theme.typography.body-1)*Design.Theme.textScale}
     }
    }
    Design.Card {Layout.fillWidth:true;implicitHeight:190
     ColumnLayout {anchors.fill:parent;anchors.margins:20;spacing:14
      Label {text:qsTr("Actions and navigation");color:Design.Theme.colors.text;font.pixelSize: Design.Theme.typography.section*Design.Theme.textScale;font.bold:true}
      RowLayout {spacing:12
       Design.Button {text:qsTr("Primary action");highlighted:true;iconName:"check";onClicked:window.actions++}
       Design.Button {text:qsTr("Secondary action");onClicked:appearanceDialog.open()}
       Design.Button {text:qsTr("Unavailable");enabled:false}
      }
      Label {text:qsTr("Actions triggered: %1").arg(window.actions);color:Design.Theme.colors.muted}
      Design.ProgressBar {Layout.fillWidth:true;value:Math.min(1,window.actions/10)}
     }
    }
    Design.Card {Layout.fillWidth:true;implicitHeight:178
     ColumnLayout {anchors.fill:parent;anchors.margins:20;spacing:12
      Design.SearchField {placeholderText:qsTr("Filter original icons…");id:filter;Layout.fillWidth:true}
      Flow {Layout.fillWidth:true;spacing:14
       Repeater {model:["plainos","files","store","terminal","ai","config","gaming","settings","monitor","security","browser"]
        delegate:Design.Icon {required property string modelData;name:modelData;width:38;height:38;visible:filter.text.length===0||modelData.indexOf(filter.text.toLowerCase())>=0;Accessible.name:modelData}
       }
      }
      Label {text:qsTr("Original vector symbols · violet to cyan");color:Design.Theme.colors.muted}
     }
    }
    Label {text:qsTr("Changes are saved to your PlainOS appearance preferences. No package or desktop layout is modified.");wrapMode:Text.Wrap;Layout.fillWidth:true;color:Design.Theme.colors.muted}
    Label {text:Design.Appearance.lastError;visible:text.length>0;wrapMode:Text.Wrap;Layout.fillWidth:true;color:Design.Theme.colors.warning}
   }
  }
 }
 Design.Dialog {
  id:appearanceDialog;title:qsTr("Appearance");modal:true;anchors.centerIn:Overlay.overlay;width:480;standardButtons:Dialog.Close
  ColumnLayout {width:parent.width;spacing:12
   Design.Switch {text:qsTr("Reduce animations");checked:Design.Appearance.reducedMotion;onToggled:Design.Appearance.reducedMotion=checked}
   Design.CheckBox {text:qsTr("Stronger outlines");checked:Design.Appearance.highContrast;onToggled:Design.Appearance.highContrast=checked}
   Design.ComboBox {model:["85%","100%","115%","130%","160%"];currentIndex:[0.85,1,1.15,1.3,1.6].indexOf(Design.Appearance.textScale);onActivated:Design.Appearance.textScale=[0.85,1,1.15,1.3,1.6][currentIndex]}
   Design.Button {text:qsTr("Reset appearance");onClicked:Design.Appearance.resetAppearance()}
  }
 }
}
