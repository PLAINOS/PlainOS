# Profils de performances PlainOS

`plain-performance` est préparé pour la variante desktop et utilise le service
Debian `power-profiles-daemon` et `powerprofilesctl`. Il ne modifie pas directement
les réglages du noyau, ne force pas l'overclocking et ne désactive aucun service.

```bash
plain-performance list
plain-performance status
plain-performance apply balanced
plain-performance apply economy
plain-performance apply performance
plain-performance apply gaming
```

`list` interroge les profils réellement offerts par le service. `apply` refuse un
profil absent et demande le changement à `powerprofilesctl` : une autorisation
Polkit peut être nécessaire. Certaines machines n'offrent pas tous les profils ;
les pilotes, le matériel, le mode batterie et les limites thermiques prévalent.
Le profil **gaming** est un raccourci explicite vers le profil énergétique
`performance`, il n'active pas GameMode, Steam, Proton ou des réglages GPU. Il
n'est jamais appliqué automatiquement au lancement d'un jeu.

`status` affiche le profil actif, un échantillon CPU, la RAM utilisée hors mémoire
encore disponible, les températures hwmon accessibles et, uniquement pour les
pilotes qui exposent `gpu_busy_percent`, l'utilisation GPU. Il indique lorsqu'une
mesure manque plutôt que de l'inventer. Les sondes ne sont pas nécessairement des
sondes CPU ou GPU ; leurs noms sont fournis par le noyau. Pour une surveillance
continue, KDE System Monitor est également prévu dans l'image desktop.

Les tests automatisés simulent le service : vérifier l'intégration Plasma/Polkit,
le comportement en batterie et les capteurs sur le matériel cible avant usage.
Ces profils ne sont pas une garantie de performance ou de stabilité thermique.
