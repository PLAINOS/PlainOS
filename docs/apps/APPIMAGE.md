# AppImage dans PlainOS

## État

Une première intégration **par utilisateur** est proposée dans la branche
`feat/appimage-user-integration`. Elle ne modifie ni APT/dpkg ni les
transactions Flatpak de Plain Store.

- Détection du format ELF/AppImage Type 1 ou Type 2.
- Copie dans `~/.local/opt/plain-appimages`, sans privilèges administrateur.
- Création d'un lanceur dans `~/.local/share/applications`.
- Désinstallation limitée aux fichiers enregistrés par Plain AppImage.
- Refus des liens symboliques, des remplacements de fichiers et des fichiers
  modifiés depuis leur installation.
- Confirmation explicite et avertissement avant toute copie ; le programme
  n'est jamais exécuté par l'outil d'installation.

## Utilisation

```bash
scripts/system/plain-appimage install ~/Téléchargements/application.AppImage
scripts/system/plain-appimage remove identifiant-du-lanceur.desktop
```

Le nom du lanceur exact est affiché après installation. L'environnement de
bureau actualise normalement son menu à partir des fichiers Desktop Entry.

## Limites de sécurité et compatibilité

Une AppImage est du code exécutable. Son format ne garantit ni l'identité de
l'éditeur, ni la qualité du logiciel, ni l'absence de comportement malveillant.
Vérifier la provenance et les sommes/signatures publiées par l'éditeur avant
d'accepter. Le SHA-256 enregistré sert à détecter une modification ultérieure ;
il ne prouve pas l'authenticité du fichier.

Le helper ne télécharge rien, ne lance pas l'AppImage, ne demande pas root et
n'installe pas de dépendances. L'exécution peut nécessiter des bibliothèques
compatibles ou FUSE selon l'AppImage et la configuration Debian. Aucun mode
`--appimage-extract` automatique ni contournement de sécurité n'est ajouté.

Cette première étape ne fournit pas encore l'association automatique des
fichiers téléchargés, une intégration Plain Store, ni un bac à sable. Elle doit
être testée sur Debian 13/KDE Plasma et dans une ISO avant d'être annoncée comme
fonctionnalité publiée.
