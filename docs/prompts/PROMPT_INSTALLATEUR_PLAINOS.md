# MISSION : Création de l'installateur graphique officiel de PlainOS + refonte complète de l'identité visuelle

Tu travailles directement sur le dépôt GitHub de **PlainOS**.

Je vais te fournir une image représentant le design souhaité de l'installateur graphique. Cette image est ta référence visuelle principale. Tu dois reproduire fidèlement son apparence et son organisation, tout en développant un véritable installateur fonctionnel.

L'objectif est de donner à PlainOS une identité visuelle professionnelle, cohérente et reconnaissable, comparable aux grandes distributions Linux comme CachyOS.

## 1. Identité visuelle PlainOS

Utilise le logo PlainOS fourni comme logo officiel unique du système.

Respecte impérativement :
- La forme exacte du symbole.
- Les proportions du logo.
- La typographie PlainOS.
- Les versions noire et blanche du logo.
- La transparence des fichiers PNG.
- L'identité minimaliste et élégante.

Palette graphique :
- Noir profond : #080808
- Blanc cassé : #F5F3EE
- Gris anthracite : #191919
- Gris secondaire : #777777
- Bordures discrètes et effets lumineux très subtils.

Ne transforme pas le logo et ne crée pas une nouvelle identité concurrente.

## 2. Installateur graphique

Développe un véritable installateur graphique PlainOS. Inspire-toi directement de l'image fournie.

L'interface doit comporter une barre latérale gauche présentant les différentes étapes et une zone centrale affichant le contenu de chaque étape.

Étapes obligatoires :
1. Bienvenue
2. Langue
3. Configuration du clavier
4. Connexion Internet
5. Sélection du disque
6. Partitionnement
7. Création du compte utilisateur
8. Configuration du fuseau horaire
9. Récapitulatif des opérations
10. Installation du système
11. Installation du chargeur de démarrage
12. Finalisation et redémarrage

Chaque étape doit être réellement fonctionnelle.

## 3. Fonctionnalités réelles

L'installateur doit être capable de :
- Détecter les disques disponibles.
- Afficher leurs capacités et partitions.
- Proposer une installation automatique sur un disque sélectionné.
- Permettre un partitionnement manuel si techniquement pris en charge.
- Préparer les partitions nécessaires.
- Installer réellement PlainOS.
- Configurer le système installé.
- Créer le compte utilisateur.
- Configurer le réseau si nécessaire.
- Installer et configurer GRUB selon l'architecture du système.
- Installer les composants nécessaires au démarrage.
- Afficher une progression réelle de l'installation.
- Afficher les erreurs clairement.
- Proposer de redémarrer à la fin.

IMPORTANT : aucune opération destructive ne doit commencer sans confirmation explicite de l'utilisateur.

Ne simule jamais une installation réussie si une commande a échoué.

## 4. Technologie

Commence par analyser l'architecture actuelle de PlainOS.

Vérifie :
- La distribution de base.
- Le système de paquets.
- Le fonctionnement de l'ISO Live.
- Le système de démarrage.
- Les scripts d'installation existants.
- La gestion des partitions.
- Les dépendances disponibles.

Privilégie Calamares si l'architecture de PlainOS le permet.

Sinon, choisis une solution réellement compatible avec le système.

L'interface peut utiliser Qt6 ou une technologie adaptée à la solution retenue.

Ne remplace pas inutilement les composants existants.

## 5. Remplacement global des logos

C'est une priorité absolue.

Je veux que TOUS les logos de PlainOS soient remplacés par le nouveau logo officiel fourni.

Effectue un audit complet du dépôt pour identifier chaque ancien logo, ancienne icône et ancienne représentation graphique de PlainOS.

Vérifie notamment :
- Logo du démarrage.
- Écran GRUB.
- Écran de démarrage Plymouth.
- Écran de connexion.
- Gestionnaire de sessions.
- Bureau.
- Menu des applications.
- Icônes système.
- Icône des paramètres.
- Icône du gestionnaire de fichiers.
- Icône du terminal.
- Icône du système.
- Écran de bienvenue.
- Installateur graphique.
- Icône de l'ISO.
- Icône des fichiers et applications PlainOS.
- Documentation.
- README.
- Bannières et visuels du projet.

Tous les anciens logos spécifiques à PlainOS doivent disparaître au profit du nouveau logo.

Conserve les logos des logiciels tiers et les marques de leurs éditeurs lorsqu'ils ne représentent pas PlainOS.

