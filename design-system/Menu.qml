import QtQuick
import QtQuick.Controls as Controls
Controls.Menu {
 padding:6
 delegate:MenuItem {}
 background:Surface {radius:Theme.radius.control;elevation:2}
}
