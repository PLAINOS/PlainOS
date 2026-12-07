# PlainOS Experience Suite

This change set improves the first-run desktop experience while keeping Debian,
KDE Plasma, APT and Flatpak as the supported system foundations.

## Included

- **First-run setup**: `plain-setup` offers appearance, user-management,
  Wi-Fi, Store and optional gaming entry points. Account creation is delegated
  to KDE System Settings; this helper never collects or stores passwords.
- **Desktop launchers**: `plain-desktop-shortcuts` copies application launchers
  exported by APT/DEB, Flatpak and local desktop-app installations to the user's
  Desktop. It skips hidden entries and never overwrites an existing user file.
  A lightweight per-session watcher catches applications installed after login.
- **Wi-Fi firmware**: the desktop image includes NetworkManager/Plasma NM,
  wpa_supplicant, rfkill and Debian's firmware packages for common Intel,
  Realtek, Atheros, Broadcom and MediaTek devices. Hardware-specific firmware
  may still be required and is not guaranteed for every adapter.
- **Optional Windows gaming stack**: `plain-gaming setup` asks before installing
  Wine, Winetricks, Lutris, GameMode, MangoHud and Vulkan diagnostics. Nothing
  gaming-related is installed automatically in the base ISO.
- **Rounded visual language**: the existing Plasma theme already uses rounded
  panel assets and the PlainOS design tokens. This suite preserves that system
  rather than replacing Plasma with a fragile custom shell.

## Usage

```sh
plain-setup --show
plain-desktop-shortcuts
plain-gaming status
plain-gaming setup
```

The optional gaming helper uses the official configured Debian repositories.
Steam and Proton remain user-selected (for example through an explicitly
enabled Flatpak source or a supported vendor package). Wine/Proton compatibility
is not universal. Some Windows applications require unsupported kernel drivers,
DRM, or anti-cheat components. PlainOS does not bypass, spoof, disable, or force
anti-cheat software; games whose publisher does not support Linux/Proton may
remain unavailable.

## Validation

These scripts are shell/Python utilities integrated into the Debian live image.
They still require validation in a freshly built ISO and on physical Wi-Fi
hardware. VirtualBox's virtual network adapter is Ethernet-emulated and cannot
prove that a laptop's physical Wi-Fi chipset and firmware work.
