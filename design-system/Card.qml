import QtQuick
Surface {
 id: control
 property bool hoverable: false
 readonly property bool hovered: hover.hovered
 color: hovered&&hoverable?Theme.colors.hover:Theme.colors.panel
 border.color: hovered&&hoverable?Theme.brand.violet:Theme.outline
 HoverHandler {id:hover;enabled:control.hoverable}
}
