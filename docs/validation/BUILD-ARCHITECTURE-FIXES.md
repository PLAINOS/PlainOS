# Correctifs de construction multi-architecture

Cette révision améliore la cohérence des scripts de packaging et de construction ISO.

- CPack déduit l'architecture DEB depuis `dpkg --print-architecture` et refuse les architectures autres qu'AMD64/ARM64.
- `scripts/build-store.sh` accepte une construction native Debian 13 AMD64 ou ARM64.
- `scripts/integrate-store-iso.sh` cherche le DEB correspondant à l'architecture native et refuse de remplacer un paquet déjà staged différent.
- `scripts/build-iso.sh` retire uniquement de son espace de travail généré un paquet Plain Store dont l'architecture ne correspond pas à l'image cible.
- La publication des sommes SHA256 est refusée si live-build n'a pas réellement produit d'ISO ou si le manifeste de paquets est absent.

## Limites non levées

- Ce correctif ne constitue pas une validation de compilation AMD64/ARM64.
- L'édition ARM64 doit encore être construite sur un hôte Debian ARM64 natif.
- Les ISO doivent être démarrées et testées dans des machines virtuelles adaptées avant toute utilisation.
- La compatibilité des applications et bibliothèques Qt sur les deux architectures reste à vérifier par compilation et tests.
