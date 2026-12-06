import QtQuick
import QtQuick.Controls as Controls
Controls.CheckBox {
 id:control
 spacing:Theme.spacing.sm
 indicator:Rectangle {
  width:22;height:22;y:(control.height-height)/2;radius:6
  color:control.checked?Theme.brand.violet:Theme.colors.panel
  border.width:control.activeFocus?2:1;border.color:control.activeFocus?Theme.colors.focus:Theme.outline
  Icon {name:"check";anchors.fill:parent;anchors.margins:4;visible:control.checked;Accessible.ignored:true}
 }
 contentItem:Text {text:control.text;textFormat:Text.PlainText;font:control.font;color:Theme.colors.text;verticalAlignment:Text.AlignVCenter;leftPadding:control.indicator.width+control.spacing}
}
