<p align="center">
  <img src="branding/plainos-logo.png" alt="Logo PlainOS" width="180">
</p>

<h1 align="center">PlainOS</h1>

<p align="center"><b>Simple Outside. Powerful Inside.</b><br>
Une distribution Linux basée sur Debian 13, avec un bureau KDE Plasma moderne, pensée pour être simple à prendre en main et personnalisable.</p>

> **État : projet en développement.** Les images se construisent automatiquement, mais elles doivent être testées en machine virtuelle avant tout usage sur un vrai PC. Voir [Limites connues](#limites-connues).

## Ce que contient PlainOS

- **Base :** Debian 13 « Trixie », systemd, APT et paquets `.deb`.
- **Bureau :** KDE Plasma avec un thème PlainOS (fond crépuscule, barre en bas, dock flottant), en français.
- **Écran de connexion** et **assistant de bienvenue** au premier lancement (réseau, compte, jeux, personnalisation).
- **Plain Store :** boutique d'applications native (Qt 6), en plus de Discover.
- **Windows et Debian :** ouverture des `.exe` et `.msi` avec Wine, et des `.deb`, par double-clic, sans terminal, avec proposition de raccourci sur le Bureau.
- **Jeux :** un bouton de l'assistant installe Steam et la prise en charge 32 bits de Wine.
- **Matériel :** NetworkManager (Ethernet et Wi-Fi), Bluetooth, firmwares courants.
- **Autres formats :** Flatpak (Flathub à configurer avec ton accord).

## Télécharger l'ISO

**➡️ [Dernière ISO (Releases)](https://github.com/PLAINOS/PlainOS/releases/latest)**

1. Télécharge le fichier `.iso`. S'il est découpé en `.part00`, `.part01`…, télécharge **tous** les morceaux puis assemble-les.
   - Windows (`cmd`) : `copy /b PlainOS-Desktop-AMD64.iso.part00 + PlainOS-Desktop-AMD64.iso.part01 PlainOS.iso`
   - Linux / macOS : `cat PlainOS-*.iso.part* > PlainOS.iso`
2. Vérifie l'empreinte avec `SHA256SUMS` (Windows : `certutil -hashfile PlainOS.iso SHA256`).
3. Lis la description de la Release : **✅** signifie que le démarrage a été vérifié automatiquement, **⚠️** que le test a échoué.

## Essayer dans VirtualBox

| Réglage | Valeur |
|---|---|
| Type / version | Linux / Debian (64-bit) |
| Mémoire | 4 Go de RAM, 2 processeurs ou plus |
| Disque | 40 Go ou plus (pour installer) |
| Affichage | VMSVGA, 128 Mo de mémoire vidéo, accélération 3D désactivée |
| Système | EFI désactivé |
| Lecteur optique | l'ISO (pas de clé USB nécessaire) |

**Mode Live :** utilisateur `plain`, mot de passe `live` (mot de passe par défaut de Debian Live). La session s'ouvre normalement toute seule. Les comptes et réglages sont effacés à l'extinction.

**Installation :** choisis l'entrée d'installation au démarrage. Elle te fait créer ton propre compte. Ne l'utilise qu'à l'intérieur d'une VM, ou sur un disque dont tu as sauvegardé le contenu.

> Dans une VM, le Wi-Fi et le Bluetooth de ton PC ne sont pas visibles. La « connexion filaire » est virtuelle et passe par le réseau de la machine hôte. Pour tester le vrai Wi-Fi, démarre un PC sur une clé USB en mode Live.

## Construire l'ISO toi-même

Sans rien installer : onglet **Actions → Build PlainOS ISO → Run workflow** sur GitHub. La construction dure 30 à 60 minutes et publie une Release.

En local (Docker, environ 25 Go libres) :

```bash
scripts/build-in-docker.sh desktop   # desktop | lite | minimal
scripts/test-vm.sh                   # démarre l'ISO dans QEMU et vérifie le démarrage
```

Construction native sur Debian 13 : `sudo scripts/build-iso.sh --confirm-build desktop amd64`.

## Plain Store

Boutique C++/QML (Qt 6) qui utilise de vrais gestionnaires de paquets.

```bash
scripts/build-store.sh
scripts/test-store.sh
scripts/package-store.sh
```

Voir [apps/plain-store/README.md](apps/plain-store/README.md).

## Limites connues

- **Pas tout le cahier des charges.** Il manque encore notamment : prise en charge `.rpm`, AppImage et Snap intégrée, Lutris et Heroic, sauvegardes et snapshots système, choix entre GNOME, XFCE et KDE, Secure Boot.
- **Base Debian, pas Arch.** PlainOS utilise APT. Un système fondé sur Pacman demanderait de reconstruire le projet sur Arch Linux.
- **Anti-triche.** Easy Anti-Cheat et BattlEye ne fonctionnent sous Linux que si l'éditeur du jeu les a activés. PlainOS ne peut pas contourner les autres.
- **Architecture.** Seule l'ISO amd64 est construite automatiquement. L'arm64 demande un hôte Debian ARM64.
- **Mémoire graphique.** Les animations de fenêtres demandent l'accélération graphique, parfois instable dans une VM.

## Documentation

[INSTALL.md](INSTALL.md) · [ARCHITECTURE.md](ARCHITECTURE.md) · [ROADMAP.md](ROADMAP.md) · [SECURITY.md](SECURITY.md) · [CHANGELOG.md](CHANGELOG.md)
· [Mode Live](docs/live/README.md) · [Design system](docs/design-system/README.md) · [Jeux `.pgame`](games/README.md) · [Pilotes et firmware](system/drivers/README.md)

## Licence

Voir le fichier [LICENSE](LICENSE).
