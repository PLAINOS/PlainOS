# PlainOS — Design system officiel · socle 1.0

**Livraison de développement — 3 décembre 2026**  
Référence visuelle : image Plain Store fournie par l’utilisateur. Implémentation originale Qt 6/QML et assets Plasma 6, destinée à **Debian 13 Trixie amd64**.

> Ce dépôt contient maintenant un système de design partagé réellement utilisé par Plain Store 0.3.0. Il ne constitue pas encore une distribution entièrement rethémée et validée : les autres applications natives ne sont pas implémentées et le bureau Plasma exige une validation en session réelle.

## 1. Identité

- **Bleu nuit** : fond `#090B18`, panneaux `#12162A`, surfaces relevées `#191E35`.
- **Violet électrique** `#7547FF` : actions principales et sélection ; dégradé violet/indigo pour les boutons.
- **Bleu profond** `#1677FF`, **cyan** `#39C9FF` : accents et focus clavier.
- **Blanc doux** `#F5F6FF` : texte principal ; **gris bleuté** `#A7ADC5` : texte secondaire.
- Typographie Noto Sans ; rayons, métriques, espacement et durées centralisés.
- Thème clair distinct, pas une simple inversion : fond `#F1F3FA`, panneaux blancs, textes bleu encre, cyan assombri pour rester lisible.
- Icônes vectorielles géométriques originales, sans marques propriétaires. Les applications tierces gardent leurs propres icônes lorsqu’elles sont disponibles.

La composition reprend la hiérarchie de la référence, pas ses logiciels proposés ni ses notes : aucune popularité, note, installation ou disponibilité n’est inventée pour remplir l’interface.

## 2. Source de vérité et architecture

```text
design-system/
  tokens.json                   # palettes, rayons, espacement, typographie, mouvement
  Theme.qml                     # adaptateur généré : ne pas modifier directement
  AppearanceController.{h,cpp}  # préférences natives communes et surveillance des changements
  *.qml                         # vrais contrôles Qt Quick Controls
  icons/                        # 23 symboles SVG originaux
  gallery/                      # application native de vérification des composants
  tests/                        # tests Qt C++ + interactions QML
  i18n/design_fr.ts              # traductions françaises ; anglais source
desktop/
  color-schemes/                 # KDE sombre / clair générés
  plasma/desktoptheme/           # surfaces Plasma sombre / clair + repli opaque
  plasma/look-and-feel/          # thème global + disposition volontaire
  wallpapers/                   # fond vectoriel original
  icons/plainos/                # thème freedesktop, repli Breeze/hicolor
  session/                      # valeurs XDG réservées aux nouveaux comptes de l’image
```

**Règle d’évolution :** modifier `design-system/tokens.json`, puis lancer :

```sh
python3 scripts/generate-design-tokens.py
```

Cette commande régénère l’adaptateur QML, les couleurs KDE et les assets de bureau. La géométrie originale des icônes est dans les SVG ; le fond d’écran est une illustration, non une capture du bureau. Les palettes ne sont plus dupliquées dans les pages QML de Plain Store.

Le module `PlainOS.Design` est **lié statiquement** aux applications : il reste centralisé dans les sources, mais une modification du module exige de reconstruire les binaires concernés. Ce n’est pas un moteur de thème tiers chargé arbitrairement à l’exécution.

## 3. Composants utilisables

| Famille | Composants | Comportement conservé |
|---|---|---|
| Fenêtres / surfaces | `Window`, `Surface`, `Card` | fenêtre gérée par le système, bordures, élévation légère |
| Actions | `Button`, `NavigationItem` | clic, clavier, focus cyan, survol, désactivation, sélection |
| Saisie | `TextField`, `SearchField`, `TextArea` | saisie réelle, sélection, texte brut, édition/lecture seule |
| Choix | `Switch`, `CheckBox`, `ComboBox` | état réel, souris/clavier, menu de choix |
| Menus / dialogues | `Menu`, `MenuItem`, `MenuSeparator`, `Dialog` | fermeture, acceptation/rejet, boutons standards Qt |
| État / identité | `ProgressBar`, `Icon`, `Theme`, `Appearance` | progression réelle ou indéterminée, icônes communes, préférences |

