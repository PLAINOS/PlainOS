# Composants système de PlainOS et leurs permissions

Inventaire des outils fournis par PlainOS (`scripts/system/`, installés dans `/usr/local/bin` ou
`/usr/local/sbin` par `scripts/stage-extras.sh`). Il décrit ce que **le code déclare**, d'après une lecture
des sources ; il ne remplace pas un audit de sécurité (voir [SECURITY.md](../SECURITY.md)).

| Outil | Rôle | Droits | Réseau |
|---|---|---|---|
| `plain-system` | Diagnostic en lecture seule (`status`, `hardware`, `usb`, `services`, `updates`, `firewall`) | Utilisateur ; aucune élévation | Non |
| `plain-pkg` | Informations APT en lecture seule (recherche, dépendances, simulation, mises à jour) | Utilisateur ; aucune modification | Non (listes locales) |
| `plain-apps` | Installation d'applications choisies une à une, avec simulation | Utilisateur ; `sudo apt-get` au moment d'installer | Via APT |
| `plain-backup` | Sauvegarde explicite, vérification d'empreintes, restauration non destructive | Utilisateur ; écrit seulement dans le dossier choisi | Non |
| `plain-appimage` | Gestion d'AppImage par utilisateur | Utilisateur ; sans root, rien n'est exécuté à l'installation | Non |
| `plain-performance` | Profils d'énergie et indicateurs | Utilisateur ; Polkit/D-Bus décide pour `power-profiles-daemon` | Non |
| `plain-update-check` | Consulte la dernière Release GitHub officielle | Utilisateur | Oui, GitHub (lecture) |
| `plain-update-ui` | Fenêtre KDE pour `plain-update-check` | Utilisateur | Via l'outil ci-dessus |
| `plain-open-deb` | Installe un `.deb` local après confirmation | `pkexec apt-get install` (administrateur) | Via APT pour les dépendances |
| `plain-open-exe` | Lance un `.exe`/`.msi` avec Wine après confirmation ; peut créer un raccourci Bureau | Utilisateur | Selon le programme lancé |
| `plain-setup-gaming` | Active Steam et Wine 32 bits (APT, architecture i386) | Administrateur obligatoire ; lancé via `pkexec` depuis l'assistant | Via APT |
| `plain-welcome` | Assistant de bienvenue (Qt) | Utilisateur ; `pkexec` seulement pour le bouton gaming | Non |
| Plain Store | Boutique d'applications APT/Flatpak (voir [apps/plain-store/README.md](../apps/plain-store/README.md)) | Utilisateur ; confirmation et Polkit pour les transactions | Oui |

## Points d'attention

- **Un `.exe` lancé avec Wine a les droits de l'utilisateur** et peut lire et modifier ses fichiers. Wine n'est pas un
  bac à sable. N'ouvre que des programmes de confiance.
- **Un `.deb` s'installe avec tous les droits** (scripts du mainteneur exécutés en root). La confirmation est un
  avertissement, pas une vérification : le paquet local n'est pas signé.
- Le service `plain-update-check` ne télécharge ni n'installe rien (voir [SECURITY.md](../SECURITY.md)).
- Aucune règle Polkit propre à PlainOS n'est installée : les actions privilégiées passent par les règles par défaut
  de Debian et de KDE.
- Les fichiers d'un `.deb` ou d'un AppImage ne sont pas analysés contre les logiciels malveillants.
