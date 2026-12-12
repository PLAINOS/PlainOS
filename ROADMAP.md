# Feuille de route — vers PlainOS 1.0

**Priorité absolue : stabilité, sécurité, installateur, mises à jour et récupération du système.**
La qualité et la fiabilité passent avant le nombre de fonctionnalités.

Légende : `[x]` fait et vérifiable dans le dépôt · `[~]` partiel (la note dit ce qui manque) · `[ ]` à faire.
Cet état décrit les **sources**, pas une ISO installée : une case cochée ne dit pas que la fonction a été
testée sur du matériel réel. La version courante est dans [`VERSION`](VERSION).

## 1. Stabilité et fiabilité

- [~] Corriger les erreurs détectées pendant la compilation des ISO. *L'ISO se construit ; le test de démarrage QEMU échoue encore sur les dernières constructions (`FAIL: no boot marker`).*
- [x] Empêcher la publication d'une ISO si les tests de démarrage échouent. *`build-iso.yml` : sans démarrage vérifié, aucune Release n'est créée ; l'ISO reste un artefact de test de 5 jours.*
- [~] Ajouter des tests automatiques pour les applications système. *Tests pour `plain-performance`, `plain-backup`, `plain-appimage`, `plain-apps`, `plain-pkg`, `plain-system`, `plain-update-check`, la boutique et la configuration live. Couverture partielle ou absente pour `plain-welcome`, `plain-open-exe`, `plain-open-deb`.*
- [ ] Tester l'installation sur une machine virtuelle et sur du matériel réel.
- [ ] Tester les mises à jour interrompues et prévoir une récupération.
- [ ] Améliorer la gestion des erreurs système.
- [ ] Éviter les blocages pendant les installations et les mises à jour.

## 2. Installateur et récupération

