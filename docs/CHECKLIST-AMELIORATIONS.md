# PlainOS — état des lieux de la checklist

État basé sur les sources du dépôt, non sur une ISO vérifiée. Présence de code ou
de paquets ne signifie pas que la fonctionnalité est installée ou fonctionne.
L'archive associée contient les sources, pas une ISO ni un système installable.

Légende : **existant** = code, ressource ou paquet déclaré ; **à configurer** =
intégration/paramétrage requis ; **à développer** = manque ou reste incomplet ;
**à tester** = aucune validation complète dans cette livraison.

| Domaine | Existant dans les sources | À configurer / développer / tester |
|---|---|---|
| Terminal | Konsole déclaré pour desktop ; APT, dpkg et bash dans la base. | Fastfetch, btop, ncdu, micro, zoxide, fzf, eza, bat, ripgrep, tldr, tmux et htop sont déclarés pour la prochaine image desktop. Leur installation effective, les noms de commandes Debian (notamment batcat pour bat) et les intégrations shell restent à tester ; aucune activation shell automatique. |
| KDE | Ressources PlainOS, couleurs claires/sombres, fonds, icônes, disposition Plasma et paquets de widgets. | Intégration effective, curseurs, fonds dynamiques, flou, animations, dock, écran de démarrage et connexion personnalisés à configurer/compléter et tester en session réelle. |
| Système | NetworkManager, nftables et fwupd déclarés ; scripts de diagnostic et de pilotes ; Discover pour desktop. | Interfaces de pilotes, services et pare-feu ; nettoyage sûr, démarrage, réparation, sauvegarde/restauration et USB de récupération à concevoir ou intégrer. Tester réseau, USB et matériel. |
| Applications | Firefox ESR et Dolphin déclarés ; Discover. | Évaluer disponibilité, licence et installation facultative de VLC, GIMP, Krita, Kdenlive, OBS, LibreOffice, Thunderbird, KeePassXC, Filelight et KDE Connect ; tester chacune. |
| Plain Store | Code Qt : recherche, catégories, métadonnées de captures, opérations APT/Flatpak, historique et contrôles de sources ; voir `apps/plain-store/README.md`. | Tester sur ISO ; captures distantes désactivées par défaut. Notes/avis réels et mises à jour automatiques ne sont pas démontrés. La désinstallation ne garantit pas l'effacement de toutes les données personnelles. |
| Inspiration Arch | Profils ISO minimal/lite/desktop ; documentation ; APT conservé. | Choix interactif des composants, assistant, profils de performance réellement appliqués et configuration avancée du noyau à développer ou vérifier. Aucun remplacement par Pacman. |
| Gaming | Script de lancement et liste de jeux facultatifs ; intégration non garantie. | Steam/Proton, Lutris, Heroic, MangoHud, GameMode, manettes et profils à intégrer après choix utilisateur et tests de sources/compatibilité. |
| Sécurité | APT authentifié, nftables déclaré, mécanismes de confirmation du Store et verrouillage de compte root live. | Tester pare-feu, sécurité réelle du verrouillage de session, intégrité, permissions, sauvegarde et restauration après incident. Les fichiers de configuration ne constituent pas à eux seuls une garantie. |
| Identité | Logo, thèmes, ressources, assistant et plusieurs composants dans le dépôt. | Vérifier leur intégration effective dans l'ISO ; finaliser centre de contrôle, diagnostic, mises à jour, terminal et écrans personnalisés. |
| Github | Dépôt de sources et workflow de construction ISO ; aucun système complet de mise à jour GitHub installé n'est établi. | Voir politique ci-dessous. |
| Validation | Tests automatisés présents ; tests statiques de configuration live ajoutés. | Construire l'ISO et tester démarrage, installateur avec disque virtuel, bureau, réseau/Wi-Fi, son, pilotes, APT, Store, sauvegardes, performances et récupération. Tests matériels requis. |

## Mises à jour : séparation indispensable

**APT** gère les paquets Debian depuis les dépôts configurés et signés. Les mises
à jour **GitHub** concernent les sources ou les versions publiées de PlainOS ; un
nouveau commit ne signifie pas qu'un paquet système prêt à installer existe.

À développer avant toute installation depuis GitHub : identification fiable de la
version installée, consultation manuelle/planifiée des releases et changements,
distinction entre commit et release, provenance authentifiée, artefacts de release
signés avec clé de confiance, vérification cryptographique (une somme téléchargée
du même endroit ne prouve pas l'origine), résolution des dépendances, aperçu et
consentement explicite, progression et erreurs, sauvegarde des configurations et
stratégie de retour arrière testée. Ne pas exécuter de code depuis un commit ou
écraser les données utilisateur. Sans mécanisme de publication signé et de retour
arrière éprouvé, le bouton « Installer » doit rester indisponible. Classer les
fonctionnalités, corrections et avis de sécurité sur la base de notes de version
fiables, sans déductions automatiques présentées comme des certitudes.

## Dépannage VirtualBox

L'installation exige un disque dur **virtuel** attaché à la VM, en plus de l'ISO
sur un lecteur optique. Une image ISO ne tient pas lieu de disque d'installation.
Ne pas sélectionner ni effacer un disque contenant des données à conserver.
Voir `docs/live/README.md`. Les modifications des sources ne réparent pas une ISO
déjà téléchargée : il faut une nouvelle construction et des tests en VM.
