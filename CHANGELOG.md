# Changelog

## 0.2.0-dev.1 — 2026-12-03

- Adoption exclusive de Debian 13, APT/DEB et Debian Live Build.
- Première implémentation native de Plain Store : catalogue AppStream, lectures
  APT/dpkg et Flatpak, transactions PackageKit/APT et libflatpak, confirmation,
  thèmes, traduction, progression et historique.
- Compilation et tests natifs effectués ; cycle réel du paquet `hello` vérifié.
- Paquet DEB de développement et intégration déclarative Live Build.
- Validation positive des déploiements Flatpak et validation ISO Debian en attente.

## Correctifs en cours de développement

- Suppression du mode vidéo imposé à l'installateur Debian, susceptible de poser
  problème avec certains contrôleurs graphiques virtuels.
- Ajout du pilote Xorg VMware pour VMSVGA dans les variantes desktop et lite.
- Refus de réutiliser silencieusement un répertoire live-build périmé : les
  reconstructions doivent repartir d'un espace propre.