- [ ] Créer un installateur graphique simple et moderne. *Aujourd'hui : l'installateur Debian, en mode texte (l'écran graphique restait blanc dans VirtualBox).*
- [ ] Permettre de choisir le disque d'installation. *L'installateur Debian le permet ; aucune interface PlainOS.*
- [ ] Ajouter un avertissement avant l'effacement d'un disque. *Celui de l'installateur Debian uniquement.*
- [ ] Ajouter un mode de réparation du système. *Procédure manuelle : [docs/RECOVERY.md](docs/RECOVERY.md).*
- [ ] Ajouter une option de réinstallation sans perte des fichiers personnels, lorsque c'est possible.
- [~] Proposer une sauvegarde avant les opérations importantes. *`plain-backup` (ligne de commande) existe, sans intégration aux opérations.*
- [x] Ajouter une documentation de récupération après une panne. *[docs/RECOVERY.md](docs/RECOVERY.md), à valider sur un système réellement installé.*

## 3. Gestion des mises à jour

- [~] Créer une application Plain Update. *`plain-update-check` et `plain-update-ui` consultent la dernière Release officielle, en lecture seule. Aucun téléchargement ni installation.*
- [~] Afficher les mises à jour disponibles. *Mises à jour de PlainOS (Release) et liste APT locale via `plain-pkg updates`.*
- [ ] Afficher les changements avant installation.
- [ ] Permettre de reporter une mise à jour.
- [ ] Afficher la progression des téléchargements.
- [ ] Gérer les erreurs de téléchargement et les coupures réseau.
- [ ] Vérifier l'intégrité des paquets téléchargés. *APT vérifie les signatures ; rien de plus pour les Releases PlainOS (voir [SECURITY.md](SECURITY.md)).*
- [ ] Prévoir une méthode de récupération après une mise à jour échouée. *Snapshots système non implémentés.*

## 4. Sécurité

- [ ] Vérifier les permissions des applications.
- [~] Améliorer la gestion des droits administrateur avec Polkit. *`pkexec` pour `plain-open-deb` et le gaming ; `plain-performance` s'appuie sur Polkit/D-Bus. Aucune règle Polkit PlainOS ni audit.*
- [~] Vérifier les paquets avant leur installation. *APT authentifié ; la boutique impose `ONLY_TRUSTED`. Un `.deb` local ouvert par double-clic n'est pas signé : la confirmation avertit l'utilisateur.*
- [ ] Ajouter une politique de mises à jour de sécurité.
- [~] Mettre en place une procédure de signalement des failles de sécurité. *Procédure écrite dans [SECURITY.md](SECURITY.md) ; le signalement privé GitHub doit être activé par le propriétaire du dépôt.*
- [ ] Effectuer un audit de sécurité indépendant avant la version 1.0.
- [x] Documenter les composants système et leurs permissions. *[docs/SYSTEM-COMPONENTS.md](docs/SYSTEM-COMPONENTS.md).*

## 5. Applications PlainOS

| Application | État |
|---|---|
| **Plain Update** — mises à jour du système | Partiel : vérification de Release en lecture seule (`plain-update-check`) |
| **Plain Recovery** — réparation et récupération | À créer : procédure manuelle dans [docs/RECOVERY.md](docs/RECOVERY.md) |
| **Plain Hardware** — composants et pilotes | Partiel : `plain-system hardware`, `plain-system usb`, `scripts/plain-driver-update` (ligne de commande) |
| **Plain Security** — sécurité et permissions | À créer |
| **Plain Monitor** — processeur, mémoire, stockage, réseau | Partiel : `plain-performance` (indicateurs en lecture seule) ; Plasma fournit un moniteur système |
| **Plain Gaming** — jeux et compatibilités | Partiel : `plain-setup-gaming`, `scripts/plain-game`, `plain-apps` (Lutris, MangoHud, GameMode) |
| **Plain Accessibility** — lecteur d'écran, contraste, taille du texte | À créer : KDE fournit déjà des réglages d'accessibilité |

## 6. Plain Store

- [ ] Tester réellement les installations Flatpak.
- [ ] Améliorer la gestion des erreurs APT.
- [ ] Gérer les téléchargements interrompus.
- [ ] Ajouter une meilleure gestion des dépôts.
- [ ] Tester les installations simultanées.
- [ ] Améliorer la gestion des applications supprimées ou obsolètes.
- [ ] Tester les permissions avec une vraie session KDE Plasma.
- [ ] Ajouter une page de détails pour chaque application.
- [ ] Afficher clairement les sources des applications.

Détails et limites : [apps/plain-store/README.md](apps/plain-store/README.md).

## 7. Compatibilité matérielle

- [ ] Tester les cartes graphiques Intel, AMD et NVIDIA.
- [ ] Améliorer la détection automatique du matériel.
- [ ] Vérifier le fonctionnement du Wi-Fi et du Bluetooth.
- [ ] Tester les ordinateurs portables.
- [ ] Améliorer la gestion de l'énergie et de la batterie.
- [~] Documenter les configurations matérielles compatibles. *[docs/HARDWARE.md](docs/HARDWARE.md) : méthode de test et modèle de rapport ; aucune configuration validée à ce jour.*

## 8. Interface et expérience utilisateur

- [ ] Uniformiser le design de toutes les applications. *Un système de design commun existe (`design-system/`) ; les outils Python (assistant de bienvenue) ne l'utilisent pas encore.*
- [~] Créer une identité visuelle propre à PlainOS. *Logo, thème, fond, écran de connexion.*
- [ ] Améliorer les animations et les transitions.
- [ ] Ajouter des notifications système cohérentes.
- [ ] Améliorer l'écran de bienvenue.
- [ ] Simplifier les paramètres système.
- [ ] Vérifier l'accessibilité de l'interface.

## 9. Documentation et développement

- [~] Corriger les différences entre les documentations. *Les références de version sont contrôlées par `tests/integration/test_version_consistency.py` ; le reste est à relire.*
- [~] Utiliser les mêmes informations de version partout. *Système : [`VERSION`](VERSION). Composants : Plain Store 0.3.0, Plain Shell 0.1.0. **Reste à arbitrer :** le `CMakeLists.txt` racine déclare 0.3.0.*
- [x] Documenter les architectures réellement prises en charge. *amd64 construit et testé ; arm64 non validé (voir [docs/live/README.md](docs/live/README.md)).*
- [x] Ajouter des instructions de compilation. *[README.md](README.md) et [docs/live/README.md](docs/live/README.md).*
- [x] Ajouter des instructions pour contribuer au projet. *[CONTRIBUTING.md](CONTRIBUTING.md).*
- [~] Documenter les applications et les composants internes. *[docs/SYSTEM-COMPONENTS.md](docs/SYSTEM-COMPONENTS.md) pour les outils système.*
- [x] Ajouter des rapports de tests avant chaque publication. *Un `TEST-REPORT.md` est joint à chaque Release.*

## 10. Publication officielle

Avant de publier PlainOS 1.0 :

- [ ] Vérifier que l'installation fonctionne.
- [ ] Vérifier que le système démarre correctement.
- [ ] Vérifier les mises à jour.
- [ ] Vérifier Plain Store.
- [ ] Vérifier les pilotes.
- [ ] Vérifier la sécurité.
- [ ] Vérifier la documentation.
- [x] Publier uniquement des ISO ayant passé les tests de démarrage. *Voir la section 1.*
- [x] Fournir les sommes de contrôle des ISO. *`SHA256SUMS` dans chaque Release.*
- [ ] Signer les publications officielles.

## Objectif final

Faire de PlainOS une distribution Linux stable, sécurisée, moderne et facile à utiliser, avec une identité propre,
des applications natives utiles et une expérience cohérente.
