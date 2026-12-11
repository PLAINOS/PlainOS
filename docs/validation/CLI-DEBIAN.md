# Validation des outils en cours

La validation automatisée locale est effectuée sur Debian 12, pas Debian 13.
Les tests d'intégration utilisent des commandes APT fictives pour éviter toute
modification de l'hôte. La consultation réelle de la dernière release GitHub a
répondu ; elle ne télécharge ni n'installe d'artefacts. `plain-pkg` a pu inspecter
et simuler l'installation de `bash` avec les listes APT locales. La simulation VLC
n'a pas pu être effectuée : le catalogue local de cet environnement ne contient
pas le paquet. Aucun paquet n'a été installé sur l'hôte.

Le workflow `.github/workflows/validate-cli.yml` prévoit une exécution sur Debian
13 Trixie : tests isolés puis vraies simulations APT, sans transaction. Son
existence ne prouve pas son succès : consulter les résultats GitHub Actions avant
de considérer ces points validés. Le workflow ne teste pas une installation réelle,
les privilèges interactifs, le bureau KDE ni l'ISO.

Les tests VirtualBox, matériel réel, mise à jour signée, sauvegarde et restauration
restent nécessaires. La récupération et l'installation automatisée GitHub ne sont
pas implémentées ; ne pas publier ces fonctions comme terminées. Ne pas confondre
les mises à jour des paquets APT avec les releases GitHub.

Le workflow `Validate Desktop ISO (no release)` construit également l'ISO sur
une pull request, vérifie son empreinte et tente un démarrage Live QEMU. En cas de
succès, l'image de test est disponible temporairement comme artefact Actions ;
aucune release n'est créée. Le marqueur série confirme seulement le démarrage
Live jusqu'au service de validation, pas l'affichage du bureau ni l'installation.
Les résultats doivent être consultés sur l'exécution correspondante.
