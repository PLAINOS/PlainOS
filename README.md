<p align="center">
  <img src="branding/plainos-logo-transparent.png" alt="Logo PlainOS" width="180">
</p>

<h1 align="center">PlainOS</h1>

<p align="center"><b>Simple Outside. Powerful Inside.</b></p>

<p align="center">
  Une distribution Linux basée sur <b>Debian 13</b>, avec un bureau <b>KDE Plasma</b> moderne,<br>
  pensée pour les débutants comme pour les utilisateurs avancés.
</p>

<p align="center">
  <a href="https://github.com/PLAINOS/PlainOS/releases/latest"><img alt="Dernière ISO" src="https://img.shields.io/github/v/release/PLAINOS/PlainOS?label=derni%C3%A8re%20ISO&style=flat-square"></a>
  <a href="https://github.com/PLAINOS/PlainOS/actions/workflows/build-iso.yml"><img alt="Construction de l'ISO" src="https://img.shields.io/github/actions/workflow/status/PLAINOS/PlainOS/build-iso.yml?label=build&style=flat-square"></a>
  <a href="LICENSE"><img alt="Licence MIT" src="https://img.shields.io/badge/licence-MIT-blue?style=flat-square"></a>
  <img alt="Base Debian 13" src="https://img.shields.io/badge/base-Debian%2013-a80030?style=flat-square">
  <img alt="Bureau KDE Plasma" src="https://img.shields.io/badge/bureau-KDE%20Plasma-1d99f3?style=flat-square">
</p>

<p align="center">
  <a href="#télécharger">Télécharger</a> ·
  <a href="#essayer-dans-une-machine-virtuelle">Essayer</a> ·
  <a href="#fonctionnalités">Fonctionnalités</a> ·
  <a href="#construire-liso-toi-même">Construire</a> ·
  <a href="#contribuer">Contribuer</a> ·
  <a href="#documentation">Documentation</a>
</p>

