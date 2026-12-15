# `io_reg.c`

## 1. Carte d'identité
- **Fichiers :** `src/io_reg.c`, `include/io_reg.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (déplacé depuis `gflib` vers `src/` et `include/` lors du commit `52c2728ff` « remove gflib », sans modification fonctionnelle)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit deux tables de correspondance constantes (`const u16`) associant un indice de couche d'arrière-plan (`BG0` à `BG3`) aux masques de bits du registre matériel de blending `REG_BLDCNT` (`BLDCNT_TGT1_BG*` et `BLDCNT_TGT2_BG*`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Données statiques en lecture seule (`const`), consultées ponctuellement lors de la configuration du blending dans l'overworld et les effets d'écran.
- **Structures & état global :**
  - `gOverworldBackgroundLayerFlags[]` (`src/io_reg.c:24-29`) : tableau de 4 `u16` contenant `BLDCNT_TGT2_BG0` à `BLDCNT_TGT2_BG3` (`1 << 8` à `1 << 11` dans `include/gba/io_reg.h:603-606`).
  - `gOrbEffectBackgroundLayerFlags[]` (`src/io_reg.c:31-36`) : tableau de 4 `u16` contenant `BLDCNT_TGT1_BG0` à `BLDCNT_TGT1_BG3` (`1 << 0` à `1 << 3` dans `include/gba/io_reg.h:589-592`).
  - `sUnused[]` (`src/io_reg.c:5-22`) : tableau `static const u32` de 16 entrées non référencé.
- **Fonctions clés :** Aucune fonction définie dans ce fichier.
- **Interactions avec le reste du dépôt :**
  - Appelé par `src/overworld.c:2290` (`SetGpuReg(REG_OFFSET_BLDCNT, gOverworldBackgroundLayerFlags[1] | ...)`).
  - Appelé par `src/field_screen_effect.c:1125` (`SetGpuRegBits(REG_OFFSET_BLDCNT, gOrbEffectBackgroundLayerFlags[0])`).
  - Dépend de `include/gba/io_reg.h` pour les constantes `BLDCNT_TGT*` et de [gpu_regs.c](gpu_regs.c.md) pour l'application effective sur le registre `REG_OFFSET_BLDCNT`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Code mort (`src/io_reg.c:5-22`, `sUnused`) :** Tableau `static const u32 sUnused[16]` hérité de `pret/pokeemerald` (contenant des combinaisons de bits `1 << 26`, `1 << 25`, `1 << 27`, etc.) jamais utilisé dans le fichier ni ailleurs.
