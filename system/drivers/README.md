# Mises à jour des pilotes

PlainOS privilégie les pilotes du noyau Linux Debian et les paquets de firmware
signés des dépôts Debian (`main` et `non-free-firmware`). Pour le firmware UEFI
et certains périphériques compatibles, `fwupd` peut interroger les métadonnées
LVFS configurées par fwupd.

Le système ne télécharge jamais un pilote trouvé au hasard sur un site web et ne
remplace jamais automatiquement un module noyau. Une mise à jour automatique
n'est acceptable que depuis une source de confiance configurée, avec signature,
compatibilité matérielle confirmée et mécanisme de retour arrière. Le comportement
par défaut est la notification et la validation manuelle par l'utilisateur.

Commandes de diagnostic et vérification :

```bash
plain-driver-update check
sudo apt update
apt list --upgradable
fwupdmgr get-devices
fwupdmgr refresh
fwupdmgr get-updates
```

Application manuelle après lecture des changements et branchement de l'alimentation
si recommandé par le fabricant :

```bash
sudo plain-driver-update apply
```

Les mises à jour ordinaires de noyau, pilotes et firmwares empaquetés par Debian
suivent le mécanisme de mise à jour APT choisi dans Plain Settings. Le flash du
firmware matériel via LVFS reste manuel par défaut : il ne doit pas être forcé en
arrière-plan sur un ordinateur portable débranché ou un appareil non pris en charge.

Les mises à jour de firmware peuvent nécessiter un redémarrage. Elles ne doivent
pas être interrompues. Tous les fabricants et périphériques ne sont pas pris en
charge par LVFS ; l'absence de mise à jour ne signifie pas que le pilote est à jour.
