import QtQuick
import QtQuick.Controls as Controls
Controls.Switch {
 id:control
 implicitHeight:Theme.metrics.controlHeight
 spacing:Theme.spacing.md
 indicator:Rectangle {
  width:42;height:24;x:control.leftPadding;y:(control.height-height)/2;radius:12
  color:control.checked?Theme.brand.violet:Theme.colors.border
  border.width:control.activeFocus?2:1;border.color:control.activeFocus?Theme.colors.focus:Theme.outline
  Rectangle {width:18;height:18;radius:9;x:3+18*control.visualPosition;y:3;color:Theme.colors.onPrimary
   Behavior on x {NumberAnimation {duration:Theme.motion.fast}}
  }
 }
 contentItem:Text {text:control.text;textFormat:Text.PlainText;font:control.font;color:Theme.colors.text;verticalAlignment:Text.AlignVCenter;leftPadding:control.indicator.width+control.spacing;opacity:control.enabled?1:.5}
}
