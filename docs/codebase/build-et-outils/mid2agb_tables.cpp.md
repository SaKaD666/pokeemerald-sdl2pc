# `tools/mid2agb/tables.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/mid2agb/tables.cpp`, `tools/mid2agb/tables.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit les tables de correspondance statiques (LUT) utilisées par `mid2agb` pour quantifier les durées de notes, quantifier les vélocités MIDI et formater les noms de notes en assembleur AGB.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Données constantes en lecture seule liées dans le binaire `mid2agb`.
- **Structures & état global :**
  - `g_noteDurationLUT[]` (97 entrées, indices `0..96`) : quantifie une durée en ticks vers les valeurs supportées par `N01`..`N96`.
  - `g_noteVelocityLUT[]` (128 entrées, indices `0..127`) : quantifie la vélocité MIDI par paliers de 4 (`0, 4, 8, ..., 124, 127`).
  - `g_noteTable[]` (12 entrées) : formats `Cn%01u `..`Bn%01u ` pour les octaves positives (`note >= 24`).
  - `g_minusNoteTable[]` (12 entrées) : formats `CnM%01u`..`BnM%01u` pour les octaves négatives (`note < 24`).
- **Interactions avec le reste du dépôt :**
  - Consommé par [`agb.cpp`](mid2agb_agb.cpp.md) (`PrintNote`, `PrintEndOfTieOp`) et [`midi.cpp`](mid2agb_midi.cpp.md) (`ConvertTimes`, `SplitTime`, `CalculateCompressionScore`).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
