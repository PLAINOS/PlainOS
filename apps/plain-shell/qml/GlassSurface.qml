// SPDX-License-Identifier: GPL-3.0-or-later
// Surface Liquid Glass : flou du fond d'écran, teinte, reflet supérieur et bordure lumineuse.
// Sans « backdrop » (tests, aperçus), la surface reste une teinte translucide.
import QtQuick
import QtQuick.Effects

Item {
    id: root

    // Élément situé sous la surface (le fond d'écran), dans le même repère de fenêtre.
    property Item backdrop: null
    property real radius: Tokens.radiusMedium
    property real blurAmount: Tokens.blurStrength
    property bool elevated: true

    // Position de la surface dans le fond ; recalculée quand la géométrie change.
    readonly property point originInBackdrop: {
        x; y; width; height;
        return backdrop ? mapToItem(backdrop, 0, 0) : Qt.point(0, 0);
    }

    default property alias content: contentLayer.data

    implicitWidth: 200
    implicitHeight: 120

    // Ombre portée douce, sous la surface.
    Rectangle {
        visible: root.elevated
        anchors.fill: parent
        anchors.topMargin: 6
        radius: root.radius
        color: Tokens.shadow
        opacity: 0.6
        layer.enabled: true
        layer.effect: MultiEffect {
            blurEnabled: true
            blur: 0.5
            blurMax: 24
        }
    }

    // Verre dépoli : le fond d'écran, recadré sur la surface et flouté.
    ShaderEffectSource {
        id: frost
        anchors.fill: parent
        visible: root.backdrop !== null
        live: true
        hideSource: false
        sourceItem: root.backdrop
        sourceRect: Qt.rect(root.originInBackdrop.x, root.originInBackdrop.y, root.width, root.height)
        layer.enabled: true
        layer.effect: MultiEffect {
            blurEnabled: true
            blur: root.blurAmount
            blurMax: 48
            maskEnabled: true
            maskSource: maskItem
            maskThresholdMin: 0.5
            maskSpreadAtMin: 1.0
        }
    }

    // Masque arrondi pour le flou.
    Item {
        id: maskItem
        anchors.fill: parent
        visible: false
        layer.enabled: true
        Rectangle {
            anchors.fill: parent
            radius: root.radius
            color: "white"
        }
    }

    // Teinte translucide.
    Rectangle {
        anchors.fill: parent
        radius: root.radius
        color: Qt.rgba(Tokens.glassTint.r, Tokens.glassTint.g, Tokens.glassTint.b,
                       Tokens.glassTintOpacity)
    }

    // Reflet spéculaire : lumière venant du haut.
    Rectangle {
        anchors.fill: parent
        radius: root.radius
        gradient: Gradient {
            GradientStop { position: 0.0; color: Tokens.highlight }
            GradientStop { position: 0.42; color: Qt.rgba(1, 1, 1, 0) }
        }
    }

    // Bordure lumineuse fine.
    Rectangle {
        anchors.fill: parent
        radius: root.radius
        color: "transparent"
        border.width: 1
        border.color: Tokens.border
    }

    Item {
        id: contentLayer
        anchors.fill: parent
    }
}
