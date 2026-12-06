import QtQuick
import QtQuick.Controls as Controls
Controls.Dialog {
 id:control
 padding:Theme.spacing.xl
 font.pixelSize:Theme.typography.body*Theme.textScale
 background:Surface {elevation:2;radius:Theme.radius.large}
 footer:Controls.DialogButtonBox {
  visible:count>0
  standardButtons:control.standardButtons
  delegate:Button {}
  background:Rectangle {color:"transparent"}
 }
}
