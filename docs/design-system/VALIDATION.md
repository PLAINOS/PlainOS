# Validation — PlainOS Design System 1.0 / Plain Store 0.3.0

Date : **3 décembre 2026**. Environnement : sandbox Debian 13 amd64, Qt 6.8.2, rendu QML offscreen logiciel, sans session Plasma/KWin installée.

## Portée exacte

Système de design centralisé dans les sources, appliqué à la seule application native actuellement fonctionnelle : Plain Store. Les autres répertoires d’applications sont encore des emplacements réservés, pas des applications livrées. Assets et valeurs par défaut Plasma préparés pour la future image ; aucune session utilisateur transformée.

## Fichiers / fonctions modifiés

| Zone | Modification |
|---|---|
| `design-system/` | nouveau module QML statique `PlainOS.Design`, tokens, préférences communes, 17 composants QML plus `Theme`, SVG, galerie, tests et traductions |
| `apps/plain-store/ui/` | usage réel des contrôles et tokens communs ; clair/sombre et préférences communes ; logique métier préservée |
| `apps/plain-store/src/main.cpp` | chargement des traductions du module, version 0.3.0 |
| `apps/plain-store/src/IconProvider.h` | symbole générique de repli provenant du module au lieu d’un dessin C++ à couleurs dupliquées |
| `apps/plain-store/assets/`, `branding/icons/` | nouvelle icône Store commune et huit exports PNG |
| `CMakeLists.txt`, CMake Store | compilation racine, sous-projet Store et galerie autonome ; liaison statique du module ; DEB 0.3.0 |
| `desktop/` | palettes KDE, styles Plasma sombre/clair, panneaux/dialogues SVG et versions opaques, thème global, disposition volontaire, icônes, fond vectoriel et valeurs XDG pour nouveaux comptes |
| `scripts/` | génération reproductible, staging sûr, dépendances de test ; appel de staging corrigé dans le chemin desktop de construction ISO |
| `debian-live/` | ajout QtCore QML à la liste desktop ; DEB 0.3.0 préparé comme entrée live-build, pas comme image construite |
| `tests/integration/` | huit contrats du design en plus des quatre tests Store existants |
| `.github/workflows/plain-store.yml` | dépendances QML QtCore/QtTest ajoutées ; workflow déclaré mais non exécuté à distance |

Les huit fichiers du moteur `Catalog`, `FlatpakService`, `Safety`, `StoreBackend` sont **strictement inchangés** : voir `engine-before.sha256` et `../validation/design-system/engine-after.log`.

## Résultats positifs

1. **Construction racine** : bibliothèque, galerie, Store, exécutables de tests compilés.
2. **CTest racine 6/6** : préférences natives, interactions QML, démarrage galerie, tests moteur Store, parcours de ses pages anglais/français. Les mêmes six suites passent dans la construction autonome du Store.
3. **Galerie/module construits seuls** : 3/3 suites ; aucune dépendance au moteur de paquets.
4. **Préférences** : défauts, persistance, invalidité de l’échelle, lecture de valeurs malformées, conservation des autres clés lors d’une réinitialisation, erreur d’écriture, synchronisation entre deux contrôleurs.
5. **Synchronisation depuis un autre processus** : une galerie ouverte en sombre a rechargé un remplacement atomique de `appearance.ini` écrit par un second processus. Le fond du rendu final est bien `#F1F3FA`. Preuve : `external-appearance-sync.log`.
6. **Contrôles natifs** : clavier et désactivation d’un bouton, saisie, choix ComboBox, interrupteur souris, case clavier, ouverture/fermeture menu, dialogue et acceptation/rejet uniques par ses boutons standards.
7. **Python 12/12** : génération reproductible, SVG et métadonnées, moteur intact, traductions, absence de palette hexadécimale dans les pages Store, staging idempotent, refus d’écrasement et de liens symboliques. Cinq couples texte/fond par thème dépassent le seuil 4,5:1 ; ce n’est pas un audit intégral d’accessibilité.
8. **Intégration réelle en lecture seule** : catalogue chargé, recherche hello, plan APT réel puis rejet sans installation ; scan des mises à jour sans application. Journal : `store-readonly-integration.log`.
9. **Livrable Debian** : `plain-store_0.3.0-1_amd64.deb` construit avec dépendances générées et module lié au binaire. Résolution APT simulée, aucune installation de ce paquet sur l’hôte. La simulation par défaut inclut les recommandations, notamment l’agent Polkit KDE ; le nombre de paquets dépend de l’hôte.
10. **Staging** : 36 assets copiés dans un arbre de travail sans activer le thème ; valeurs XDG copiées uniquement dans un arbre de nouvelle image. Le DEB final est identique à son entrée `packages.chroot`. Aucun `lb build`, aucune ISO générée dans cette phase.
11. **Captures** : quatre PNG issus de véritables fenêtres Qt, thèmes sombre et clair de la galerie et du Store. Catalogue réellement lu, pas de notes ou de compteurs inventés. Pas de capture de bureau Plasma.
12. **Lint local** : ShellCheck et validation TOML/SVG réussis ; formatage C++ des fichiers visuels modifiés. Les tests QML de compilation et d’interaction servent de validation du chargement des composants.

