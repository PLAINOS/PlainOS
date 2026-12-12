# Installer et tester Plain Store

Prérequis : Debian 13 Trixie amd64, session graphique Qt/KDE compatible et bus
D-Bus système. Pour l'authentification graphique : agent Polkit actif, généralement
`polkit-kde-agent-1` sous Plasma.

## À partir du paquet construit

Examiner d'abord le paquet et son empreinte :

```bash
(cd artifacts && sha256sum -c plain-store.SHA256SUMS)
dpkg-deb --info artifacts/plain-store_0.3.0-1_amd64.deb
sudo apt install ./artifacts/plain-store_0.3.0-1_amd64.deb
plain-store --language fr
```

La commande d'installation nécessite votre autorisation. Ne lancez pas
l'application avec sudo. APT gère les dépendances du DEB ; l'entrée Applications
est fournie par le paquet. L'épinglage au Dock n'est jamais automatique.

Le paquet est une version de développement, sans signature de publication
PlainOS. Une empreinte n'est pas une certification de l'éditeur.

## Compiler

Lire puis, si souhaité, autoriser `scripts/install-dependencies.sh --confirm` avec
sudo. Ensuite : `scripts/build-store.sh`, `scripts/test-store.sh`,
`scripts/package-store.sh`.

## Préparer l'intégration ISO, sans installation de l'hôte

`scripts/integrate-store-iso.sh` copie le DEB construit dans les entrées Live Build.
Il ne partitionne rien et ne construit aucune image. La construction/installation
complète de la distribution Debian reste à valider dans une VM jetable.

## En cas d'échec d'une transaction

Consulter l'erreur réelle et l'historique. Ne pas tuer dpkg ni effacer ses verrous.
Après vérification et sauvegarde, une réparation administrateur peut être
nécessaire (`sudo dpkg --configure -a`, puis éventuellement `sudo apt --fix-broken
install`). Ces commandes ne sont **jamais lancées automatiquement** par la boutique.
