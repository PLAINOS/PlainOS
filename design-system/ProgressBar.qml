import QtQuick
import QtQuick.Controls as Controls
Controls.ProgressBar {
 id:control
 implicitHeight:7
 background:Rectangle {radius:4;color:Theme.colors.tag;implicitHeight:7}
 contentItem:Item {
  clip:true
  Rectangle {
   id:fill
   width:control.indeterminate?parent.width*.28:parent.width*control.visualPosition
   height:parent.height;radius:4
   color:Theme.brand.violet
   SequentialAnimation on x {
    running:control.indeterminate&&control.visible&&!Theme.reducedMotion
    loops:Animation.Infinite
    NumberAnimation {from:-fill.width;to:control.width;duration:1100}
   }
   x:control.indeterminate?0:0
  }
 }
}
