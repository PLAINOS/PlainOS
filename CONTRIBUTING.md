# Contribuer à PlainOS

Merci de vouloir aider. La stabilité et la sécurité passent avant les nouvelles fonctionnalités
(voir [ROADMAP.md](ROADMAP.md)).

## Signaler un problème

Ouvre une [issue](https://github.com/PLAINOS/PlainOS/issues) avec :
- la version (fichier [`VERSION`](VERSION)) et le nom de la Release de l'ISO ;
- l'environnement : VirtualBox (réglages), QEMU ou PC réel (modèle) ;
- ce que tu attendais, ce qui se passe, et une capture d'écran ;
- pour un démarrage qui échoue : le dernier message visible à l'écran.

**Failles de sécurité :** ne les publie pas dans une issue. Suis [SECURITY.md](SECURITY.md).

## Proposer un changement

1. Fais un fork, puis crée une branche par sujet (`fix/ecran-connexion`).
2. Garde le changement petit et ciblé. Ne mélange pas correctif et refonte.
3. Lance les tests avant d'envoyer :
   ```bash
   python3 -m unittest discover -s tests/integration -v
   ```
   Certains tests demandent PyQt6 ou Qt 6 ; l'intégration continue exécute le sous-ensemble sans interface
   (voir `.github/workflows/validate-cli.yml`).
4. Si tu touches à l'ISO (`debian-live/`, `scripts/build-iso.sh`, paquets), construis-la et démarre-la :
   l'action **Validate Desktop ISO (no release)** le fait sur les pull requests.
5. Ouvre une pull request en expliquant le **pourquoi**, ce qui a été testé, et ce qui ne l'a pas été.

## Règles du projet

- **Ne pas affirmer ce qui n'est pas testé.** « Prévu » et « fonctionne » sont deux choses distinctes dans la documentation.
- Aucun mot de passe, clé ou donnée personnelle dans le dépôt, les issues ou les journaux joints.
- Pas de règle Polkit permissive, pas de commande lancée en administrateur sans confirmation visible.
- Les fichiers de script doivent rester exécutables (`git update-index --chmod=+x`) ; le workflow les restaure en dernier recours.
- Textes visibles par l'utilisateur en français ; commentaires de code en français ou en anglais.
- Une version dans `VERSION` : modifie aussi `CHANGELOG.md` et `debian-live/auto/config` (`--image-name`).
  `tests/integration/test_version_consistency.py` vérifie cette cohérence.

## Où est quoi

| Dossier | Contenu |
|---|---|
| `debian-live/` | Configuration `live-build` de l'ISO (paquets, hooks, fichiers inclus) |
| `scripts/` | Construction, tests, outils système (`scripts/system/`) |
| `desktop/` | Thème Plasma, écran de connexion, fonds, icônes |
| `apps/` | Plain Store et Plain Shell |
| `tests/integration/` | Tests automatiques |
| `docs/` | Documentation |
