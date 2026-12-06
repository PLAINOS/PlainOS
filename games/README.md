# Plain Game — jeux dans un seul fichier

PlainOS prévoit un format de jeu autonome `.pgame`. Un fichier est un document JSON
qui contient le titre, la version et le code HTML/JavaScript du jeu. Le runtime
utilise Canvas/Web APIs du navigateur déjà installé : aucun moteur lourd n'est
installé en arrière-plan.

## Utilisation

```bash
plain-game new mon-jeu.pgame
plain-game run mon-jeu.pgame
plain-game export mon-jeu.pgame --output mon-jeu.html
```

Le fichier est éditable dans n'importe quel éditeur de texte. `run` ouvre une copie
temporaire locale dans le navigateur par défaut ; `export` produit un HTML autonome.
Le runtime ne lance pas de commandes shell contenues dans le jeu. Les jeux sont
exécutés dans le bac à sable du navigateur. Les jeux téléchargés doivent être
examinés avant ouverture.

Voir `examples/hello-world.pgame`.
