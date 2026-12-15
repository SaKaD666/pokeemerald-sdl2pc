# `save.c`

## 1. Carte d'identité
- **Fichiers :** [`src/save.c`](../../../src/save.c), [`include/save.h`](../../../include/save.h)
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (signature `SECTOR_SIGNATURE` `0x8012028` sous `PLATFORM_SDL2`, buffer `sSaveScratchBuf[0x2000]` remplaçant `gDecompressionBuffer`, appels à `Platform_StoreSaveFile()`, application des paramètres shader/audio dans `LoadGameSave`, passage de `SaveBlock2` à 2 secteurs `0..1` et `NUM_SECTORS_PER_SLOT = 16`, `SaveSectorMask` en `u64`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Gère la persistance complète de la partie sur mémoire Flash émulée (`agb_flash` + synchronisation disque via `Platform_StoreSaveFile()`):
- Découpage de `SaveBlock2`, `SaveBlock1` et `PokemonStorage` en secteurs de `SECTOR_DATA_SIZE` (3968 octets) + footer de 128 octets (`SECTOR_SIZE` = 4096 octets).
- Alternance entre deux slots de sauvegarde (`NUM_SAVE_SLOTS = 2`, 16 secteurs par slot) avec rotation des secteurs et checksum 16 bits.
- Sauvegarde/chargement des secteurs spéciaux : Hall of Fame (`SECTOR_ID_HOF_1..2`), Trainer Hill (`SECTOR_ID_TRAINER_HILL`) et Recorded Battle (`SECTOR_ID_RECORDED_BATTLE`).
- Sauvegarde incrémentale pour le mode Link / Battle Frontier (`Task_LinkFullSave`, `WriteSaveBlock2`, `WriteSaveBlock1Sector`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Sauvegarde standard : `TrySavingData(saveType)` -> `HandleSavingData(saveType)` -> `WriteSaveSectorOrSlot()` -> `Platform_StoreSaveFile()`.
  - Chargement au démarrage : `LoadGameSave(saveType)` -> `TryLoadSaveSlot()` -> `GetSaveValidStatus()` -> `CopySaveSlotData()`.
  - Sauvegarde Link asynchrone : tâche `Task_LinkFullSave` pilotée par une machine à états (`tState` 0..11).
- **Structures & état global :**
  - `sSaveSlotLayout[NUM_SECTORS_PER_SLOT]` : table statique des offsets et tailles de chaque chunk (`SaveBlock2` sur 2 secteurs, `SaveBlock1` sur 5 secteurs, `PokemonStorage` sur 9 secteurs).
  - `gRamSaveSectorLocations[NUM_SECTORS_PER_SLOT]` : pointeurs RAM et tailles actifs, remplis par `UpdateSaveAddresses()`.
  - `gSaveDataBuffer` (`EWRAM_DATA`) : buffer tampon de 4096 octets pour les lectures/écritures de secteur.
  - `sSaveScratchBuf[0x2000]` : buffer statique de 8 Ko utilisé pour le Hall of Fame (remplace `gDecompressionBuffer` dans le fork).
  - `gSaveCounter`, `gLastWrittenSector`, `gDamagedSaveSectors` (`u64`), `gSaveFileStatus`, `gSaveAttemptStatus`.
- **Fonctions clés :**
  - `UpdateSaveAddresses()` : peuple `gRamSaveSectorLocations` depuis `gSaveBlock2Ptr`, `gSaveBlock1Ptr`, `gPokemonStoragePtr`.
  - `HandleSavingData(u8 saveType)` / `TrySavingData(u8 saveType)` : orchestrent l'écriture des blocs et la synchronisation fichier via `Platform_StoreSaveFile()`.
  - `LoadGameSave(u8 saveType)` : charge la sauvegarde normale ou le Hall of Fame et applique les options shader/audio.
  - `GetSaveValidStatus()` / `GetSaveSlotStatus()` : vérifient les signatures, checksums et compteurs des 2 slots pour déterminer le slot le plus récent valide.
  - `CalculateChecksum(void *data, u16 size)` : somme 32 bits repliée sur 16 bits.
- **Interactions avec le reste du dépôt :**
  - Appelle `agb_flash` (`ReadFlash`, `EraseFlashSector`, `ProgramFlashSectorAndVerify`, `ProgramFlashByte`), `Platform_StoreSaveFile()` (`src/platform/sdl2.c`), `OptionMenu_ApplyShaderParams()`, `OptionMenu_ApplyAudioParams()`, `DoSaveFailedScreen()`.

## 4. Défauts, bugs & risques techniques
- **Critique — `SECTOR_ID_SAVEBLOCK2_END` oublié dans `UpdateSaveAddresses()` (`src/save.c:664-668`) :** Le commit `23da91b33` a étendu `SaveBlock2` à 2 secteurs (`SECTOR_ID_SAVEBLOCK2 = 0` et `SECTOR_ID_SAVEBLOCK2_END = 1` dans `include/save.h:25-26` et `sSaveSlotLayout` dans `src/save.c:62-63`), mais `UpdateSaveAddresses()` n'initialise que `i = SECTOR_ID_SAVEBLOCK2` (secteur 0) avant de passer directement à `SECTOR_ID_SAVEBLOCK1_START` (secteur 2). `gRamSaveSectorLocations[SECTOR_ID_SAVEBLOCK2_END]` reste donc à `{data = NULL, size = 0}` : le second secteur de `SaveBlock2` n'est jamais sauvegardé ni rechargé.
- **Moyenne — Accolades manquantes dans `LoadGameSave()` (`src/save.c:872-874`) :**
  ```c
  if (status == SAVE_STATUS_OK)
      OptionMenu_ApplyShaderParams();
      OptionMenu_ApplyAudioParams();
  ```
  `OptionMenu_ApplyAudioParams()` est exécuté inconditionnellement même lorsque `status != SAVE_STATUS_OK` (ex. `SAVE_STATUS_EMPTY` ou `SAVE_STATUS_CORRUPT`).
- **Moyenne — Double appel à `Platform_StoreSaveFile()` (`src/save.c:739` et `src/save.c:756`) :** `HandleSavingData()` appelle `Platform_StoreSaveFile()` en fin de fonction, puis `TrySavingData()` l'appelle une seconde fois si `!gDamagedSaveSectors`, provoquant deux écritures disque consécutives.
- **Faible — `CalculateChecksum()` suppose `size` multiple de 4 (`src/save.c:655-659`) :** La boucle `for (i = 0; i < (size / 4); i++)` ignore jusqu'à 3 octets de fin si `size` n'est pas un multiple de 4, et déréférence `*((u32 *)data)` sans garantie d'alignement (risque UB sur architectures strictes, bien que toléré sur x86_64/ARM64).

## 5. Oublis & parties incomplètes
- `CHECK` dans `SetDamagedSectorBits` (`src/save.c:139`) est inutilisé.
- `SAVE_EREADER` (`src/save.c:719`) est déprécié et redirigé vers `SAVE_LINK`.
- `SAVE_HALL_OF_FAME_ERASE_BEFORE` (`src/save.c:694`) est marqué inutilisé.
- `gSaveUnusedVar`, `gSaveUnusedVar2`, `sUnusedVar` (`src/save.c:98,102,106`) sont des variables inutilisées conservées pour compatibilité `pret`.

## 6. Code bizarre / à revoir
- `HandleWriteSectorNBytes()` (`src/save.c:235`) stocke le checksum dans `sector->id` (comme dans `pret` d'origine, pour le Hall of Fame).
- `TryReadSpecialSaveSector()` / `TryWriteSpecialSaveSector()` (`src/save.c:930-933`, `952-955`) utilisent `size = SECTOR_COUNTER_OFFSET - 1` avec un décalage `&gSaveDataBuffer.data[4]` : le dernier octet copié atteint `data[4 + SECTOR_COUNTER_OFFSET - 1]`, ce qui déborde de 4 octets dans `counter` (sans conséquence tant que `counter` n'est pas utilisé sur les secteurs spéciaux).
