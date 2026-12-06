import QtQuick
import QtQuick.Controls as Controls
Controls.MenuItem {
 id:control
 implicitHeight:38
 contentItem:Text {text:control.text;textFormat:Text.PlainText;font:control.font;color:Theme.colors.text;opacity:control.enabled?1:.4;verticalAlignment:Text.AlignVCenter}
 background:Rectangle {radius:Theme.radius.small;color:control.highlighted?Theme.colors.hover:"transparent";border.width:control.activeFocus?1:0;border.color:Theme.colors.focus}
}
