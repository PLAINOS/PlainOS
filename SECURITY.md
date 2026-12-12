# Sécurité — version de développement

Plain Store n'est pas encore qualifié pour une publication système de production.
Aucun audit indépendant n'est revendiqué.

- Aucun helper root maison, mot de passe enregistré ou règle Polkit permissive.
- Authentification des dépôts APT conservée ; transactions ONLY_TRUSTED.
- Résolution et confirmation distinctes ; jeton temporaire lié au plan interne.
- Contrôle des références et de leurs formats ; aucun shell intermédiaire.
- Vérification GPG des dépôts Flatpak, refus d'ajouter des dépôts implicitement.
- Captures distantes désactivées par défaut ; aucun faux statut d'éditeur vérifié.
- Journal atomique privé, sans télémétrie.
- Pas de restauration universelle promise pour les modifications dpkg.

Les tests destructifs restent séparés des tests par défaut. Seul le cycle du paquet
`hello`, après consentement, a été effectué dans l'environnement isolé de travail.
Ne pas l'exécuter sur un poste utilisateur sans accord.

Voir les limitations précises, notamment la non-atomicité aperçu/exécution APT,
dans `apps/plain-store/README.md`. Avant une publication : auditer les permissions,
les interruptions réseau, les conflits de verrous, les scripts mainteneurs et le
comportement des agents Polkit sous Plasma.

## Signaler une faille

**Ne publie pas une faille dans une issue publique.**

1. Utilise le signalement privé de GitHub : onglet **Security** du dépôt → **Report a vulnerability**.
2. Décris le problème, les étapes pour le reproduire, la version concernée (fichier `VERSION`) et son impact.
3. N'ajoute aucun mot de passe, clé ou donnée personnelle.

> **À activer par le propriétaire du dépôt :** *Settings → Code security → Private vulnerability reporting.*
> Tant que ce n'est pas fait, le bouton n'existe pas ; dans ce cas, ouvre une issue **sans détail technique**
> pour demander un canal privé.

Il n'existe pas encore de délai de réponse garanti ni de service d'assistance : le projet est en développement.

## Publications

Chaque Release d'ISO fournit un fichier `SHA256SUMS`. Il permet de détecter un téléchargement corrompu, **pas**
de prouver l'origine du fichier : les publications ne sont pas encore signées.
