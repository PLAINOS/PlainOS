# Créer des jeux avec PlainOS

PlainOS propose le format texte `.pgame` : un seul fichier contient les métadonnées,
le HTML et le JavaScript du jeu. L'approche est volontairement légère et adaptée
aux débutants ; le canevas HTML permet de commencer sans installer un moteur 3D.

```bash
plain-game new aventure.pgame
plain-game run aventure.pgame
plain-game export aventure.pgame --output aventure.html
```

L'utilisateur peut modifier le fichier avec Plain Files, Plain Text Editor (à
venir) ou Plain Terminal (`nano aventure.pgame`). `run` ouvre le jeu dans le
navigateur installé. Le fichier est portable et peut être partagé. Le format
actuel cible les jeux 2D simples ; il ne remplace pas Godot/Unity pour les projets
3D complexes.