Les contrôles héritent de Qt Quick Controls. Les animations sont brèves ; la réduction des animations met les durées à zéro et arrête le déplacement de la progression indéterminée. Le contraste renforcé augmente les contours ; ce réglage n’est pas une certification WCAG de l’ensemble du bureau.

### Intégrer une future application native

```cmake
if(NOT TARGET plainos-design)
  add_subdirectory(/chemin/vers/PlainOS/design-system ${CMAKE_BINARY_DIR}/design-system)
endif()
target_link_libraries(mon-app PRIVATE plainos-designplugin Qt6::Quick Qt6::QuickControls2)
```

```qml
import QtQuick
import QtQuick.Controls
import PlainOS.Design as Design

Design.Window {
    visible: true
    title: "PlainOS"
    Design.Button {
        text: qsTr("Action")
        highlighted: true
        // Connecter ici le vrai service applicatif, jamais une simulation.
    }
}
```

Ne pas déplacer la logique métier, les privilèges ou les confirmations de sécurité dans les composants visuels. Chaque application adapte sa disposition à sa fonction, mais utilise les mêmes tokens. Le présent exemple est un extrait d’intégration, pas une application livrée avec un bouton sans action.

## 4. Préférences partagées

Chemin : `$XDG_CONFIG_HOME/plainos/appearance.ini`, soit généralement `~/.config/plainos/appearance.ini`.

- Apparence sombre par défaut / alternative claire.
- Réduction des animations.
- Contours renforcés.
- Échelle de texte entre 85 et 160 % ; quelques compositions à tailles fixes demandent encore une vérification visuelle complète aux grandes échelles.
- Écriture atomique QSettings, validation des valeurs, signalement des erreurs, surveillance du fichier et de son dossier pour rafraîchir les applications ouvertes.

Ces préférences ne touchent ni aux paquets, ni aux dépôts, ni à `kdeglobals`. Les couleurs du bureau sont encore sélectionnées **séparément** dans les paramètres Plasma. L’ancien réglage sombre interne au moteur Store est laissé intact pour ne pas modifier ce moteur ; l’interface utilise désormais le réglage partagé et démarre en sombre si ce nouveau fichier est absent.

## 5. Intégration effective dans Plain Store

Plain Store **0.3.0** utilise réellement le module : fenêtre, boutons, navigation latérale, recherche, zones de texte, interrupteurs, boîtes de choix, progression et dialogues standards. Les couleurs, la typographie et les arrondis de ses pages suivent les tokens partagés. Ses actions APT/Flatpak et leurs confirmations restent reliées au même moteur.

L’icône Store et le symbole générique de repli utilisent la nouvelle famille graphique. Les miniatures distantes restent désactivées par défaut. Le catalogue visible dans les captures vient des métadonnées réelles disponibles dans l’environnement.

**Moteur préservé :** les huit fichiers `Catalog`, `FlatpakService`, `Safety` et `StoreBackend` (`.cpp`/`.h`) ont exactement les mêmes SHA-256 avant et après la migration. Seuls le démarrage graphique, le fournisseur d’icônes, les ressources, les traductions, CMake et l’interface ont été adaptés.

## 6. Bureau Plasma et fenêtres

Le thème global fournit :

- barre supérieure sombre avec lanceur, espaceur, zone système et horloge Plasma réels ;
- panneau inférieur flottant, centré, ajusté au contenu, avec le gestionnaire de tâches natif ;
- surfaces arrondies, styles sombre et clair, repli opaque ;
- demande de flou au compositeur, seulement si celui-ci le prend en charge ;
- fond vectoriel et thème d’icônes originaux, avec repli upstream pour les éléments non dessinés.

