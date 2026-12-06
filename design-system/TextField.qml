import QtQuick
import QtQuick.Controls as Controls
Controls.TextField {
 id:control
 implicitHeight:Theme.metrics.controlHeight+4
 color:Theme.colors.text
 placeholderTextColor:Theme.colors.muted
 selectionColor:Theme.brand.violet
 selectedTextColor:Theme.colors.onPrimary
 padding:Theme.spacing.md
 selectByMouse:true
 background:Rectangle {radius:Theme.radius.control;color:Theme.colors.panel;border.width:control.activeFocus?2:1;border.color:control.activeFocus?Theme.colors.focus:Theme.outline}
}
