import QtQuick
Rectangle {
 id: surface
 property string tone: "panel"
 property int elevation: 0
 color: tone==="raised"?Theme.colors.raised:tone==="background"?Theme.colors.background:Theme.colors.panel
 radius: Theme.radius.card
 border.width: 1
 border.color: Theme.outline
 Rectangle { z:-2;visible:surface.elevation>0&&!Theme.highContrast;anchors.fill:parent;anchors.margins:-5;y:4;radius:surface.radius+5;color:"#08000000" }
 Rectangle { z:-1;visible:surface.elevation>0&&!Theme.highContrast;anchors.fill:parent;anchors.margins:-2;y:2;radius:surface.radius+2;color:"#14000000" }
 Behavior on color {ColorAnimation {duration:Theme.motion.fast}}
}