**Préserver la session :** aucun script n’est exécuté contre le bureau de l’utilisateur. Le script de staging copie seulement des fichiers ; il refuse les liens symboliques et les remplacements de fichiers différents. L’application du thème et, séparément, de la disposition des panneaux demeure un choix dans les paramètres Plasma. Voir `desktop/README.md` pour la procédure et la sauvegarde préalable.

Les décorations et poignées de redimensionnement Breeze sont conservées. Le rayon QML d’une surface n’impose pas des coins arrondis à toutes les fenêtres KWin, ni aux applications GTK ou tierces. Il n’y a ni faux flou obtenu par capture d’écran, ni extension propriétaire, ni imitation de menu global macOS.

Le chemin de construction `scripts/build-iso.sh --confirm-build desktop` copie les assets et les valeurs XDG dans l’arbre de la **nouvelle image**. Ces valeurs ne sont pas installées sur l’hôte. Un staging à blanc a été vérifié ; aucune nouvelle ISO n’a été construite ou démarrée pour cette livraison.

## 7. Compiler et vérifier

Dépendances : Debian 13 amd64, Qt 6.8 et dépendances du Store déjà listées dans `scripts/install-dependencies.sh`. Les tests QML demandent `qml6-module-qttest` ; le module commun utilise `qml6-module-qtcore`.

```sh
# Depuis la racine du dépôt : Store + bibliothèque + galerie
cmake -S . -B build/design -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build/design --parallel 2
QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software \
  ctest --test-dir build/design --output-on-failure
python3 -m unittest discover -s tests/integration -v

# Galerie autonome, sans démarrage du Store
cmake -S design-system -B build/design-only -G Ninja
cmake --build build/design-only --parallel 2
build/design-only/plain-design-gallery --language fr

# Store compilable depuis son propre sous-projet (le module reste dans le dépôt)
./scripts/build-store.sh
./scripts/package-store.sh

# Préparer les assets de bureau sans les appliquer
./scripts/stage-desktop.sh --target ./artifacts/desktop-root
```

Le Store refuse de tourner en root. Le paquet DEB contient le module visuel lié au binaire : il n’exige pas de déposer manuellement des fichiers QML dans `/usr`.

## 8. Preuves et limites

- CTest racine : **6/6** ; CTest Store autonome : **6/6**.
- Contrats Python : **12/12** — génération reproductible, contraste de cinq couples par thème, SVG/métadonnées, moteur inchangé, traductions, staging non destructif.
- Tests d’interaction : activation clavier, désactivation, saisie, sélection, interrupteur, case à cocher, menus, dialogues et signal unique d’acceptation/rejet.
- Intégration en lecture seule : catalogue, recherche, plan APT rejeté et scan des mises à jour vérifiés sans mutation.
- Paquet `plain-store_0.3.0-1_amd64.deb` construit ; résolution APT simulée, aucune installation du DEB sur l’hôte.
- Captures dans `docs/screenshots/plain-design-{dark,light}.png` et `plain-store-design-{dark,light}.png` : vrais rendus Qt offscreen, **pas** des captures d’une session Plasma.
- Pas de nouveau dépôt, pas d’installation Flatpak, pas de mise à jour de paquets et pas de changement de session déclenchés par cette phase.

Les répertoires Plain Files, Terminal/AI, Config, Gaming, Settings, Monitor et Security ne contiennent pas encore d’applications natives fonctionnelles à migrer. Leurs symboles sont fournis, mais **leur existence et leur intégration ne sont pas simulées**. La validation Wayland/Plasma multi-écran, du dock, du flou, des décorations, du clavier complet, du tactile et de l’accessibilité globale reste à faire dans une session Debian réelle.

Rapport détaillé : `docs/design-system/VALIDATION.md`. Les rapports `docs/plain-store/VALIDATION.md` et captures sans suffixe `design` décrivent la livraison précédente 0.2.0.
