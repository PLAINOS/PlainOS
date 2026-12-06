import QtQuick
import QtQuick.Window
Image {
 property string name: "generic-app"
 readonly property var knownNames: ["plainos","files","store","terminal","ai","config","gaming","settings","help","monitor","security","browser","generic-app","home","categories","recent","installed","updates","download","history","search","chevron-down","check"]
 source:Qt.resolvedUrl("icons/"+(knownNames.indexOf(name)>=0?name:"generic-app")+".svg")
 width:24;height:24
 sourceSize.width:Math.min(512,Math.max(24,Math.ceil(width*Screen.devicePixelRatio)))
 sourceSize.height:Math.min(512,Math.max(24,Math.ceil(height*Screen.devicePixelRatio)))
 fillMode:Image.PreserveAspectFit
 asynchronous:false
}
