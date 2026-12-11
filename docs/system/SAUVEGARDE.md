# Plain Backup — sauvegarde et récupération

`plain-backup` est un outil en ligne de commande inclus à la construction des
variantes PlainOS. Il sauvegarde uniquement les chemins explicitement sélectionnés.
Il ne sauvegarde rien automatiquement et ne restaure jamais directement au chemin
d'origine. Testé sur des fichiers temporaires ; une restauration réelle et une
ISO construite restent à valider avant de s'y fier pour des données importantes.

## Choisir un disque et sauvegarder

Monter d'abord un disque externe de confiance dans le gestionnaire de fichiers,
puis remplacer les chemins ci-dessous par ceux affichés sur votre ordinateur :

```bash
plain-backup create --output /media/UTILISATEUR/DISQUE/plainos.zip "$HOME/Documents" "$HOME/Images"
plain-backup verify /media/UTILISATEUR/DISQUE/plainos.zip
```

Pour inclure des configurations système, ajouter **individuellement** des fichiers
ou dossiers lisibles de `/etc`, par exemple `/etc/NetworkManager/system-connections`
uniquement si l'utilisateur dispose des droits de lecture. Certaines configurations
contiennent des mots de passe. Ne pas utiliser sudo sans comprendre que l'archive
pourrait alors contenir des secrets système. L'archive et sa liste de chemins sont
**en clair et non chiffrées** : protéger physiquement le disque, utiliser un support
chiffré et ne pas envoyer l'archive à des tiers. Vérifier l'espace libre disponible.

L'archive ne doit pas déjà exister ni se trouver dans un dossier source. Les liens
symboliques et fichiers spéciaux sont refusés : sélectionner d'autres sources ou
sauvegarder ces éléments avec un outil adapté. Les fichiers cachés ordinaires sont
inclus, mais pas les dossiers vides. Les permissions, propriétaires, ACL, attributs
étendus et liens ne sont pas préservés ; cet outil n'est donc pas une image système
complète. Fermer les applications qui modifient les données : il n'y a pas de
snapshot atomique. Il n'installe pas de chargeur d'amorçage ni de système.

## Vérifier et restaurer sans écraser

```bash
plain-backup verify /media/UTILISATEUR/DISQUE/plainos.zip
plain-backup restore /media/UTILISATEUR/DISQUE/plainos.zip --to "$HOME/restauration-plainos"
```

Le dossier de destination ne doit pas exister et son dossier parent doit exister.
La vérification précède la création du dossier ; les fichiers sont ensuite placés
sous `0/`, `1/`, etc., dans l'ordre des sources choisies. Examiner le résultat
avant de recopier manuellement les fichiers nécessaires. Si l'extraction échoue,
le dossier partiel est conservé : l'examiner et le supprimer manuellement si voulu.
L'intégrité SHA-256 détecte les altérations accidentelles, mais **ne prouve pas
l'origine** : une personne qui modifie l'archive peut aussi modifier le manifeste.
N'utiliser que des archives de confiance et vérifier leur taille avant extraction.

Pour récupérer après une panne, démarrer une image Live vérifiée, monter le disque
de sauvegarde et un disque de destination, utiliser ces commandes puis copier les
fichiers récupérés après vérification. Cette procédure n'est pas une restauration
complète du système ni une annulation automatique d'une mise à jour. Conserver
plusieurs copies et tester régulièrement leur restauration sur un support séparé.