## 6. Organisation des assets

Crée une organisation propre pour les ressources graphiques :

branding/
  logo/
    plainos-logo.svg
    plainos-logo-black.png
    plainos-logo-white.png
    plainos-icon.png
    plainos-icon.svg
  boot/
  installer/
  desktop/
  plymouth/

Adapte cette organisation aux conventions réelles du projet.

Génère les différentes tailles nécessaires à partir du logo original, sans déformation.

Ne remplace pas un logo vectoriel par une image basse résolution.

## 7. Design de l'installateur

Reproduis le style de l'image de référence :
- Barre latérale noire.
- Logo PlainOS en haut à gauche.
- Étapes avec icônes et indicateurs de progression.
- Grande zone centrale sombre.
- Logo PlainOS au centre de l'écran d'accueil.
- Boutons élégants.
- Bouton Quitter.
- Bouton Suivant.
- Bouton Précédent.
- Animations discrètes.
- Transitions fluides.
- Interface française et anglaise.

L'installateur doit être adapté aux résolutions 1366x768, 1920x1080 et aux autres tailles d'écran courantes.

## 8. Intégration dans l'ISO Live

L'installateur doit être intégré directement dans l'ISO Live de PlainOS.

Après démarrage sur la clé USB :
- L'utilisateur arrive sur l'environnement Live.
- Il peut découvrir PlainOS.
- Il trouve un raccourci Installer PlainOS.
- Il peut lancer l'installateur graphique.
- L'installateur détecte correctement l'environnement.
- L'installation fonctionne sur une machine physique et dans une machine virtuelle compatible.

Vérifie les dépendances nécessaires et leur présence dans l'ISO.

## 9. Sécurité et fiabilité

Attention particulière aux opérations sur les disques.

- Ne jamais sélectionner un disque arbitrairement.
- Afficher clairement le disque qui sera modifié.
- Demander une confirmation avant toute suppression ou modification.
- Vérifier les points de montage.
- Gérer les erreurs.
- Éviter les installations incomplètes.
- Prévoir une journalisation des opérations.
- Vérifier la présence des composants indispensables avant de commencer.

Ne lance jamais de commandes destructives pendant les tests.

## 10. Tests et validation

Ajoute des tests pour vérifier :
- Le lancement de l'installateur.
- La navigation entre les étapes.
- La détection des disques.
- La validation des informations utilisateur.
- La gestion des erreurs.
- La progression de l'installation.
- La configuration du démarrage.
- La présence des nouveaux logos.
- La cohérence graphique.
- L'intégration dans l'ISO.

Teste la génération de l'ISO.

Si possible, effectue un test de démarrage dans QEMU sans toucher aux disques réels.

Ne déclare pas une fonctionnalité terminée si elle n'a pas été vérifiée.

## 11. Documentation

Mets à jour :
- README.md
- INSTALL.md
- ROADMAP.md
- docs/SYSTEM-COMPONENTS.md

Ajoute une documentation consacrée à l'installateur graphique :
docs/INSTALLER.md

Explique son fonctionnement, ses dépendances et la procédure de dépannage.

## 12. Règles importantes

- Travaille directement dans le dépôt existant.
- Ne recrée pas PlainOS depuis zéro.
- Ne supprime aucune fonctionnalité existante.
- Ne casse pas les workflows GitHub Actions.
- Ne modifie pas inutilement le noyau.
- Ne remplace pas les composants fonctionnels sans raison.
- Ne laisse pas de boutons fictifs.
- Ne laisse pas de pages vides.
- Ne simule pas les opérations système.
- Ne prétends jamais qu'une installation fonctionne sans l'avoir testée.

Procède progressivement, avec des modifications propres et documentées.

## Objectif final

Je veux obtenir une véritable distribution PlainOS avec :
1. Une identité visuelle entièrement harmonisée autour du nouveau logo.
2. Un installateur graphique professionnel inspiré de CachyOS.
3. Une installation réellement fonctionnelle.
4. Un environnement Live capable de lancer cet installateur.
5. Une ISO qui démarre et permet d'installer PlainOS.

À la fin, fournis un rapport indiquant :
- Les fichiers créés.
- Les fichiers modifiés.
- Les anciens logos remplacés.
- Les fonctionnalités réellement opérationnelles.
- Les tests réussis.
- Les problèmes encore présents.
- Les étapes nécessaires pour générer la nouvelle ISO.

Ne t'arrête pas à une maquette graphique : je veux un véritable installateur intégré à PlainOS.
