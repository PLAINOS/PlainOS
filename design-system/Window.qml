import QtQuick
import QtQuick.Controls as Controls
Controls.ApplicationWindow {
 color: Theme.colors.background
 font.family: Theme.typography.family
 font.pixelSize: Theme.typography.body * Theme.textScale
 palette.window: Theme.colors.background
 palette.base: Theme.colors.panel
 palette.button: Theme.colors.tag
 palette.buttonText: Theme.colors.text
 palette.text: Theme.colors.text
 palette.placeholderText: Theme.colors.muted
 palette.windowText: Theme.colors.text
 palette.highlight: Theme.brand.violet
 palette.highlightedText: Theme.colors.onPrimary
 palette.mid: Theme.colors.border
 // Real platform decorations and window management are deliberately preserved.
}
