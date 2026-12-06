# Plain Store — version de développement 0.3.0

Cette version utilise le module visuel partagé [`PlainOS.Design`](../../docs/design-system/README.md).
[Validation de la migration 0.3.0](../../docs/design-system/VALIDATION.md).
La compilation autonome demande aussi le répertoire frère `design-system/` du dépôt.

Boutique **native C++ / Qt 6 / QML** pour **Debian 13 Trixie, amd64** et PlainOS.
Ce dépôt contient du code compilable et des transactions réelles, pas une interface web.
L'interface s'inspire des principes d'un gestionnaire de logiciels par catégories,
mais son code, son symbole et son identité PlainOS sont originaux.

## Compiler et lancer

Depuis la racine de PlainOS, après lecture du script de dépendances :

```bash
sudo scripts/install-dependencies.sh --confirm
scripts/build-store.sh
scripts/run-store.sh --language fr
# Anglais : scripts/run-store.sh --language en
scripts/test-store.sh
scripts/package-store.sh
```

Compilation indépendante du reste de PlainOS :

```bash
cmake -S apps/plain-store -B build/plain-store -G Ninja \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build/plain-store --parallel 2
QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software \
  ctest --test-dir build/plain-store --output-on-failure
```

L'application graphique **refuse de démarrer en root**. Ne pas la lancer avec sudo.
Une session Plasma fonctionnelle doit fournir le bus D-Bus système et un agent
Polkit pour afficher l'authentification administrateur.

## Fonctionnalités effectivement implémentées

- Accueil : sélection éditoriale de logiciels réellement présents dans le catalogue.
  Aucune mesure de popularité, note, faux avis ou classement payé.
- Catégories Freedesktop, recherche locale temporisée, liste virtualisée,
  versions récentes uniquement lorsque des dates AppStream existent.
- Fiches : descriptions AppStream, éditeur lorsqu'il est renseigné, mainteneur DEB
  distingué de l'éditeur, versions et tailles APT, dépendances, politique des sources.
- Captures issues des métadonnées : chargement distant désactivé par défaut,
  message explicite lorsqu'aucune capture prise en charge n'est disponible.
- Inventaire réel dpkg et Flatpak ; les applications graphiques sont affichées,
  pas tous les paquets de bibliothèques installés.
- Choix DEB / Flatpak pour les identités AppStream concordantes. Quelques identités
  d'applications usuelles sont normalisées explicitement ; il ne s'agit pas d'une
  reconnaissance universelle de logiciels équivalents.
- APT : résolution, simulation avec dépendances, installation, désinstallation sans
  suppression automatique de dépendances, recherche et application de mises à jour.
- Flatpak : inventaires utilisateur/système, résolution des transactions avec
  libflatpak, permissions, installation, suppression et mise à jour avec dépendances.
- Progression native réelle, sortie des opérations, annulation lorsque le moteur
  l'autorise ; une seule transaction à la fois.
- Historique local, écriture atomique, fichier privé, états d'échec/interruption.
- Apparences claire/sombre, traduction française complète et anglais source.
- Entrée Applications via le paquet DEB ; épinglage Plasma facultatif et confirmé.

## Architecture

| Fichier | Responsabilité |
|---|---|
| `src/Catalog.*` | Lecture AppStreamQt, dpkg-query, apt-cache, inventaires Flatpak |
| `src/StoreBackend.*` | État QML, transactions PackageKit/APT, consentement, historique |
| `src/FlatpakService.*` | Transactions libflatpak, résolution, clés de dépôts et progression |
| `src/Safety.*` | Validation d'identifiants, médias autorisés, empreintes des plans |
| `src/IconProvider.h` | Icônes locales ou symbole de repli original, sans faux logo d'éditeur |
| `ui/` | Interface Qt Quick, sans exécution de commandes shell |
| `tests/` | Tests Qt, essais d'intégration réels et essais administrateur séparés |

Les lectures longues et les opérations Flatpak s'exécutent en arrière-plan.
Les commandes de lecture sont lancées avec `QProcess` et des arguments séparés,
**jamais à travers `sh -c`, `system()` ou une concaténation de commande shell**.
PackageKit utilise le moteur APT de Debian et délègue les droits à Polkit.
Les bibliothèques tierces sont liées dynamiquement, pas copiées dans le projet.

## Consentement et sécurité

1. Résoudre une application n'autorise pas son installation.
2. Un plan affiche les paquets/références et les dépendances proposés par le moteur.
3. Un jeton d'approbation à usage unique expire après deux minutes.
4. L'autorisation appartient au plan interne, pas à une commande fournie par QML.
5. APT est lancé avec `TransactionFlagOnlyTrusted`, y compris en simulation.
   Le plan est simulé de nouveau avant exécution ; un changement détecté l'invalide.
6. Les suppressions de dépendances sont refusées, de même que celles de composants
   protégés et des paquets déclarés essentiels.
7. Pour Flatpak, le signal `ready` résout réellement les opérations avant déploiement.
   Le premier passage s'arrête avant exécution ; le second vérifie l'empreinte,
   comprenant les commits, ainsi que la vérification GPG de chaque dépôt utilisé.
