# `global.h`

## 1. Carte d'identité
- **Fichiers :** `include/global.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (support 64 bits `VER_64BIT` / `T1_READ_64` / `T2_READ_64` / `DSIZEPTR`, macro `DBGPRINTF` pour `PORTABLE`, options étendues dans `SaveBlock2` — shader LCD, audio `agbplay`, vitesse des barres HP/EXP, autorun, unités métriques —, poches `bagPocket_Medicine` et `bagPocket_BattleItems` dans `SaveBlock1`, extension de `NUM_SPECIES` à 1667 augmentant `NUM_DEX_FLAG_BYTES`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Header racine inclus par la quasi-totalité des fichiers C du moteur et des modules de jeu. Il centralise les macros utilitaires (lecture mémoire, maths en virgule fixe, manipulation de bits, lecture joypad), les inclusions fondamentales (`config.h`, `gba/gba.h`, `gametypes.h`, `constants/*`) et surtout la définition des deux grandes structures de sauvegarde persistante : `struct SaveBlock2` et `struct SaveBlock1`, ainsi que leurs pointeurs globaux `gSaveBlock2Ptr` et `gSaveBlock1Ptr`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier purement déclaratif (aucun code exécutable), inclus au prétraitement dans presque toutes les unités de compilation.
- **Structures & état global :**
  - `struct SaveBlock2` (`include/global.h:549-597`) et `extern struct SaveBlock2 *gSaveBlock2Ptr` (`include/global.h:599`) : profil joueur, temps de jeu, options (texte, fenêtres, son, combat, shader LCD, audio `agbplay`), `Pokedex`, horloge RTC (`localTimeOffset`, `lastBerryTreeUpdate`), `BattleFrontier`, apprentis, records.
  - `struct SaveBlock1` (`include/global.h:1039-1137`) et `extern struct SaveBlock1 *gSaveBlock1Ptr` (`include/global.h:1139`) : position et warps, équipe (`playerParty`), argent/jetons, inventaire PC et poches du sac (`bagPocket_*`), drapeaux (`flags`), variables (`vars`), stats, baies, bases secrètes, TV/news, pension (`daycare`), `mysteryGift`, `ramScript`, `trainerHill`.
  - Structures géométriques et utilitaires : `Coords8/16/32`, `UCoords8/16/32`, `Time`, `WarpData`, `ItemSlot`, `Pokeblock`, `Roamer`, `Mail`, `MapPosition`.
- **Fonctions / macros clés :**
  - `T1_READ_8/16/32/64/PTR/PTRSIZE` et `T2_READ_8/16/32/64/PTR/PTRSIZE` (`include/global.h:131-156`) : lecture de valeurs et pointeurs depuis des flux d'octets (scripts IA, bytecode).
  - `Q_8_8`, `Q_4_12`, `Q_24_8` et `*_TO_INT` (`include/global.h:72-87`) : conversions virgule fixe.
  - `JOY_NEW`, `JOY_HELD`, `JOY_HELD_RAW`, `JOY_REPEAT` (`include/global.h:169-172`) : test des entrées sur `gMain`.
  - `SAFE_DIV`, `SAFE_MOD`, `MOD`, `STATIC_ASSERT`, `ARRAY_COUNT`, `NELEMS`, `ROUND_BITS_TO_BYTES`.
- **Interactions avec le reste du dépôt :**
  - Inclut [`config.h`](config.h.md), `gba/gba.h`, `gametypes.h`, [`constants/global.h`](constants_global.h.md) et les headers `constants/*` / `global.*.h` / `pokemon.h`.
  - Consommé par l'ensemble du moteur (`main.c`, `save.c`, `battle_ai_script_commands.c`, `overworld.c`, etc.).

## 4. Défauts, bugs & risques techniques
- **Déréférencement potentiellement non aligné sur 64 bits :** `include/global.h:134` (`T1_READ_64(ptr) (*(u64*)(ptr))`) et `include/global.h:148` (`T2_READ_64(ptr) (*(u64*)(ptr))`) castent directement `ptr` en `u64 *` et déréférencent, contrairement à `T1_READ_16`/`T1_READ_32` qui lisent octet par octet. Lorsque `VER_64BIT` est défini, `T1_READ_PTR` (`include/global.h:137`) et `T2_READ_PTR` (`include/global.h:151`) utilisent ces macros sur des flux d'octets non alignés (ex. `src/battle_ai_script_commands.c:668`), ce qui constitue un comportement indéfini (UB) en C et un risque de crash sur architectures à alignement strict.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Commentaires d'offsets et de tailles obsolètes dans `SaveBlock2` et `SaveBlock1` :**
  - `include/global.h:584` : `/*0x98*/ struct Time localTimeOffset;` porte encore l'offset `0x98` alors que les champs `optionsShader*` et `optionsAudio*` ajoutés par le fork (`include/global.h:572-583`) occupent `0x90` à `0x9B`.
  - `include/global.h:597` (`// sizeof=0xF2C`) et `include/global.h:1136` (`// sizeof: 0x3D88`) datent de `pret` et ne reflètent plus la taille réelle des structures après les ajouts du fork (options shader/audio, nouvelles poches du sac, `NUM_DEX_FLAG_BYTES` étendu à 1667 espèces).
