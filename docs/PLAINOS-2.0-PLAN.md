# PlainOS 2.0 — intégration et validation

Cette branche prépare l'évolution de PlainOS vers le bureau de référence fourni par le projet. Elle conserve Debian 13 Trixie et KDE Plasma comme base. Les éléments ci-dessous sont des objectifs de développement, pas une déclaration que toutes les fonctions sont déjà opérationnelles.

## État de départ vérifié

- La construction ISO est pilotée par `scripts/build-iso.sh` et la configuration live-build se trouve dans `debian-live/auto/config`.
- Le profil desktop installe Plasma, SDDM, Plasma NetworkManager, Firefox ESR et Flatpak.
- Les ressources graphiques sont copiées par `scripts/stage-desktop.sh`.
- Plain Shell possède un projet CMake/Qt 6 et des composants QML (dock, lanceur, écran de verrouillage et assistant), mais le script de construction ISO actuel ne compile pas explicitement cet exécutable ni ne le met dans l'image.
- Plain Store possède son propre flux de compilation et d'intégration.

## Priorités 2.0

### P0 — ISO de bureau fiable
- Construire depuis Debian 13 Trixie en amd64.
- Conserver une variante desktop avec Plasma et SDDM fonctionnels comme session de secours.
- Compiler Plain Shell dans un environnement Debian 13 avec les dépendances Qt compatibles.
- Installer Plain Shell et son fichier de session/autostart uniquement après validation de son lancement.
- Ne pas remplacer la session Plasma par défaut avant un test de démarrage et de retour arrière.

### P1 — expérience visuelle
- Appliquer le thème, les couleurs, les icônes et le fond PlainOS au premier démarrage.
- Configurer un panneau/dock, un lanceur d'applications, les raccourcis du bureau et les widgets.
- Créer un thème SDDM cohérent avec le bureau, en conservant une session Plasma standard sélectionnable.
- Lancer l'assistant de bienvenue une seule fois par compte utilisateur, avec une option pour le relancer depuis les paramètres.

### P1 — connectivité matérielle
- Garder NetworkManager et Plasma NetworkManager.
- Ajouter BlueZ et l'applet/les outils KDE Bluetooth nécessaires.
- Inclure les firmwares Debian non libres pertinents et vérifier les pilotes réellement disponibles pour chaque machine.
- Détecter le matériel et afficher un état clair ; ne pas promettre que chaque adaptateur Wi-Fi/Bluetooth est pris en charge sans pilote adapté.

### P1 — boutique et logiciels
- Garder APT/dpkg pour les paquets Debian `.deb`.
- Utiliser Flatpak/Flathub comme source supplémentaire dans Plain Store, avec confirmation explicite avant installation.
- Ne jamais installer automatiquement un paquet téléchargé sans validation de sa provenance et de ses permissions.

### P2 — compatibilité Windows et jeux
- Proposer Wine/Bottles comme couche de compatibilité facultative pour certains logiciels `.exe`; ce n'est pas une compatibilité universelle.
- Détecter les jeux et afficher les informations de compatibilité connues.
- Les anti-cheats ne peuvent être activés que si l'éditeur du jeu prend officiellement en charge Linux/Proton. PlainOS ne doit pas tenter de contourner un anti-cheat ni installer de pilote Windows sur Linux.

## Critères de validation avant publication

1. L'ISO démarre en UEFI dans VirtualBox sans clé USB.
2. SDDM affiche l'écran PlainOS et permet de choisir une session de secours.
3. Le bureau s'ouvre sans boucle de connexion ni écran noir.
4. Le réseau filaire et le Wi-Fi sont visibles quand le matériel virtuel/physique correspondant est disponible.
5. Bluetooth apparaît lorsqu'un contrôleur Bluetooth est présent.
6. Plain Store démarre et distingue APT de Flatpak.
7. Les raccourcis du bureau ne sont pas dupliqués à chaque connexion.
8. L'assistant de bienvenue ne se relance pas à chaque ouverture de session.
9. Les journaux de compilation, les tests et la somme SHA-256 de l'ISO sont publiés avec l'image.

## Construire et tester

Depuis Debian 13 Trixie, consulter d'abord `docs/live/README.md`, puis utiliser le script documenté :

```bash
sudo scripts/build-iso.sh --confirm-build desktop amd64
```

L'ISO n'est considérée comme prête qu'après vérification de `SHA256SUMS` et test de démarrage dans VirtualBox. Cette branche ne prétend pas avoir exécuté ces tests depuis GitHub.
