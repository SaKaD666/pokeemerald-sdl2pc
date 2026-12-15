# `build-debug.sh`

## 1. Carte d'identité
- **Fichiers :** `build-debug.sh`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté dans le fork)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Script wrapper qui lance un build Linux debug (`DINFO=1`, `PERF_LOG=1` par défaut) via [`build-linux.sh`](build-linux.sh.md) et renomme l'exécutable 64 bits produit (`botisdebug64`) en `botisdebug`.

## 3. Fonctionnement interne & contexte
- Exporte `DINFO=1`, `PERF_LOG="${PERF_LOG:-1}"`, `EXECUTABLE_NAME="botisdebug"` (`build-debug.sh:7-9`).
- Délègue à `./build-linux.sh "$@"` (`build-debug.sh:10`).
- Renomme `botisdebug64` en `botisdebug` s'il existe (`build-debug.sh:11-13`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
