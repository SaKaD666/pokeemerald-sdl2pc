# `use_pokeblock.c`

## 1. Carte d'identité
- **Fichiers :** `src/use_pokeblock.c`, `include/pokeblock.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — migration des ressources VRAM vers les helpers GFX modernes, ajout de `SetFrameViewToGbaSize()` autour du viewport SDL2, et utilisation de `GetSpriteTilePtrByTile()` pour le portrait Pokémon sous `PLATFORM_SDL2`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente l'écran de sélection du Pokémon auquel donner un Pokébloc. Il affiche jusqu'à trois portraits adjacents, la nature, le graphe des cinq conditions, les paillettes selon le brillant, demande confirmation, puis lance la scène d'alimentation et affiche les améliorations obtenues avant de revenir au boîtier.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** [`ChooseMonToGivePokeblock()`](/home/sakad/Botis/pokeemerald-sdl2pc/src/use_pokeblock.c:418) est appelé depuis `UsePokeblockOnField()` dans [`pokeblock.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/pokeblock.c:1192). Il alloue la session, installe `CB2_UsePokeblockMenu` et reprend via `CB2_ReturnAndChooseMonToGivePokeblock()` après la scène de nourriture.
- **Structures & état global :** `sMenu` contient les données partielles de la partie, les trois feuilles de portraits, les IDs de sprites, le graphe des conditions et la sous-session `sInfo`; `sInfo` pilote les callbacks et états. `gPokeblockMonId` mémorise le Pokémon choisi et `gPokeblockGain` contient le gain nature; les pointeurs temporaires `sPokeblock`, `sExitCallback`, `sGraph_Gfx`, `sGraph_Tilemap` et `sMonFrame_TilemapPtr` traversent le retour de scène.
- **Fonctions clés :** `LoadPartyInfo()` construit les candidats sans inclure les œufs; `LoadUsePokeblockMenuGfx()` initialise les deux graphismes de BG et leurs palettes par états; `UpdateSelection()` et les trois fonctions `LoadNewSelection_*` font défiler les Pokémon; `FeedPokeblockToMon()` lance la scène; `ShowPokeblockResults()` calcule les avant/après; `CloseUsePokeblockMenu()` libère les ressources et rappelle le callback de sortie.
- **Interactions avec le reste du dépôt :** Dépend de `pokeblock.c` pour ouvrir le boîtier et du Pokébloc courant, de `pokeblock_feed.c` pour la scène d'alimentation, de `menu_specialized.c` pour le graphe/menus de conditions, de `pokemon_summary_screen.c` pour les helpers graphiques, de `sprite.c`, `bg.c`, `window.c`, `palette.c` et des assets de `graphics.c`.

```mermaid
flowchart LR
  Case[pokeblock.c: choisir objet] --> Start[ChooseMonToGivePokeblock]
  Start --> Load[LoadUsePokeblockMenu]
  Load --> Menu[UsePokeblockMenu]
  Menu -->|A sur Pokémon| Confirm[demande confirmation]
  Confirm -->|Oui| Feed[FeedPokeblockToMon]
  Feed --> Scene[pokeblock_feed.c]
  Scene --> Return[CB2_ReturnAndChooseMonToGivePokeblock]
  Return --> Results[ShowPokeblockResults]
  Results --> Close[CloseUsePokeblockMenu]
  Confirm -->|Non/B| Menu
  Menu -->|Annuler/B| Close
```

## 4. Défauts, bugs & risques techniques
- **Critique — allocation principale non vérifiée** : `src/use_pokeblock.c:418-432` affecte `sMenu = AllocZeroed(sizeof(*sMenu))` puis déférence immédiatement `&sMenu->info`. Sur échec mémoire, ce pointeur est NULL et l'ouverture ou le retour depuis la scène plante. Aucun chemin de repli ne libère ou remet `callback`.
- **Moyenne — nettoyage d’IDs sprites invalides** : `src/use_pokeblock.c:1264-1278,1311-1317` met `-1` dans `sMenu->selectionIconSpriteIds[]`, mais `selectionIconSpriteIds` est un tableau `u8` (`src/use_pokeblock.c:89-114`) et le nettoyage à `src/use_pokeblock.c:846-847` utilise directement `gSprites[sMenu->selectionIconSpriteIds[i]]`. Les échecs `CreateSprite()` deviennent donc `255` puis produisent une indexation hors tableau plutôt qu’une condition de saut.
- **Moyenne — sprites Condition sans pointeur ni nettoyage sûr** : `src/use_pokeblock.c:1619-1633` ne met pas `sMenu->condition[i]` à NULL explicitement lors d’un échec de `CreateSprite`; `CloseUsePokeblockMenu()` à `src/use_pokeblock.c:854-855` appelle `DestroySprite(NULL)` si l’un des deux sprites n’a pas été créé. `DestroySprite()` à `src/sprite.c:1011-1014` déréférence le pointeur directement.
- **Moyenne — trois buffers GFX sans contrôle d’allocation** : `src/use_pokeblock.c:1340-1342` alloue `sGraph_Gfx`, `sGraph_Tilemap` et `sMonFrame_TilemapPtr` sans vérifier `NULL`; les fonctions suivantes utilisent `LZ77UnCompVram()`, `SetBgTilemapBuffer()` et les pointeurs correspondants immédiatement.

## 5. Oublis & parties incomplètes
- **Ressources graphiques de fin non vérifiées** : `CloseUsePokeblockMenu()` suppose que tous les sprites Condition, portraits et icônes ont été créés, alors que plusieurs chemins `CreateSprite()` peuvent échouer. Les pointeurs/IDs ne sont pas normalisés avant nettoyage.
- `Rien à signaler.` Aucun TODO/FIXME fonctionnel n'a été trouvé dans le fichier. Le commentaire TODO portant sur PokeNav concerne la documentation externe plutôt que l'implémentation du fichier.

## 6. Code bizarre / à revoir
- **État divisé entre `sInfo`, `gPokeblockMonId` et pointeurs globaux** : `src/use_pokeblock.c:166-174,418-438,697-714` partage l'état de reprise entre plusieurs globals afin de conserver le contexte autour de `pokeblock_feed.c`. Cela complique rollback, ownership et réentrance.
- **Valeurs UNUSED conservées** : `src/use_pokeblock.c:82-114` contient `unused`, `unusedBuffer`, `locationStrings` jamais imprimées et `data` non lue. Ces champs peuvent masquer des versions précédentes du modèle Condition/PokeNav.
