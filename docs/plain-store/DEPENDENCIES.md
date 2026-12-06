# Dépendances Debian 13

Versions effectivement utilisées : voir `dependencies.lock.tsv`.
Les contraintes minimales sont dans le CMake du module et les dépendances natives
du DEB sont calculées avec dpkg-shlibdeps. Les correctifs de sécurité de Trixie ne
sont pas bloqués par un gel aveugle des versions de l'OS.

Les dépendances obligatoires se trouvent dans Debian officiel (main). Aucun AUR,
dépôt d'une autre distribution ou dépôt tiers de compilation n'est nécessaire.
Une construction à l'identique octet pour octet nécessiterait aussi un miroir
Debian daté et la fixation complète de l'environnement ; ce n'est pas revendiqué.

L'installation de PackageKit et d'AppStream fournit leurs politiques et réglages
Debian standards. La boutique ne remplace aucune politique Polkit et n'ajoute pas
Flathub au premier démarrage.
