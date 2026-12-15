# `include/gametypes.h`

## 1. Carte d'identité
- **Fichier :** `include/gametypes.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (issu de `pret` PR #2183, commit `7fd0029ed`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit des familles de `typedef` explicites sur la largeur mémoire pour les identifiants de sections de carte (`MAPSEC`) et de lieux de capture (`METLOC`), afin de faciliter l'élargissement éventuel de ces champs sans casser l'alignement des sauvegardes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement via [`include/global.h:16`](global.h.md).
- **Types définis :**
  - `mapsec_u8_t` (type canonique, 8 bits), `mapsec_u16_t`, `mapsec_s16_t`, `mapsec_s32_t`.
  - `metloc_u8_t` (alias de `mapsec_u8_t`).
- **Dépendances :** `gba/types.h`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
