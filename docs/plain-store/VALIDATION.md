# Plain Store 0.2.0 — bilan de livraison

**Date : 3 décembre 2026. Cible : Debian 13 Trixie, amd64.**

## Livrables

- Code natif : `apps/plain-store/` ; compilation indépendante CMake.
- Paquet : `artifacts/plain-store_0.2.0-1_amd64.deb`.
- Empreinte : `artifacts/plain-store.SHA256SUMS`.
- Sources : archive séparée `PlainOS-PlainStore-0.2.0-source.tar.gz`.
- Documentation principale : `apps/plain-store/README.md` et `INSTALL.md`.
- Captures du programme compilé : `docs/screenshots/plain-store-*.png`.

Les captures proviennent de `QQuickWindow::grabWindow()`, avec le moteur logiciel
Qt hors écran. Il ne s'agit ni de compositions graphiques ni d'un faux site OS.

## Résultats réellement obtenus

| Vérification | Résultat |
|---|---|
| Compilation autonome C++/Qt/QML | Réussie sur Debian 13 |
| Compilation à la racine de PlainOS | Réussie |
| Contrôles Qt du moteur | 14 résultats QtTest réussis, initialisation/finalisation comprises |
| Chargement des pages natives | Réussi en français et en anglais, sans avertissement QML |
| Contrôles de cohérence des sources | 4 tests Python réussis |
| Diagnostics Rust existants | 6 tests réussis, sans dépendance réseau |
| Catalogue réel | 1 846 entrées chargées depuis AppStream / gestionnaires locaux |
| Recherche réelle `hello` | Entrée du paquet Debian trouvée |
| Fiche APT asynchrone | Version et dépendances effectivement chargées et testées |
| Simulation APT puis refus de consentement | Plan réel obtenu, aucune installation déclenchée |
| Installation APT autorisée de `hello` | Réussie par le moteur PackageKit/APT de l'application |
| Retrait autorisé de `hello` | Réussi, confirmé séparément par dpkg-query |
| Liste des mises à jour | 5 propositions réelles au moment de l'essai, aucune appliquée |
| Dépôt Flatpak inexistant | Échec réel attendu, correctement signalé |
| Dépôts Flatpak à la fin | Aucun dépôt utilisateur ou système ajouté |
| Emballage DEB | Réussi, dépendances natives calculées par dpkg-shlibdeps |
| Installation du DEB en simulation APT | Résolution réussie, sans installation réelle du DEB sur l'hôte |
| Intégration Live Build | Script de préparation fourni ; aucune validation ISO revendiquée |
| ShellCheck / TOML / SVG | Réussis |
| Format C++ | Vérifié avec clang-format |

Les essais administrateur ont utilisé le binaire **de test séparé**, sur le même
moteur `prepare → approve → PackageKit/APT` que l'interface. Ils avaient été
explicitement autorisés dans l'environnement isolé. Ils ne prouvent pas qu'un
agent d'authentification graphique Plasma a été testé. Le test refuse tout plan
modifiant un autre paquet que `hello`, et le paquet est absent après le cycle.

La capture de confirmation montre un véritable plan APT ; sa création n'autorise
aucune installation. Les fichiers de journaux se trouvent sous
`docs/validation/plain-store/`, notamment :

- `build.log`, `full-tests.log`, `source-tests.log` ;
- `integration-hello-cycle.log`, `final-state.log` ;
- `root-build.log`, `root-tests.log`, `lint.log` ;
- `package.log`, `deb-install-simulation.log` ;
- `native-dark.log`, `native-light.log`, `native-details.log`, `native-confirmation.log`.

Les journaux dont le nom contient `initial` documentent des erreurs de
construction initiales corrigées ; les résultats finaux ci-dessus les remplacent.

## Fichiers créés et modifiés

### Créés pour la boutique

- `apps/plain-store/src/` : catalogue, contrôleur des transactions, moteur Flatpak,
  garde-fous, fournisseur d'icônes et point d'entrée natif.
- `apps/plain-store/ui/` : fenêtre, navigation, cartes, fiches, paramètres et boutons.
- `apps/plain-store/tests/`, `i18n/`, `assets/`, `packaging/`, `README.md`, `LICENSE`.
- Scripts dédiés de compilation, lancement, test, emballage et préparation ISO.
- Symbole original SVG et huit PNG transparents de 16 à 512 pixels.
- Documentation, captures, tests de cohérence, workflow CI Debian et manifeste de versions.

### Modifiés à la racine

- `CMakeLists.txt` : branchement de la vraie application native, remplacement de la
  référence prématurée à une application de bienvenue absente.
- `scripts/install-dependencies.sh` : dépendances Debian du module.
- `scripts/build-iso.sh`, `setup-dev.sh` : annotations ShellCheck ciblées.
- `debian-live/auto/config` et `auto/build` : correction de l'option de compression
  non prise en charge, sans prétendre qu'une nouvelle construction ISO a abouti.
- `.gitignore` : exclusion des produits de compilation et des DEB générés.
- `Cargo.lock` : génération du verrou du module de diagnostic Rust existant.

## Validation restante avant publication

1. **Flatpak positif** : installation, mise à jour et suppression d'une vraie
   application, après autorisation d'un dépôt et des téléchargements nécessaires.
   Les appels libflatpak sont implémentés et liés, mais aucun déploiement Flatpak
   positif n'a été effectué ici. Le refus d'un dépôt inexistant, lui, a été testé.
2. **Session Plasma** : fenêtre d'authentification Polkit, entrée du menu installée
   et épinglage effectif dans un Dock utilisateur réel.
3. **Robustesse système** : signatures invalides, manque d'espace, réseau interrompu,
   verrous concurrents, redémarrage pendant dpkg et paquets aux scripts interactifs.
4. **Publication** : identité de maintenance et URL publiques réelles. Le validateur
   AppStream signale encore l'absence de page d'accueil (`url-homepage-missing`) ;
   aucun site fictif n'a été inventé pour masquer cet avertissement.
5. **Distribution** : reconstruire et amorcer une ISO Debian incluant le DEB,
   puis tester son installation sur un disque virtuel jetable.

**Conclusion : livraison d'une version native de développement avec parcours APT
réels validés, pas déclaration d'une boutique de production entièrement qualifiée.**
