import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
Controls.Button {
 id: control
 property string iconName: ""
 implicitHeight: Theme.metrics.controlHeight
 implicitWidth: Math.max(72,contentItem.implicitWidth+2*Theme.spacing.lg)
 padding: Theme.spacing.sm
 hoverEnabled: true
 Accessible.name: text
 background: Rectangle {
  radius: Theme.radius.control
  gradient: Gradient {
   orientation:Gradient.Horizontal
   GradientStop {position:0;color:control.highlighted?(control.down?Theme.colors.primaryPressed:control.hovered?Theme.colors.primaryHover:Theme.colors.primaryStart):control.down?Theme.colors.border:control.hovered?Theme.colors.hover:Theme.colors.tag}
   GradientStop {position:1;color:control.highlighted?(control.down?Theme.colors.primaryPressed:Theme.colors.primaryEnd):control.down?Theme.colors.border:control.hovered?Theme.colors.hover:Theme.colors.tag}
  }
  border.width: control.activeFocus?Theme.metrics.focusWidth:Theme.highContrast?1:0
  border.color: control.activeFocus?Theme.colors.focus:Theme.outline
  opacity:control.enabled?1:0.45
 }
 contentItem: RowLayout {
  spacing:Theme.spacing.sm
  Item {Layout.fillWidth:true}
  Icon {name:control.iconName;visible:name.length>0;Layout.preferredWidth:20;Layout.preferredHeight:20;Accessible.ignored:true}
  Text {text:control.text;textFormat:Text.PlainText;font:control.font;color:control.highlighted?Theme.colors.onPrimary:Theme.colors.text;opacity:control.enabled?1:0.5;elide:Text.ElideRight;horizontalAlignment:Text.AlignHCenter;verticalAlignment:Text.AlignVCenter}
  Item {Layout.fillWidth:true}
 }
}
