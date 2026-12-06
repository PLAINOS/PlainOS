import QtQuick
import QtQuick.Controls
import QtTest
import PlainOS.Design as Design
TestCase {
 name:"PlainOSControls";visible:true;when:windowShown;width:700;height:600
 Design.Button {id:button;x:20;y:20;text:"Action";highlighted:true;onClicked:counter++}
 property int counter:0
 Design.Switch {id:toggle;x:20;y:100;text:"Switch"}
 Design.TextField {id:field;x:20;y:160;width:250}
 Design.ComboBox {id:combo;x:20;y:230;model:["APT","Flatpak"]}
 Design.CheckBox {id:check;x:20;y:300;text:"Check"}
 Design.Dialog {id:dialog;width:300;height:180;standardButtons:Dialog.Ok|Dialog.Cancel}
 SignalSpy {id:acceptedSpy;target:dialog;signalName:"accepted"}
 SignalSpy {id:rejectedSpy;target:dialog;signalName:"rejected"}
 Design.Menu {id:menu;Design.MenuItem {text:"Entry"} Design.MenuSeparator {} Design.MenuItem {text:"Disabled";enabled:false}}
 Design.TextArea {id:area;x:320;y:20;width:200;height:100;text:"Selectable text";readOnly:true}
 Design.ProgressBar {x:320;y:150;width:200;value:.5}
 function test_buttonKeyboard(){button.forceActiveFocus();keyClick(Qt.Key_Space);compare(counter,1);button.enabled=false;keyClick(Qt.Key_Space);compare(counter,1);button.enabled=true}
 function test_switchMouse(){var old=toggle.checked;mouseClick(toggle,15,toggle.height/2);compare(toggle.checked,!old)}
 function test_textInput(){field.forceActiveFocus();keyClick(Qt.Key_A);compare(field.text,"a");field.clear()}
 function test_comboboxKeyboard(){combo.forceActiveFocus();keyClick(Qt.Key_Down);keyClick(Qt.Key_Return);compare(combo.currentIndex,1)}
 function test_checkbox(){check.forceActiveFocus();keyClick(Qt.Key_Space);verify(check.checked)}
 function test_dialog(){dialog.open();tryCompare(dialog,"visible",true);dialog.reject();tryCompare(dialog,"visible",false)}
 function test_dialogButtons(){acceptedSpy.clear();dialog.open();mouseClick(dialog.standardButton(Dialog.Ok));compare(acceptedSpy.count,1);tryCompare(dialog,"visible",false);rejectedSpy.clear();dialog.open();mouseClick(dialog.standardButton(Dialog.Cancel));compare(rejectedSpy.count,1);tryCompare(dialog,"visible",false)}
 function test_menu(){menu.popup();tryCompare(menu,"visible",true);menu.close();tryCompare(menu,"visible",false)}
 function test_theme(){Design.Appearance.darkMode=false;compare(Design.Theme.colors.background,"#F1F3FA");Design.Appearance.darkMode=true;compare(Design.Theme.colors.background,"#090B18");Design.Appearance.reducedMotion=true;compare(Design.Theme.motion.normal,0);Design.Appearance.resetAppearance()}
}