8. Les ajouts implicites de dépôts Flatpak sont refusés. Flathub n'est ajouté que
   par l'action dédiée, après confirmation explicite. Aucun dépôt APT n'est ajouté.
9. Les signatures du dépôt ne constituent **pas** une vérification de l'éditeur.
   L'interface n'attribue aucun badge d'éditeur vérifié sans preuve.
10. L'interface n'intègre ni télémétrie, ni clé secrète, ni suppression automatique
    de services ou de fichiers utilisateur, ni réparation forcée de dpkg.

APT authentifie les index Debian signés, puis les empreintes des paquets ; il ne
s'agit pas d'une signature individuelle de chaque fichier DEB. La politique
Polkit et la configuration APT du système restent les frontières de privilèges.
Aucune règle Polkit permissive n'est livrée.

La double simulation APT **ne constitue pas** une transaction atomique entre
l'aperçu et l'exécution : un autre administrateur peut changer l'état du système.
Ne pas lancer plusieurs gestionnaires de paquets simultanément. Les verrous,
contrôles de signatures et protections du moteur APT restent actifs.

## Métadonnées, sources et confidentialité

Le catalogue vient des métadonnées AppStream déjà disponibles sur le système.
La recherche initiale fonctionne sans connexion. Pour télécharger les métadonnées
récentes, utiliser l'action d'actualisation, qui demande confirmation.

Le chargement des captures doit être autorisé. Les URL initiales sont limitées à
HTTPS sur `appstream.debian.org`, `screenshots.debian.net`, `dl.flathub.org` et
`flathub.org`. Les images absentes ne sont jamais remplacées par de fausses captures.
Les applications peuvent utiliser une icône générique lorsque leur icône n'est
pas installée localement. Les textes et illustrations des applications tierces
restent la propriété de leurs auteurs.

L'historique se trouve sous le répertoire de données Qt de l'application :
`$XDG_DATA_HOME/PlainOS/Plain Store/history.json` (par défaut `~/.local/share/...`).
Il est limité à 300 opérations, protégé en lecture/écriture pour son propriétaire
et effaçable depuis la boutique. Aucun journal n'est envoyé à un serveur.

## Paquet Debian et ISO

```bash
scripts/package-store.sh
# Examiner la structure et les dépendances :
dpkg-deb --info artifacts/plain-store_0.3.0-1_amd64.deb
dpkg-deb --contents artifacts/plain-store_0.3.0-1_amd64.deb
# Installation explicite sur une machine Debian 13 :
sudo apt install ./artifacts/plain-store_0.3.0-1_amd64.deb
# Préparer les entrées Debian Live Build, SANS installer sur l'hôte :
scripts/integrate-store-iso.sh
```

Le DEB embarque le binaire, les interfaces et traductions, le symbole SVG,
l'entrée `.desktop`, les métadonnées AppStream et la documentation. Ses dépendances
natives sont calculées par `dpkg-shlibdeps` via CPack. Le paquet de développement
n'est pas signé par une autorité de publication PlainOS : le SHA-256 fourni
vérifie son intégrité, pas l'identité d'un éditeur public.

L'intégration copie le DEB dans `debian-live/config/packages.chroot/`. Recréer un
répertoire live-build neuf après modification des entrées. La présence de ces
fichiers ne signifie pas qu'une nouvelle ISO Debian a été construite ou validée.

## Tests et niveau de validation

Voir `../../docs/validation/plain-store/` et `../../docs/plain-store/VALIDATION.md`.
Le cycle `hello` n'est **jamais lancé** par les tests habituels :

```bash
# SEULEMENT après accord explicite, dans une VM/environnement jetable :
sudo build/plain-store/store-integration --confirm-hello-cycle
```

Ce test refuse de commencer si `hello` existe déjà et refuse tout plan modifiant
un autre paquet. Il vérifie installation et retrait avec dpkg-query.

### Limites avant une version de production

- Les cycles complets installation/suppression Flatpak avec un dépôt réel n'ont
  pas été exécutés ici : aucun ajout de Flathub n'a été autorisé.
- L'authentification graphique Polkit et l'épinglage au Dock nécessitent une session
  Plasma réelle ; le rendu hors écran ne les valide pas.
- Les coupures réseau, disques pleins, verrous concurrents, paquets aux scripts
  interactifs et migrations Flatpak EOL/rebase demandent une campagne VM dédiée.
- Pas de file d'opérations parallèle, de classement communautaire, de détection
  universelle des équivalences ou d'édition graphique arbitraire des sources APT.
- Pas de restauration automatique universelle : les transactions dpkg ne sont pas
  réversibles en général. Sauvegarder avant les changements système importants.
- Les mises à jour s'appliquent individuellement, avec revue du plan ; aucune mise
  à niveau de distribution et aucun nettoyage automatique des dépendances.

**Statut honnête : version native de développement, fonctionnelle sur les parcours
APT testés ; pas une certification de stabilité ou de sécurité pour une sortie publique.**