Journaux : `docs/validation/design-system/`. Le fichier `ctest-first.log` conserve l’échec initial d’un test QML (séparateurs de déclarations), corrigé depuis ; les résultats de référence sont les journaux finaux sans suffixe `first`.

## Défauts rencontrés et corrigés

- Chemin de sortie du module QML initialement non conforme à son URI : corrigé en `PlainOS/Design`.
- Syntaxe des déclarations d’enfants dans un test et visibilité de sa scène de test : corrigées ; interactions souris désormais testées réellement.
- Le champ de recherche conservait un retrait local qui chevauchait l’icône commune : retiré au profit du contrôle partagé.
- Doubles connexions inutiles des signaux du `DialogButtonBox` : retirées ; acceptation/rejet uniques testés.
- Taille de rasterisation SVG fixe : remplacée par une taille liée au contrôle et à la densité d’écran. Une première tentative d’assigner la taille implicite, en lecture seule pour `Image`, a été rejetée par les tests ; correction avec une taille explicite et reconstruction finale réussie.
- Ancien script ISO appelant une fonction de staging absente : interface désormais explicite `--target`, assets copiés dans `config/includes.chroot`, pas dans le système du constructeur.
- Ancienne entrée DEB 0.2.0 préparée : comparaison avec la livraison précédente avant retrait de cette seule copie générée, puis staging de 0.3.0. Le paquet historique livré demeure conservé dans les anciens livrables.

## Non validé / non réalisé

- **Plasma/KWin/Wayland réels** : aspect final du thème et des neuf tranches SVG, flou effectif, top bar, panneaux flottants, couleurs d’éléments Breeze de repli, multi-écran, redimensionnement, reprise de session, navigation système.
- **Fenêtres arrondies de tout l’OS** : décorations natives Breeze conservées ; pas de décoration KWin originale ni d’arrondi forcé des fenêtres GTK/XWayland/tiers. Les rayons QML ne remplacent pas un thème de décorations du compositeur.
- **Synchronisation bureau/applications** : le réglage natif est partagé entre applications ; le mode du bureau se choisit séparément. Aucun synchroniseur de `kdeglobals` n’a été ajouté.
- **Applications futures** : pas d’application Fichiers, Terminal, IA, Config, Gaming, Monitor ou Security livrée artificiellement pour montrer le thème.
- **Accessibilité complète** : pas d’audit lecteur d’écran, tactile, grandes tailles de texte sur toutes les pages ni certification WCAG ; quelques compositions à tailles fixes doivent encore être revues aux grandes échelles.
- **Système complet** : pas d’ISO construite, démarrée ou installée, pas de partitionnement, pas d’installation sur le poste de l’utilisateur.
- **Paquets** : aucun nouveau cycle d’installation/suppression dans cette phase visuelle, aucun dépôt ajouté, aucune application Flatpak ajoutée, aucune mise à jour appliquée. Les anciennes validations de transaction hello sont consignées dans le rapport Store 0.2.0, pas présentées comme de nouveaux tests.
- L’AppStream conserve l’avertissement d’URL de site public manquante et l’information de classification de contenu manquante. Aucune adresse publique fictive n’a été inventée.

## Prochaine étape nécessaire

Démarrer une image de développement Debian 13/Plasma 6 en VM, appliquer volontairement le thème, contrôler panneaux, SVG, fenêtres, flou disponible et repli opaque, puis corriger selon ces observations. Implémenter ensuite chaque vraie application native avec le module commun. La présente livraison est un **socle fonctionnel testé**, pas une déclaration prématurée de finition de tout le système.
