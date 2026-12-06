import QtQuick
import QtQuick.Controls as Controls
Controls.TextArea {
 id:control
 color:Theme.colors.text
 placeholderTextColor:Theme.colors.muted
 selectionColor:Theme.brand.violet
 selectedTextColor:Theme.colors.onPrimary
 padding:Theme.spacing.md
 selectByMouse:true
 textFormat:TextEdit.PlainText
 background:Rectangle {radius:Theme.radius.control;color:Theme.colors.raised;border.width:control.activeFocus?2:1;border.color:control.activeFocus?Theme.colors.focus:Theme.outline}
}
