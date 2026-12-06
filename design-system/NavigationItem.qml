import QtQuick
import QtQuick.Layouts
Button {
 id:control
 property bool selected:false
 implicitHeight:46
 background:Rectangle {
  radius:Theme.radius.control
  color:control.selected?Theme.colors.selected:control.hovered?Theme.colors.hover:"transparent"
  border.width:control.activeFocus?2:control.selected?1:0
  border.color:control.activeFocus?Theme.colors.focus:Theme.brand.violet
 }
 contentItem:RowLayout {
  spacing:Theme.spacing.md
  Icon {name:control.iconName;Layout.preferredWidth:21;Layout.preferredHeight:21;Accessible.ignored:true}
  Text {text:control.text;font:control.font;color:control.selected?Theme.colors.onPrimary:Theme.colors.text;Layout.fillWidth:true;elide:Text.ElideRight;textFormat:Text.PlainText;verticalAlignment:Text.AlignVCenter}
 }
 leftPadding:Theme.spacing.md
}
