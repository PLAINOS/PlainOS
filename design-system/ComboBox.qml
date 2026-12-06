import QtQuick
import QtQuick.Controls as Controls
Controls.ComboBox {
 id:control
 implicitHeight:Theme.metrics.controlHeight
 leftPadding:Theme.spacing.md;rightPadding:36
 contentItem:Text {text:control.displayText;font:control.font;color:Theme.colors.text;verticalAlignment:Text.AlignVCenter;elide:Text.ElideRight;textFormat:Text.PlainText}
 background:Rectangle {radius:Theme.radius.control;color:Theme.colors.tag;border.width:control.activeFocus?2:1;border.color:control.activeFocus?Theme.colors.focus:Theme.outline}
 indicator:Icon {name:"chevron-down";width:16;height:16;x:control.width-width-12;y:(control.height-height)/2;Accessible.ignored:true}
 delegate:Controls.ItemDelegate {
  required property int index
  required property var modelData
  width:control.width
  text:control.textRole?(modelData[control.textRole]||""):String(modelData)
  highlighted:control.highlightedIndex===index
  contentItem:Text {text:parent.text;font:control.font;color:Theme.colors.text;elide:Text.ElideRight;verticalAlignment:Text.AlignVCenter;textFormat:Text.PlainText}
  background:Rectangle {radius:Theme.radius.small;color:parent.highlighted?Theme.colors.hover:Theme.colors.panel}
 }
 popup:Controls.Popup {
  y:control.height+5;width:control.width;padding:5
  implicitHeight:Math.min(contentItem.implicitHeight+10,300)
  contentItem:ListView {clip:true;implicitHeight:contentHeight;model:control.popup.visible?control.delegateModel:null;currentIndex:control.highlightedIndex;Controls.ScrollBar.vertical:Controls.ScrollBar {}}
  background:Surface {elevation:2}
 }
}
