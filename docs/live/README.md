# Essayer PlainOS en mode Live

L'ISO démarre un système temporaire depuis la clé USB ou le lecteur virtuel. Le
mode Live sert à tester le démarrage, l'affichage, le réseau, le son, le clavier,
la souris et les applications sans installer PlainOS ni modifier le disque.
Les changements de session Live ne sont pas conservés après redémarrage, sauf si
une persistance Live est explicitement configurée.

Le menu de démarrage Debian Live fournit l'entrée Live et l'entrée d'installation
Debian (`--debian-installer live`). Choisir l'installation seulement après les
essais ; l'installateur peut modifier le disque sélectionné.

## Construire les images

La construction est volontairement native sur Debian 13 Trixie, avec `live-build`
installé. Cela évite de prétendre qu'un cross-build ARM a été testé.

```bash
sudo apt update
sudo apt install live-build debootstrap xorriso squashfs-tools \
  debian-archive-keyring git ca-certificates
sudo scripts/build-iso.sh --confirm-build desktop amd64
```

Pour ARM64, lancer la même commande sur un hôte Debian 13 ARM64 :

```bash
sudo scripts/build-iso.sh --confirm-build desktop arm64
```

Images et sommes SHA-256 : `artifacts/desktop/amd64/` et
`artifacts/desktop/arm64/`. Le profil `minimal` retire le bureau et permet une
image de secours plus petite. Les deux architectures sont des images distinctes.

## VirtualBox

Sur un PC Intel/AMD 64 bits, créer une VM Linux 64 bits, allouer au moins 2 cœurs,
4 Go de RAM (2 Go pour le profil minimal), 25 Go de disque virtuel, activer EFI si
nécessaire, puis monter l'ISO `amd64` dans le lecteur optique et démarrer. Choisir
« Try/Live » et tester avant d'ouvrir l'installateur. VirtualBox sur hôte x86-64
n'émule pas un invité ARM64 ; l'ISO ARM64 demande une machine/émulateur ARM64
compatible.

## Limites de validation

La présence des scripts et configurations ne prouve pas qu'une ISO a été construite.
Une image n'est publiable qu'après construction réussie, contrôle des sommes,
démarrage en VM et vérification de l'installateur. Les pilotes graphiques,
Wi-Fi et firmware dépendent du matériel ; un ancien PC peut nécessiter le profil
minimal et une carte graphique prise en charge par le pilote libre.

## Méthode la plus simple (sans installer Debian)

```bash
scripts/build-in-docker.sh desktop      # nécessite seulement Docker (~25 Go libres, 30-60 min)
scripts/test-vm.sh                      # test auto : démarre l'ISO en CD virtuel, vérifie PLAINOS_DEBIAN_BOOT_OK
scripts/test-vm.sh artifacts/desktop/amd64/PlainOS-Desktop-AMD64.iso --gui   # voir le bureau
```

Sans machine locale : GitHub → Actions → « Build PlainOS ISO » → Run workflow.
L'ISO validée (boot QEMU) est téléchargeable dans les « Artifacts » du run.
Dans VirtualBox : Nouvelle VM → Linux/Debian 64 bits → 4 Go RAM → monter l'ISO dans
le lecteur optique → démarrer. Aucune clé USB n'est nécessaire.

## Écran bleu ou démarrage bloqué dans VirtualBox

L'écran bleu peut être celui de l'installateur Debian : il ne permet pas à lui
seul de déterminer la cause du blocage. Éteindre la VM, vérifier l'empreinte
SHA-256 de l'ISO et utiliser VirtualBox à jour, Debian 64 bits, 4 Go de RAM,
2 processeurs, VMSVGA, 128 Mo de mémoire vidéo et accélération 3D désactivée.
Démarrer d'abord l'entrée **Live** plutôt que l'installateur. Tester aussi avec
un disque virtuel vierge, sans toucher aux données existantes.

Si le problème persiste, noter l'entrée choisie, la version et l'empreinte de
l'ISO, la version de VirtualBox et le dernier message visible. Pour un blocage
pendant l'installation, essayer Alt+F4 dans la VM pour consulter les journaux
de l'installateur, puis Alt+F1 pour revenir. Envoyer également le fichier
`VBox.log` de la VM. Ne pas partager de données personnelles présentes dans les
journaux sans les vérifier au préalable.

Les corrections de ce dépôt ne modifient pas une ISO déjà téléchargée : il faut
construire ou télécharger une nouvelle image contenant ces changements. Pour
reconstruire après une précédente construction, supprimer uniquement le dossier
`build/live-desktop-amd64` généré, puis relancer la construction. Les paquets
Debian sont récupérés à la construction ; aucune mise à jour n'est appliquée à
une VM ou à une installation existante automatiquement.

## Applications facultatives

Dans une image desktop reconstruite contenant `plain-apps` :

```bash
plain-apps list
plain-apps preview vlc obs kdeconnect
plain-apps install vlc obs kdeconnect
```

La simulation ne modifie rien. L'installation exige une confirmation interactive,
les droits administrateur et la confirmation APT ; elle refuse les opérations
nécessitant la suppression de paquets. APT utilise les sources déjà configurées :
leur confiance, la disponibilité des paquets et l'espace disque doivent être
vérifiés. `obs` correspond au paquet Debian `obs-studio`. Aucune mise à jour
GitHub n'est effectuée.

## Consulter les nouveautés GitHub

Dans une nouvelle image desktop, `plain-update-check` consulte la dernière release
publique du dépôt officiel et affiche ses notes, en lecture seule. L'entrée de menu
« Vérifier les releases PlainOS » ouvre la même vérification avec KDE. Un timer
systemd utilisateur vérifie environ une fois par jour pendant une session active ;
cette requête réseau contacte GitHub. Pour le désactiver pour son utilisateur :
`systemctl --user mask --now plain-update-check.timer` ; pour le réactiver :
`systemctl --user unmask plain-update-check.timer` puis
`systemctl --user enable --now plain-update-check.timer`.

Une notification n'est envisagée que si une provenance installée fiable est
présente dans `/usr/share/plainos/release-tag` et si les deux tags sont de forme
`vX.Y.Z` stable. Ce dépôt ne produit pas encore ce fichier de provenance : les tags
actuels `iso-...` et les versions de développement ne sont pas comparables ;
l'outil l'indique sans prétendre qu'une mise à jour est disponible. Les notes sont
fournies par GitHub et ne sont pas des artefacts signés. Aucun téléchargement,
installation, sauvegarde ni restauration n'est effectué : l'installation reste
indisponible tant qu'une chaîne de signature et de restauration fiable n'est pas
validée. Les mises à jour Debian restent distinctes, via APT ou Discover.

## Diagnostic et logiciels de jeu facultatifs

`plain-system status`, `hardware`, `usb`, `services`, `updates` et `firewall`
affichent des informations en lecture seule, sans activer de service ni modifier
le réseau ou le pare-feu. L'état du service nftables ne prouve pas que ses règles
sont suffisantes. Les listes de mises à jour sont celles déjà présentes localement.
Les diagnostics matériels peuvent révéler des identifiants : relire avant partage.

`plain-apps preview lutris mangohud gamemode` permet de simuler leur installation ;
`plain-apps install` avec les mêmes noms demande une confirmation avant APT.
La disponibilité des paquets dépend des dépôts Debian configurés. Steam, Proton,
Heroic et la configuration des manettes ne sont pas installés par cette commande.
