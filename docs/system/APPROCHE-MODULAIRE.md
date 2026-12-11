# Approche modulaire : Debian et APT

PlainOS reste basé sur Debian et APT : aucun dépôt Arch ni Pacman n'est ajouté.
Les images `minimal`, `lite` et `desktop` sont sélectionnées à la construction,
pas dans un assistant d'installation interactif. `minimal` n'inclut pas de
bureau ; `lite` utilise XFCE et `desktop` KDE Plasma. Les profils exacts se
trouvent dans `debian-live/config/package-lists/` et `scripts/build-iso.sh`.
Il faut construire puis tester chaque image ; leur présence ne prouve pas que
l'installateur ou tous les périphériques fonctionnent.

## Commandes d'inspection

Sur une image reconstruite contenant `plain-pkg` :

```sh
plain-pkg search vlc
plain-pkg info vlc
plain-pkg depends vlc
plain-pkg plan vlc
plain-pkg updates
plain-pkg history
```

Ces commandes ne modifient pas les paquets ni les sources et n'actualisent pas
les catalogues. `plan` est une simulation ; les dépendances et versions peuvent
changer avant l'installation. `history` ne lit que le journal APT courant, s'il
est accessible, pas les journaux archivés. Les informations de dépôt indiquent
une origine configurée, pas une garantie de provenance ou d'éditeur. Pour les
transactions, utiliser APT ou Plain Store, examiner leurs propositions et
confirmer explicitement. Ne pas désactiver la vérification des signatures.

## Limites et sécurité

Le choix interactif de composants à l'installation, un assistant de configuration
avancée, la gestion graphique du noyau et les profils de performances appliqués ne
sont pas fournis ici. `config/performance.toml` décrit des intentions, pas un
optimiseur actif. Ne pas modifier noyau, paramètres de démarrage ou services sans
sauvegarde et procédure de restauration testée. Les paquets et la configuration
peuvent différer d'une image à l'autre. Les réglages matériels et performances
doivent être validés dans une VM puis sur le matériel ciblé.
