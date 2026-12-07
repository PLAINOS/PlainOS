# Architecture PlainOS

## Base officielle

Debian GNU/Linux 13 (trixie), noyaux Debian ; images séparées amd64 (x86-64 / Intel 64) et arm64, systemd, APT, dpkg. La compilation des ISO est native par architecture.
Images préparées exclusivement avec Debian Live Build. Dépôts système officiels
Debian ; Flatpak facultatif, Flathub ajouté uniquement avec consentement.

## Bureau

KDE Plasma/KWin et Wayland lorsque le matériel le permet sont les composants
retenus. Leur personnalisation et leur validation dans une ISO Debian restent
une étape distincte. Aucun faux bureau web n'est utilisé.

Décision (2026-12-07) : le Plain Shell natif Qt 6 / QML (`apps/plain-shell/`)
s'exécute comme **composant de session à côté de Plasma**. Il ne remplace pas
KWin ni Plasma. Il fournit le dock, le lanceur, les notifications, l'assistant,
le verrou et le splash. Voir `docs/plain-shell/SECURITY.md`.

## Application native implémentée : Plain Store

- `apps/plain-store/` : module CMake autonome Qt 6.8, C++20, QML.
- AppStreamQt : descriptions, catégories, dates de versions et captures fournies.
- dpkg-query et apt-cache : lectures natives, sans shell intermédiaire.
- PackageKitQt6 → D-Bus système → PackageKit moteur APT → Polkit → APT/dpkg.
- libflatpak : résolution/déploiement via les installations utilisateur ou système.
- Le signal Flatpak `ready` produit le plan avant déploiement ; l'application ne
  délègue pas les opérations privilégiées à QML.
- Journal local atomique et privé ; aucune télémétrie ni notation inventée.

L'application graphique ne fonctionne pas en root. Elle demande une confirmation
avant une modification, puis laisse la politique Polkit décider des privilèges.

La bibliothèque Rust `system/plain-core/` conserve les seuls diagnostics Linux en
lecture seule. Elle n'exécute ni installation, ni commande IA.

Voir `apps/plain-store/README.md` pour le détail des fichiers, limites et garanties.

## Live et compatibilité matérielle

`debian-live/` prépare un environnement Live avec entrée d'installation Debian.
Profils : `minimal` (secours/console), `lite` (XFCE pour machines modestes) et
`desktop` (KDE Plasma). L'ISO amd64 est destinée aux PC Intel/AMD 64 bits et à
VirtualBox sur hôte x86-64. L'ISO arm64 vise les appareils ARM64 compatibles ;
elle n'est pas interchangeable avec l'ISO amd64.

## Pilotes et firmware

Priorité aux pilotes du noyau Debian, paquets de firmware Debian signés et fwupd/LVFS
pour les appareils compatibles. Les vérifications peuvent être proposées ;
l'installation automatique de firmware n'est activée qu'après opt-in explicite.
Aucun téléchargement de pilote arbitraire depuis le web.

## Plain Game

Le format `plain-game-v1` permet de créer un petit jeu HTML Canvas/JavaScript dans
un unique fichier `.pgame`, prévisualisé dans le navigateur ou exporté en HTML.
