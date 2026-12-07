// SPDX-License-Identifier: GPL-3.0-or-later
// Jetons Liquid Glass. Valeurs identiques à design-system/liquid-glass.json
// (vérifiées par tests/integration/test_plain_shell.py).
pragma Singleton
import QtQuick

QtObject {
    property bool dark: true

    readonly property color glassTint: dark ? "#1B2039" : "#FFFFFF"
    readonly property real glassTintOpacity: dark ? 0.58 : 0.62
    readonly property color highlight: dark ? Qt.rgba(1, 1, 1, 0.20) : Qt.rgba(1, 1, 1, 0.70)
    readonly property color border: dark ? Qt.rgba(1, 1, 1, 0.18) : Qt.rgba(1, 1, 1, 0.65)
    readonly property color shadow: dark ? Qt.rgba(0, 0, 0, 0.35) : Qt.rgba(0.106, 0.141, 0.314, 0.18)

    readonly property color text: dark ? "#F5F6FF" : "#151C35"
    readonly property color muted: dark ? "#A7ADC5" : "#58627C"
    readonly property color background: dark ? "#090B18" : "#F1F3FA"
    readonly property color primaryStart: "#7547FF"
    readonly property color primaryEnd: "#3D43C9"
    readonly property color cyan: "#39C9FF"
    readonly property color warning: dark ? "#FFBE83" : "#884600"

    readonly property int radiusSmall: 12
    readonly property int radiusMedium: 18
    readonly property int radiusLarge: 28
    readonly property int motionFastMs: 180
    readonly property int motionBaseMs: 260
    readonly property int motionSlowMs: 420
    readonly property int dockHeight: 76
    readonly property int dockIconSize: 52
    readonly property real dockMaxScale: 1.45
    readonly property real blurStrength: 0.8
}
