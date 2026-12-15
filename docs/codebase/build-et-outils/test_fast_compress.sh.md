# `tools/wav2agb/test_fast_compress.sh`

## 1. Carte d'identité
- **Fichiers :** `tools/wav2agb/test_fast_compress.sh`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté lors du portage `wav2agb` / conversion `.aif` → `.wav`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Script shell de test manuel comparant la compression standard (`-c`) et la compression rapide (`-f`) de `wav2agb` sur un fichier `.wav` donné, pour les valeurs de `lookahead` de `1` à `8`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exécuté manuellement : `./test_fast_compress.sh <fichier.wav>`.
- **Structures & état global :** Aucun.
- **Interactions avec le reste du dépôt :**
  - Appelle le binaire `wav2agb` (doit être dans le `$PATH`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Absence de vérification d'argument (`tools/wav2agb/test_fast_compress.sh:6,8`) :** Si `$1` est vide, `wav2agb` est appelé 16 fois avec une chaîne vide `""`.

## 6. Code bizarre / à revoir
- **Appel via `$PATH` (`tools/wav2agb/test_fast_compress.sh:6,8`) :** Appelle `wav2agb` au lieu de `./wav2agb` (ou `$(dirname "$0")/wav2agb`).
