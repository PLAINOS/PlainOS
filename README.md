# PlainOS · Debian 13

**Simple Outside. Powerful Inside.**

Projet de distribution Debian 13 Trixie, systemd, APT/DEB, Debian Live Build, images distinctes amd64 et arm64,
avec un bureau KDE Plasma et des applications Qt 6 natives.

## Livrable actuel : Design System 1.0 + Plain Store 0.3.0

[Documentation et compilation](apps/plain-store/README.md) ·
[Design system](docs/design-system/README.md) · [Validation actuelle](docs/design-system/VALIDATION.md) ·
[Architecture](ARCHITECTURE.md) · [Validation précédente du Store](docs/plain-store/VALIDATION.md)

Le module partagé `PlainOS.Design` est intégré à Plain Store. Les styles Plasma
sombre/clair et une disposition volontaire sont préparés, mais pas validés en
session Plasma réelle. Les autres applications natives restent à implémenter.

Plain Store est implémenté en C++/QML. Les recherches, inventaires, résolutions et
transactions utilisent de véritables gestionnaires de paquets. Des captures
**du programme compilé** sont disponibles dans `docs/screenshots/`.

```bash
scripts/build-store.sh
scripts/test-store.sh
scripts/run-store.sh --language fr
scripts/package-store.sh
```

Le paquet DEB et les sources sont les livrables logiciels de cette étape. Plain Store se compile et se package nativement en amd64 ou arm64 ; le paquet d'une architecture incompatible est écarté de l'espace de construction ISO.
La configuration `debian-live/` permet de préparer des images Live distinctes `amd64` et `arm64`. **Une ISO amd64 est construite automatiquement par GitHub Actions** (voir « Télécharger l'ISO » ci-dessous) ; elle doit être testée en VM avant tout usage. Les builds arm64 : les builds doivent être exécutés sur un hôte Debian 13 natif de l'architecture cible puis testés en VM ou sur matériel réel. Les autres
applications PlainOS du cahier des charges restent à développer.

Aucun dépôt externe, modèle IA, jeu ou composant de compatibilité Windows n'est
installé automatiquement. L'ajout de Flathub exige une autorisation explicite.

Voir [INSTALL.md](INSTALL.md) pour installer le DEB, [SECURITY.md](SECURITY.md)
pour les frontières de sécurité et [ROADMAP.md](ROADMAP.md) pour la suite.

## Télécharger l'ISO

**➡️ [Dernière ISO PlainOS (Releases)](https://github.com/demomomm-max/PlainOS/releases/latest)**

1. Télécharge le fichier `.iso` (ou tous les `.part` puis assemble-les, voir la page de la Release).
2. Vérifie `SHA256SUMS` (`Get-FileHash PlainOS-Desktop-AMD64.iso` sous PowerShell).
3. VirtualBox : Nouvelle VM, Linux / Debian (64-bit), 4 Go de RAM, 128 Mo de mémoire vidéo,
   ISO dans le lecteur optique, démarrage Optique en premier. **Aucune clé USB nécessaire.**

Pour générer une nouvelle ISO : onglet **Actions > Build PlainOS ISO > Run workflow**.
Le lien ci-dessus n'est visible par d'autres personnes que si le dépôt est public.

## Live, architectures et création de jeux

- Guide Live / VirtualBox : [docs/live/README.md](docs/live/README.md)
- Jeux dans un fichier `.pgame` : [games/README.md](games/README.md)
- Mises à jour de firmware et pilotes : [system/drivers/README.md](system/drivers/README.md)

Build natif sur Debian 13 : `sudo scripts/build-iso.sh --confirm-build lite amd64`
(pour VirtualBox x86-64). Le build ARM64 se fait sur un hôte Debian ARM64 avec
`sudo scripts/build-iso.sh --confirm-build lite arm64`. Voir le guide avant de
lancer un installateur ou de modifier un disque.
