# Compatibilité matérielle

> **Aucune configuration matérielle n'est encore validée.** PlainOS repose sur Debian 13 et son noyau Linux ;
> ce qui fonctionne sous Debian 13 a de bonnes chances de fonctionner, mais rien n'est garanti ni testé ici.

## Architecture

| Architecture | État |
|---|---|
| amd64 (Intel, AMD 64 bits) | Construite automatiquement. Démarrage vérifié en machine virtuelle QEMU/VirtualBox seulement. |
| arm64 | Configuration présente, **non validée** : demande un hôte Debian ARM64 pour construire. |
| 32 bits | Non prise en charge. |

## Configuration minimale visée

Voir le [README](../README.md#configuration-requise). Ces valeurs sont des objectifs, pas des mesures.

## Vérifier ton matériel (mode Live)

Dans **Konsole** :

```bash
plain-system hardware     # processeur, disques, périphériques PCI et pilotes (lscpu, lsblk, lspci -nnk)
plain-system usb          # périphériques USB
lspci -nnk | grep -A3 -Ei 'network|vga|3d'    # pilotes utilisés (carte réseau, graphique)
rfkill list               # Wi-Fi ou Bluetooth bloqué par logiciel ou par touche matérielle
nmcli device status       # état des interfaces réseau (Wi-Fi : « wifi », câble : « ethernet »)
bluetoothctl list         # contrôleur Bluetooth détecté
```

Si une carte Wi-Fi n'apparaît pas, c'est souvent un **firmware manquant** : note la référence de la puce
(`lspci -nn`) et ouvre une issue.

## Machines virtuelles

- **Wi-Fi et Bluetooth de l'hôte :** invisibles dans la VM. La « connexion filaire » est virtuelle (NAT).
  Pour tester le Wi-Fi ou le Bluetooth, branche une clé USB Wi-Fi/Bluetooth et passe-la à la VM, ou démarre un vrai PC.
- **Accélération 3D :** désactivée par défaut pour VirtualBox ; les animations de fenêtres demandent l'accélération.
- **Disque :** un disque virtuel de 40 Go ou plus est nécessaire pour installer.

## Matrice de test (à remplir)

| Matériel | Démarrage Live | Installation | Wi-Fi | Bluetooth | Son | Graphique 3D | Testé par / date |
|---|---|---|---|---|---|---|---|
| VirtualBox 7, VMSVGA | — | — | n/a | n/a | — | — | — |
| QEMU/KVM (test automatique) | marqueur de démarrage seulement | — | n/a | n/a | n/a | n/a | CI |
| PC portable Intel | — | — | — | — | — | — | — |
| PC AMD (graphique AMD) | — | — | — | — | — | — | — |
| PC NVIDIA | — | — | — | — | — | — | — |

Un « — » signifie **non testé**, pas « ne fonctionne pas ».

## Signaler un résultat de test

Ouvre une issue avec : modèle exact, version de l'ISO, ce qui fonctionne ou non, et la sortie de
`plain-system hardware`, `lspci -nnk` et `rfkill list`. N'y joins aucune donnée personnelle.
