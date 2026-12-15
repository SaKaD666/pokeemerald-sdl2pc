# `include/platform.h`

## 1. Carte d'identité
- **Fichier :** `include/platform.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — Ajouté par le fork (initialement pour l'intégration RTC/clavier/sauvegarde, puis étendu dans le commit `673ae7a6d` avec `Platform_ReadFlash`, `Platform_QueueAudio` et `UpdateInternalClock`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Header d'interface entre le moteur cœur du jeu (originellement GBA) et la couche d'abstraction plateforme (`src/platform/sdl2.c`). Il déclare les fonctions `Platform_*` permettant au jeu de déléguer au système hôte :
- la persistance des sauvegardes Flash (`Platform_StoreSaveFile`, `Platform_ReadFlash`) ;
- la sortie audio (`Platform_QueueAudio`) ;
- la lecture des entrées clavier/manette (`Platform_GetKeyInput`) ;
- l'émulation de l'horloge temps réel Seiko S-3511A (`Platform_GetStatus`, `Platform_SetStatus`, `Platform_GetDateTime`, `Platform_SetDateTime`, `Platform_GetTime`, `Platform_SetTime`, `Platform_SetAlarm`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par les modules du moteur cœur qui interagissent avec le matériel simulé :
  - `src/main.c` (`Platform_GetKeyInput`)
  - `src/agb_flash.c` (`Platform_ReadFlash`)
  - `src/save.c` et `src/clear_save_data_screen.c` (`Platform_StoreSaveFile`)
  - `src/siirtc.c` (fonctions RTC `Platform_Get*` / `Platform_Set*`)
  - `src/platform/sdl2.c` (implémentation de toutes les fonctions)
- **Dépendances :** Inclut `global.h` (types `u8`, `u16`, `u32`, `s32`) et `siirtc.h` (`struct SiiRtcInfo`).
- **Interactions avec le reste du dépôt :**
  - Implémenté dans [`src/platform/sdl2.c`](../couche-sdl2/sdl2.c.md).
  - `src/music_player.c:7` appelle également `Platform_QueueAudio`, mais sans inclure `platform.h` (il utilise une déclaration anticipée manuelle).

## 4. Défauts, bugs & risques techniques
- **Déclaration `static` dans un header (`include/platform.h:13`) :** `static void UpdateInternalClock(void);` est déclaré dans le header alors que cette fonction est interne à `src/platform/sdl2.c:1224` (où elle est déjà redéclarée `static` à la ligne 105). Chaque unité de compilation qui inclut `platform.h` reçoit une déclaration `static` inutilisée, ce qui génère des avertissements `-Wunused-function` / `-Wunneeded-internal-declaration` sous GCC/Clang.
- **Incohérence sémantique du paramètre de `Platform_QueueAudio` (`include/platform.h:9`) :** Le prototype déclare `s32 samplesPerFrame`, tout comme `src/platform/sdl2.c:829`, alors que `src/music_player.c:7` la redéclare manuellement avec `s32 bytesPerFrame` et lui passe un nombre d'octets (`mixer->samplesPerFrame * 2 * (s32)sizeof(float)` à la ligne 28).

## 5. Oublis & parties incomplètes
- `src/music_player.c:7` n'inclut pas `platform.h` et duplique le prototype de `Platform_QueueAudio`.

## 6. Code bizarre / à revoir
- **Permissions exécutables (`100755`) :** Le fichier `include/platform.h` possède le bit d'exécution (`chmod +x` introduit dans le commit `40d09fdcf`).
- **Absence de saut de ligne final (`include/platform.h:20`) :** Le fichier se termine sans newline après `#endif`.
