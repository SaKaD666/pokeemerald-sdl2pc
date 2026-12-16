# `pokeblock_feed.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokeblock_feed.c`, `include/pokeblock.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — ajout du viewport GBA 240×160 au démarrage/retour, décompression native adaptée et retrait des copies GBA inutilisées; le scénario d’animation reste l’implémentation prétérienne.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier joue la scène où le joueur donne un Pokébloc à un Pokémon. Il charge l’arrière-plan, la boîte, le Pokébloc et le Pokémon, sélectionne une animation selon la nature, affiche le gain de nature puis effectue un fade de sortie vers l’écran appelant.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `PreparePokeblockFeedScene()` est appelée depuis `use_pokeblock.c:714` après sélection du Pokémon. Elle prépare les graphismes, lance `Task_HandlePokeblockFeed()`, puis `Task_PrintAtePokeblockMessage()` et `Task_FadeOutPokeblockFeed()`.
- **Structures & état global :** `sPokeblockFeed` contient les buffers BG 32×32, les courbes d’animation de deux tableaux `s16[0x200]`, l’ID nature, les IDs sprites, l’état/la longueur/timer d’animation et les offsets de mouvement. Les données externes `gPokeblockMonId`, `gSpecialVar_ItemId` et `gPokeblockGain` viennent du menu d’utilisation Pokébloc.
- **Fonctions clés :** `LoadPokeblockFeedScene()` initialise tout par étapes; `LoadMonAndSceneGfx()` décompresse le Pokémon, palette, boîte, Pokébloc et décor; `UpdateMonAnim()` applique les mouvements nature/affines; `Task_PrintAtePokeblockMessage()` calcule la réaction; `Task_ExitPokeblockFeed()` nettoie sprites, fenêtres, heap et rappelle `gMain.savedCallback`.
- **Interactions avec le reste du dépôt :** est lancé par `src/use_pokeblock.c`, lit les données `Pokemon`/`Pokeblock`, utilise l’API sprites/BG/palette/texte, puis retourne au callback sauvegardé du menu.

```mermaid
flowchart TD
  A[UsePokeblock selection] --> B[PreparePokeblockFeedScene]
  B --> C[Load scene in states]
  C --> D[Create case + mon sprites]
  D --> E[Task_HandlePokeblockFeed]
  E --> F[Nature animation]
  F --> G[Throw/Spawn Pokeblock]
  G --> H[Pokémon jump]
  H --> I[Print gain message]
  I --> J[Fade out]
  J --> K[Free + saved callback]
```

## 4. Défauts, bugs & risques techniques
- **Critique — confirmé:** `LoadPokeblockFeedScene()` alloue `sPokeblockFeed` via `AllocZeroed()` puis continue vers les états et écrit/déréférence ce pointeur sans vérifier NULL dans `src/pokeblock_feed.c:620-663,690-695`. Une pénurie heap peut conduire à un crash à l’initialisation.
- **Critique — confirmé:** `CreateMonSprite()`, `CreatePokeblockCaseSpriteForFeeding()` et `CreatePokeblockSprite()` récupèrent directement les IDs sprite puis accèdent à `gSprites[]` sans contrôle `< MAX_SPRITES` dans `src/pokeblock_feed.c:913-984,956-982`. Toute création échouée expose un accès hors tableau.
- **Faible — confirmé:** `SetPokeblockSpritePal()` utilise `colorId - 1` comme index de `sPokeblocksPals` sans vérifier `PBLOCK_CLR_NONE` ni la borne du tableau dans `src/pokeblock_feed.c:763-767,171-185`. La couleur doit rester comprise entre les quatorze couleurs supportées.
- **Faible — confirmé:** `Task_ExitPokeblockFeed()` suppose que `sPokeblockFeed` est non NULL et que tous les buffers ont été alloués avant `Free()`/`FreeMonSpritesGfx()` dans `src/pokeblock_feed.c:883-898`. Avec une initialisation interrompue ou une allocation échouée, aucune garde locale ne protège le chemin de sortie.

## 5. Oublis & parties incomplètes
- `CreatePokeblockCaseSpriteForFeeding()` initialise une deuxième animation horizontale/verticale dont la branche verticale est commentée « Never used, horizontalThrow always TRUE » dans `src/pokeblock_feed.c:964-976`; le code vertical reste conservé mais sans chemin actif.
- Les champs `unused1`, `unused2`, `unused3`, `unused4`, `monSpriteId_` et les effets affine inutilisés restent dans la structure/état dans `src/pokeblock_feed.c:576-598,103-137`.

## 6. Code bizarre / à revoir
- `LoadPokeblockFeedScene()` conserve un état `gMain.state` libre avec nombres de cases codés en dur, sans enum ni nommage dans `src/pokeblock_feed.c:618-679`.
- `STATE_START_THROW` vaut 255 et les états suivants sont obtenus par addition (`+14`, `+12`, `+16`) dans `src/pokeblock_feed.c:830-834`; cela encode des timings en nombres magiques autour d’un compteur `u8`.
