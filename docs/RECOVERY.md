# Récupération après une panne

> **État :** procédures standard de Debian, adaptées à PlainOS. Elles n'ont **pas** encore été validées sur
> un système PlainOS installé. PlainOS ne fournit pas encore de mode de réparation automatique, ni de
> snapshots, ni de retour arrière après une mise à jour (voir [ROADMAP.md](../ROADMAP.md)).

**Avant tout :** si le disque contient des données importantes, copie-les d'abord (étape 1). Une erreur de
nom de disque peut tout effacer. Vérifie toujours avec `lsblk -f`.

## 1. Démarrer sur l'ISO Live

Démarre sur l'ISO PlainOS (lecteur optique virtuel ou clé USB) et choisis le mode Live. Ouvre **Konsole**.

```bash
lsblk -f          # repère la partition système (ext4) et, en UEFI, la petite partition EFI (vfat)
```

Sauvegarder des fichiers avant réparation (l'exemple suppose la partition système `/dev/sda2`) :

```bash
sudo mkdir -p /mnt/disque && sudo mount -o ro /dev/sda2 /mnt/disque
# copie ensuite tes dossiers vers un disque externe monté dans /media/...
```

## 2. Entrer dans le système installé

```bash
sudo mount /dev/sda2 /mnt                        # partition système
sudo mount /dev/sda1 /mnt/boot/efi               # UEFI seulement : partition EFI
for d in dev dev/pts proc sys run; do sudo mount --bind /$d /mnt/$d; done
sudo chroot /mnt
```

Remplace `sda2` et `sda1` par les noms vus avec `lsblk -f`. Tape `exit` à la fin, puis redémarre.

## 3. Réparer selon le symptôme

**Le système ne démarre plus (écran noir, « no bootable medium », GRUB absent)** — dans le `chroot` :

```bash
# BIOS (EFI désactivé dans la VM) : indique le DISQUE, pas la partition
grub-install /dev/sda
# UEFI
grub-install --target=x86_64-efi --efi-directory=/boot/efi --bootloader-id=debian
update-grub
```

Dans une machine virtuelle, vérifie aussi que l'ISO est bien **retirée** du lecteur optique une fois l'installation
terminée, et que l'ordre de démarrage place le disque en premier.

**Une mise à jour a été interrompue** — dans le `chroot` (ou sur le système) :

```bash
dpkg --configure -a
apt -f install
apt update && apt full-upgrade
```

Si APT signale un verrou, vérifie qu'aucune mise à jour ne tourne (`ps aux | grep -E 'apt|dpkg'`) avant de
supprimer quoi que ce soit.

**Mot de passe oublié** — dans le `chroot` : `passwd NOM_UTILISATEUR`.

**Le bureau ne s'affiche plus mais le texte fonctionne** — change de console avec **Ctrl + Alt + F3**,
connecte-toi, puis :

```bash
systemctl status sddm --no-pager
journalctl -b -p err --no-pager | tail -40
sudo systemctl restart sddm
```

Garde la sortie de ces commandes : elle est utile pour un [rapport de problème](../CONTRIBUTING.md).

## 4. Dernier recours : réinstaller

Une réinstallation **sans perte de fichiers personnels** n'est pas encore prise en charge. Sauvegarde ton
dossier personnel (étape 1, ou `plain-backup create --output DOSSIER_SUR_UN_AUTRE_DISQUE`), puis réinstalle.
Vérifie la sauvegarde avec `plain-backup verify`.

## Références

- [Debian — réparer un système (chroot)](https://wiki.debian.org/fr/Grub)
- [docs/live/README.md](live/README.md) — mode Live et VirtualBox
