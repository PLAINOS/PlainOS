# Raccourcis automatiques du Bureau

Variante **desktop** uniquement (KDE Plasma). Fichiers :

- `scripts/plain-desktop-shortcuts` — script Python 3 sans dépendance externe.
- `debian-live/config/includes.chroot/etc/xdg/autostart/plain-desktop-shortcuts.desktop` — lancement à l'ouverture de session (`--watch`).
- `scripts/build-iso.sh` — installe le script et l'autostart dans l'image.
- `tests/integration/test_desktop_shortcuts.py` — 7 tests de comportement.

## Règles

1. Copie uniquement les `.desktop` de `/usr/share/applications`, `/usr/local/share/applications`,
   `~/.local/share/applications` et des exports Flatpak système et utilisateur.
2. Ignore : `Hidden=true`, `NoDisplay=true`, `Type` autre que `Application`, `Exec` vide,
   liens symboliques, fichiers non UTF-8 et les lanceurs internes PlainOS.
3. N'écrase jamais un fichier déjà présent sur le Bureau : si l'utilisateur a supprimé ou modifié
   un raccourci, il ne revient pas.
4. Ne lit que du texte : le contenu de `Exec=` n'est jamais exécuté par le script.
5. Marque le raccourci comme « de confiance » via `gio` (best-effort), sans shell.
6. En session, scrute les répertoires toutes les 20 secondes : pas de démon, pas de privilège.

## Utilisation

```sh
plain-desktop-shortcuts              # une synchronisation
plain-desktop-shortcuts --watch      # session (lancé par l'autostart)
```

Variables de test : `PLAIN_SHORTCUTS_SOURCES` (répertoires séparés par `:`) et
`PLAIN_SHORTCUTS_DESKTOP` (destination).

## Limites

- Le marquage « de confiance » dépend de GIO et de Plasma ; à valider sur une session réelle.
- Un raccourci supprimé par l'utilisateur est recréé si l'application est réinstallée
  (comportement volontaire : le script ne garde pas d'historique).
- Non validé sur ISO fraîche dans cette session.
