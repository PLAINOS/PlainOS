# Plain Shell : modèle de sécurité

Statut : état de l'étape 2 (interface QML) sur la branche `dev/plainos-next-generation`.

## Périmètre

Le Plain Shell est un composant de session Qt 6.8 / QML qui tourne **à côté de
KDE Plasma** (voir `ARCHITECTURE.md`). Il ne remplace pas KWin.

## Verrou d'écran (fail-closed)

- `ScreenLock` refuse tout déverrouillage tant qu'aucun authentificateur réel
  n'est branché. L'implémentation par défaut, `UnavailableAuthenticator`,
  renvoie toujours « indisponible ».
- Un authentificateur réel (PAM ou `ext-session-lock`) reste à écrire. Tant
  qu'il n'existe pas, le verrou ne peut pas être levé par l'interface.
- Après 5 échecs, verrouillage temporaire de 30 secondes.
- Le mot de passe n'est ni stocké ni journalisé. Le tampon d'octets est effacé
  après chaque vérification.
- Le QML ne lève jamais le verrou seul : seul `screenLock.tryUnlock()` le peut.
  Échap est ignoré, et les clics sont bloqués par une zone de capture.
- Limite connue : cette zone de capture n'est pas un verrou de session réel
  (pas de `ext-session-lock`). Le verrou n'est donc pas une garantie
  cryptographique avant l'étape PAM.

## Lancement des applications

- Le champ `Exec=` des fichiers `.desktop` est découpé en argv et lancé
  **sans shell**. Les codes de champ (`%f`, `%U`, …) sont retirés.
- Les entrées sont lues depuis les répertoires XDG standard. Aucun fichier
  n'est exécuté à la lecture.

## Notifications

- Les notifications sont **non fiables** : le balisage est retiré, les
  longueurs sont plafonnées, les actions ne sont pas exposées.
- Capacité annoncée au bus : corps uniquement.

## Hors périmètre actuel

- Pas de réseau : le splash et l'assistant n'en font aucun usage.
- Pas d'élévation de privilèges : le shell tourne sous l'utilisateur
  courant, jamais sous root.
- Aucun dépôt tiers ni logiciel de jeu ou d'IA installé automatiquement.
