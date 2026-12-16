# `berry_fix_graphics.c`

## 1. Carte d'identité
- **Fichiers :** `src/berry_fix_graphics.c` (aucun header associé)
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — migration SDL2 vers `Gfx_CreateTileSheet`, `Gfx_CreateTilemapBytes`, décompression mémoire et `Gfx_SetLayer`; ajout de buffers GFX persistants statiques.
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Contient une table dupliquée des six scènes graphiques Berry Fix et un ancien loader de BG0 SDL2/GFX. Sur le chemin actif actuel, ce loader est remplacé par l'implémentation de scène de `berry_fix_program.c`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `LoadBerryFixGraphics` est marquée `UNUSED` et aucun appelant n'est trouvé dans `src/`, `include/` ou `data/`; elle n'est donc pas exécutée sur les chemins actifs.
- **Structures & état global :** table locale `sBerryFixGraphics` contenant gfx/tilemap/palette; handles statiques locaux pour la feuille de tiles et la tilemap; registres DISPCNT/BG0/OFS/BLDCNT et palette BG.
- **Fonctions clés :** `LoadBerryFixGraphics(u32 idx)` détruit les ressources précédentes, calcule tailles/nombre de tiles, décompresse les assets dans l'arène scène SDL2, configure le BG0 GFX et copie la palette.
- **Interactions avec le reste du dépôt :** les assets proviennent de `src/data/graphics/berry_fix.h` et sont aussi consommés directement par [berry_fix_program.c](berry_fix_program.c.md); dépend de `platform/gfx.h`, `decompress.c`, `malloc.c`, `graphics.h` et des fonctions Gfx du port.

```mermaid
flowchart TD
  Unused[LoadBerryFixGraphics UNUSED] -. aucun appelant .-> Table[sBerryFixGraphics]
  Table --> Size[GetDecompressedDataSize]
  Size --> Sheet[Gfx_CreateTileSheet]
  Size --> Map[Gfx_CreateTilemapBytes]
  Sheet --> Decomp[LZ77 + palette]
  Map --> Decomp
  Decomp --> Layer[Gfx_SetLayer]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/berry_fix_graphics.c:41-52` : `LoadBerryFixGraphics` n'effectue aucune borne sur `idx` avant `sBerryFixGraphics[idx]`; si elle est réactivée ou appelée avec une valeur externe, elle peut lire hors du tableau de six scènes.
- Moyenne — `src/berry_fix_graphics.c:66-96` : les échecs de création des handles ou d'allocation temporaire sont silencieux; la fonction continue avec une tilemap/feuille invalide ou un pointeur nul et configure tout de même `Gfx_SetLayer`/palette.

## 5. Oublis & parties incomplètes
- Haute — `src/berry_fix_graphics.c:7,41` : fichier entier dupliqué et fonction entièrement `UNUSED`; la voie active est dans `BerryFix_SetScene` de `berry_fix_program.c`, donc cette implémentation GFX moderne ne reçoit aucun appel actif.
- Faible — `src/berry_fix_graphics.c:12-39` : la table duplique les six entrées indexées de `berry_fix_program.c:150-181` sans lien/symbole partagé ni garde compile-time contre dérive d'assets/scènes.

## 6. Code bizarre / à revoir
- Faible — `src/berry_fix_graphics.c:58-64` : les deux handles statiques locaux sont reconstruits/détruits à chaque invocation, avec état caché dans la fonction au lieu d'une structure de ressources gérée avec le reste Berry Fix.
