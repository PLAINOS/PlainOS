# PlainOS desktop assets — Plasma 6

Assets are staged, not activated. Debian 13 amd64 only.

- Color schemes: PlainOSDark / PlainOSLight, generated from `design-system/tokens.json`.
- Plasma styles: `org.plainos.midnight` / `org.plainos.daylight`, original rounded panel/dialog SVGs, opaque fallback. Unspecified elements use Breeze.
- Global theme: `org.plainos.desktop`. Layout is opt-in: dark top bar + real floating icon-only task manager. No global fake application menus, no dummy status indicators.
- Original vector wallpaper and geometric icon family. Breeze supplies missing icons and native window decorations.

## Safe staging

```sh
./scripts/stage-desktop.sh --target ./artifacts/desktop-root
```

This produces a `/usr/share` tree only. It changes no settings, installs no packages and does not restart Plasma. To copy the assets to your *own* user account on a Debian 13 Plasma 6 machine, run `./scripts/stage-desktop.sh --user --confirm` after reading the script. Existing unequal files cause a refusal; back up or remove the old asset version yourself first.

Then, in Plasma System Settings, choose **PlainOS** under Global Theme. Keep the layout checkbox OFF to preserve existing panels. Applying the layout is a separate, explicit choice and Plasma's theme installer may replace your layout when that box is checked: first back up `~/.config/plasma-org.kde.plasma.desktop-appletsrc`. The shipped JS never removes panels itself. Launchers are only Dolphin, Konsole and System Settings; Plain Store is pinned only on demand from its Settings page. Nonexistent future native apps are not launchers.

Select PlainOS Daylight and PlainOSLight for a light desktop. The QML appearance preference is shared between PlainOS apps, not silently written to `kdeglobals`; choose desktop mode separately for now.

## Limits

No Plasma/KWin session is installed in the development sandbox. Metadata, XML, safe staging and script syntax can be tested here; appearance, nine-slice rendering, floating panels, multi-monitor, input, actual blur and KWin decorations require a Debian 13 Plasma 6 session. Blur is requested only through Plasma's compositor API with an opaque fallback. Native Breeze decorations, resize handles and system title-bar actions are retained: the QML window radius token is not a promise that KWin rounds every third-party window. No proprietary graphics, extensions, patched compositor or GTK overrides.