> **⚠️ Projet en développement (version 0.2.0-dev.1).** Les images se construisent automatiquement mais doivent être testées en machine virtuelle avant tout usage sur un vrai PC. Voir [Limites connues](#limites-connues).

---

## Pourquoi PlainOS ?

| | |
|---|---|
| **Simple** | Un bureau moderne en français, un assistant de bienvenue et une boutique d'applications. Pas de terminal obligatoire. |
| **Compatible** | Applications Linux, paquets `.deb`, programmes Windows `.exe` et `.msi` via Wine, Flatpak. |
| **Prêt pour les jeux** | Un bouton installe Steam et la prise en charge 32 bits de Wine. |
| **Personnalisable** | KDE Plasma permet de changer presque tout : thèmes, icônes, barre, raccourcis, animations. |
| **Solide** | Debian 13 Trixie, systemd, APT et ses dépôts signés. |

## Fonctionnalités

**Bureau et interface**
- Thème PlainOS sombre : fond crépuscule, barre en bas, dock flottant, animations des fenêtres.
- Écran de connexion et écran de verrouillage personnalisés.
- Assistant de bienvenue au premier lancement : réseau, compte, jeux, personnalisation.
- Interface en français, clavier AZERTY.

**Logiciels**
- **Plain Store**, une boutique native (Qt 6), et **Discover**.
- Ouverture des `.exe`, `.msi` et `.deb` par double-clic, avec proposition de raccourci sur le Bureau.
- Flatpak (Flathub s'ajoute avec ton accord).

**Matériel**
- Ethernet et Wi-Fi avec NetworkManager.
- Bluetooth, firmwares courants, pilotes graphiques libres.

## Télécharger

**➡️ [Dernière ISO (Releases)](https://github.com/PLAINOS/PlainOS/releases/latest)**

| Variante | Pour qui ? |
|---|---|
| `desktop` | Bureau KDE Plasma complet (recommandé) |
| `lite` | Bureau léger pour les vieux PC |
| `minimal` | Base sans bureau, pour construire son propre système |

1. Télécharge le fichier `.iso`. S'il est découpé en `.part00`, `.part01`…, télécharge **tous** les morceaux dans le même dossier, puis assemble-les :
   - Windows (`cmd`) : `copy /b PlainOS-Desktop-AMD64.iso.part00 + PlainOS-Desktop-AMD64.iso.part01 PlainOS.iso`
   - Linux / macOS : `cat PlainOS-*.iso.part* > PlainOS.iso`
2. Vérifie l'empreinte avec `SHA256SUMS` (Windows : `certutil -hashfile PlainOS.iso SHA256`).
3. Lis la description de la Release : **✅** signifie que le démarrage a été vérifié automatiquement, **⚠️** que le test a échoué.

## Configuration requise

| | Minimum | Recommandé |
|---|---|---|
| Processeur | 64 bits (Intel ou AMD), 2 cœurs | 4 cœurs ou plus |
| Mémoire | 2 Go (variante `minimal`) · 4 Go (`desktop`) | 8 Go ou plus |
| Disque | 25 Go | 40 Go ou plus |
| Graphique | Pilote libre (Intel, AMD) | Compatible Vulkan pour les jeux |

Seule l'architecture **amd64** est construite automatiquement.

## Essayer dans une machine virtuelle

Dans **VirtualBox** :

| Réglage | Valeur |
|---|---|
| Type / version | Linux / Debian (64-bit) |
| Mémoire / processeurs | 4 Go de RAM, 2 processeurs ou plus |
| Disque | 40 Go ou plus |
| Affichage | VMSVGA, 128 Mo de mémoire vidéo, accélération 3D désactivée |
| Système | EFI désactivé |
| Lecteur optique | l'ISO (pas de clé USB nécessaire) |

**Mode Live** (sans installer) : utilisateur `plain`, mot de passe `live` (valeur par défaut de Debian Live). La session s'ouvre normalement toute seule. Comptes et réglages sont effacés à l'extinction.

**Installation :** choisis l'entrée d'installation au démarrage. Elle te fait créer ton propre compte. Ne l'utilise que dans une machine virtuelle, ou sur un disque dont tu as sauvegardé le contenu.

> Dans une VM, le Wi-Fi et le Bluetooth de ton PC ne sont pas visibles : la « connexion filaire » est virtuelle et passe par la machine hôte. Pour tester le vrai Wi-Fi, démarre un PC sur une clé USB en mode Live.

## Premiers pas

1. Au premier lancement, l'assistant **Bienvenue sur PlainOS** s'ouvre.
2. **Réseau :** clique sur l'icône réseau de la barre. Le Wi-Fi et le Bluetooth se détectent automatiquement si le matériel est pris en charge.
3. **Logiciels :** ouvre **Plain Store** ou **Discover**.
4. **Jeux :** dans l'assistant, **Gaming → Activer le gaming** installe Steam et Wine 32 bits (connexion Internet requise).
5. **Programmes Windows :** double-clique sur un `.exe`. PlainOS demande confirmation, le lance avec Wine et propose un raccourci sur le Bureau.
6. **Personnaliser :** **Paramètres** → Apparence, Raccourcis, Démarrage.

## Construire l'ISO toi-même

**Sans rien installer :** onglet **Actions → Build PlainOS ISO → Run workflow** sur GitHub. Compte 30 à 60 minutes. L'ISO est publiée dans les Releases.

**En local** (Docker, environ 25 Go libres) :

```bash
scripts/build-in-docker.sh desktop   # desktop | lite | minimal
scripts/test-vm.sh                   # démarre l'ISO dans QEMU et vérifie le démarrage
```

**Sur Debian 13 :** `sudo scripts/build-iso.sh --confirm-build desktop amd64`

## Plain Store

Boutique d'applications en C++/QML (Qt 6) qui s'appuie sur de vrais gestionnaires de paquets.

```bash
scripts/build-store.sh
scripts/test-store.sh
scripts/package-store.sh
```

Voir [apps/plain-store/README.md](apps/plain-store/README.md).

<p align="center">
  <img src="docs/screenshots/plain-store-dark.png" alt="Plain Store, thème sombre" width="720">
</p>

## Limites connues

- **Pas tout le cahier des charges.** Il manque encore : `.rpm`, AppImage et Snap intégrés, Lutris et Heroic, sauvegardes et snapshots système, choix entre GNOME, XFCE et KDE, Secure Boot.
- **Base Debian, pas Arch.** PlainOS utilise APT. Un système fondé sur Pacman demanderait de reconstruire le projet sur Arch Linux.
- **Anti-triche.** Easy Anti-Cheat et BattlEye ne fonctionnent sous Linux que si l'éditeur du jeu les a activés. PlainOS ne peut pas contourner les autres.
- **Animations.** Elles demandent l'accélération graphique, parfois instable dans une machine virtuelle.

## Contribuer

Les contributions sont bienvenues, même petites.

1. **Signaler un problème :** ouvre une [issue](https://github.com/PLAINOS/PlainOS/issues) avec la version de l'ISO, ton environnement (VirtualBox, PC réel) et une capture d'écran.
2. **Proposer un changement :** fais un fork, crée une branche, puis ouvre une pull request.
3. **Tester :** lance `python3 -m unittest discover -s tests/integration` avant d'envoyer. Les modifications de l'ISO se vérifient en la construisant et en la démarrant.
4. **Sécurité :** lis [SECURITY.md](SECURITY.md) avant de signaler une faille.

## Documentation

[Installation](INSTALL.md) · [Architecture](ARCHITECTURE.md) · [Feuille de route](ROADMAP.md) · [Sécurité](SECURITY.md) · [Contribuer](CONTRIBUTING.md) · [Journal des changements](CHANGELOG.md)
· [Mode Live](docs/live/README.md) · [Récupération](docs/RECOVERY.md) · [Matériel](docs/HARDWARE.md) · [Composants système](docs/SYSTEM-COMPONENTS.md) · [Design system](docs/design-system/README.md) · [Jeux `.pgame`](games/README.md) · [Pilotes et firmware](system/drivers/README.md)

## Licence

PlainOS est distribué sous licence [MIT](LICENSE). Debian, KDE Plasma, Wine et les autres composants gardent leurs propres licences.
