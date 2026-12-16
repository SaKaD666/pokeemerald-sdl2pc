# `pokemon_jump.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokemon_jump.c`, `include/pokemon_jump.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout du cadrage SDL2 étendu via `platform/framedraw.h`, attente sécurisée des copies DMA à la sortie, débranchement des anciens chemins GBA et palette des sprites via `SetSpritePaletteHandle()`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente le mini-jeu multijoueur Pokémon Jump: sélection des Pokémon admissibles, synchronisation RFU du leader et des membres, animation de la vigne, collisions/sauts, score et bonus, récompenses, sauvegarde des records et affichage des records. Il est déclenché depuis la Union Room et fournit aussi les fonctions de test du Pokémon sélectionné à la party menu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `UnionRoom` appelle `StartPokemonJump(partyId, exitCallback)` après sélection du Pokémon. `Task_StartPokemonJump` initialise les sprites, les écrans, la synchronisation des espèces et la musique, puis installe soit `Task_PokemonJump_Leader`, soit `Task_PokemonJump_Member`.
- **Structures & état global :** `EWRAM_DATA static struct PokemonJump *sPokemonJump` porte l'état du jeu; `sPokemonJumpGfx` porte les fenêtres, sprites, tilemaps et états graphiques. Les structures principales sont `PokemonJump`, `PokemonJumpGfx`, `PokemonJump_Player`, `PokemonJump_CommData` et `PokemonJump_MonInfo`; `MAX_RFU_PLAYERS` limite les participants.
- **Fonctions clés :** `StartPokemonJump` alloue l'état et bascule vers `CB2_PokemonJump`; les tâches leader/membre contrôlent une machine à états coordonnée par les paquets RFU; `HandleSwingRound`, `UpdateJump`, `UpdateVineHitStates` gèrent saut, vigne et collisions; `TryUpdateScore` calcule excellents et bonus; `TryGivePrize` remet les objets; `Task_ShowPokemonJumpRecords` affiche les records.
- **Interactions avec le reste du dépôt :** appelé par [union_room.c](../../../src/union_room.c), consulté par [party_menu.c](../../../src/party_menu.c) pour l'admissibilité, et initialisé à neuf par [new_game.c](../../../src/new_game.c). Dépend fortement de `task.c`, `sprite.c`, `link_rfu.c`, `digit_obj_util.c`, `menu.c`, `bg.c`, `save.c`, `pokemon.c` et des fonctions graphiques SDL2.

```mermaid
flowchart TD
    UnionRoom -->|StartPokemonJump| Start[Allocation / Init]
    Start --> Comm[Task_CommunicateMonInfo]
    Comm --> Gfx[Task_StartPokemonJump]
    Gfx --> Leader{Leader?}
    Leader -->|oui| LT[Task_PokemonJump_Leader]
    Leader -->|non| MT[Task_PokemonJump_Member]
    LT --> RFU[Paquets leader/membres]
    MT --> RFU
    RFU --> Swing[UpdateVineState / UpdateJump]
    Swing --> Score[TryUpdateScore]
    Score -->|fin| Prize[TryGivePrize / Save]
    Prize --> Exit[CB2_ExitPokemonJump]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokemon_jump.c:627-634`, symbole `InitPlayerAndJumpTypes`: `GetPokemonJumpSpeciesIdx()` peut retourner `-1`, mais le résultat est ensuite utilisé directement comme index de `sPokeJumpMons[index]` sans garde. Une espèce absente du catalogue (notamment données RFU invalides ou corruption) peut donc produire un accès hors table.
- Moyenne — `src/pokemon_jump.c:2715-2755`, symbole `CreateJumpMonSprite`: si `Alloc(MON_PIC_SIZE)` échoue après l'allocation de `buffer`, `buffer` n'est pas libéré. Si la création du sprite échoue malgré les allocations réussies, `monSprites[id]` reste `NULL`, tandis que plusieurs fonctions ultérieures peuvent le déréférencer directement.
- Moyenne — `src/pokemon_jump.c:549`, symbole `Task_StartPokemonJump`: le second indice `SetWordTaskArg(..., 2, ...)` dépasse la structure de stockage connue de `gTasks[].data`/`ptr`; un défaut central correspondant est déjà documenté dans `src/task.c:184-198`.

## 5. Oublis & parties incomplètes
- Faible — `src/pokemon_jump.c:2239-2242`, symbole `ClearUnreadField`: après reset, la fonction ne fait que mettre `unused3` à zéro. Son nom suggère une lecture de champ RFU, mais aucun champ réel associé n'est lu dans ce chemin.
- Faible — `src/pokemon_jump.c:3981-3987`, `SendPacket_Unused`/`PACKET_UNUSED`: le paquet `PACKET_UNUSED` n'est ni envoyé ni reçu par un chemin actif; plusieurs champs `unused` sont conservés dans l'état mais sans lecteur identifié.

## 6. Code bizarre / à revoir
- `src/pokemon_jump.c:656-663`, `GetPokemonJumpSpeciesIdx`: retour `-1` après commentaire « species isnt allowed », alors que l'appelant `InitPlayerAndJumpTypes` ne convertit pas ce cas en espèce par défaut.
- `src/pokemon_jump.c:2715-2755`, `CreateJumpMonSprite`: `unusedBuffer` est alloué puis immédiatement libéré sans jamais être passé à `HandleLoadSpecialPokePic`; ce buffer apparaît comme un artefact historique.
- `src/pokemon_jump.c:27-29`, inclusions: `pokemon_jump.h` s'inclut lui-même après plusieurs headers dans le fichier source, sans impact connu car la garde exclut les redéclarations.
- `include/pokemon_jump.h:1-12`: un garde standard entoure un header minimal, mais il n'expose pas les structures internes nécessaires uniquement au `.c`.
