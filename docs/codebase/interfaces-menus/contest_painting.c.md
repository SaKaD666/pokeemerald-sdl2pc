# `contest_painting.c`

## 1. Carte d'identité
- **Fichiers :** `src/contest_painting.c`, `include/contest_painting.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — migration majeure vers les Gfx handles modernes: tilesheet, tilemap, couche BG0 et spritesheet OBJ remplacent les adresses VRAM fixes. Historique récent: `9277bf424`, `f99df6bd5`, `d124258444`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche la peinture d’un vainqueur Contest ou musée, avec cadre, Pokémon, palette, effet d’image, mosaïque d’entrée/sortie et légende. Il sert aussi à charger les données du gagnant depuis la sauvegarde et à restaurer le callback précédent à la sortie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowContestPainting` est appelée par `contest_util.c` puis active `CB2_ContestPainting`. `ShowContestPainting` progresse sur `gMain.state` pour arrêter les scanlines, initialiser les BG, les variables, la fenêtre, la peinture, la légende et finalement `CB2_HoldContestPainting`. Les boutons A/B déclenchent la fermeture via `CB2_QuitContestPainting`.
- **Structures & état global :** `gCurContestWinner`, `gCurContestWinnerSaveIdx`, `gCurContestWinnerIsForArtist`, `gContestPaintingWinner`, `gContestMonPixels`, `gContestPaintingMonPalette`, `gImageProcessingContext`, les handles `sContestPaintingBgTiles`, `sContestPaintingBgMap` et `sContestPaintingObjSheet`, plus les états statiques de mosaïque/fade/window.
- **Fonctions clés :** `SetContestWinnerForPainting` charge le gagnant depuis `gSaveBlock1Ptr`; `InitContestMonPixels` récupère palette/sprite; `_InitContestMonPixels` convertit les pixels 4bpp en une palette 16 couleurs 64×64; `DoContestPaintingImageProcessing` applique l’effet; `LoadContestPaintingFrame` construit la frame moderne; `PrintContestPaintingCaption` produit la légende; `CB2_QuitContestPainting` libère les ressources legacy.
- **Interactions avec le reste du dépôt :** appelé via `ShowContestPainting` dans `contest_util.c` et le scrcmd; dépend de `image_processing_effects.c`, `pokemon_icon.c`/tables Pokémon, `palette.c`, `bg.c`, `Gfx_*`, `window.c`, `text.c` et des données graphiques `picture_frame`.

```mermaid
flowchart TD
    A[ShowContestPainting] --> B[Init BG / fenêtre]
    B --> C[Charger gCurContestWinner]
    C --> D[Init palette + sprite Pokémon]
    D --> E[Appliquer effet d'image]
    E --> F[Créer tilesheet/ tilemap frame]
    F --> G[Afficher légende + mosaïque]
    G -->|A ou B| H[Fade / restauration callback]
```

## 4. Défauts, bugs & risques techniques
- **Allocations sans garde.** `AllocPaintingResources` déréférence directement les buffers retournés par `AllocZeroed` pour palette et pixels. `src/contest_painting.c:613-617`, symbole `AllocPaintingResources`. `InitContestPaintingWindow` alloue aussi un tilemap et ne vérifie pas le pointeur avant `SetBgTilemapBuffer`; `src/contest_painting.c:246-251`, symbole `InitContestPaintingWindow`.
- **Espèce Pokémon non bornée.** `CreateContestPaintingPicture` passe directement `gContestPaintingWinner->species` à `InitContestMonPixels`, puis indexe `gMonFrontPicTable[species]`, `gMonBackPicTable[species]` et les fonctions palette sans borne locale. `src/contest_painting.c:304-407,664-670`, symboles `InitContestMonPixels`/`CreateContestPaintingPicture`, structure `ContestWinner` dans `include/global.h:807-817`.
- **Catégorie Contest non bornée avant les tableaux.** `GetImageEffectForContestWinner` indexe ses branches sur `contestCategory`; `PrintContestPaintingCaption` indexe `sContestRankNames` et `sMuseumCaptions` sans garde locale contre une corruption de sauvegarde. `src/contest_painting.c:247-274,557-587`, symboles `PrintContestPaintingCaption`/`GetImageEffectForContestWinner`.

## 5. Oublis & parties incomplètes
- `InitContestPaintingVars(FALSE)` remet les variables à zéro mais est commentée « Never reached »; aucune autre instance de l’appel avec `FALSE` n’est identifiable. `src/contest_painting.c:280-294`, symbole `InitContestPaintingVars`.
- `sContestCategoryNames_Unused` est déclarée explicitement comme non utilisée. `src/contest_painting.c:72-79`.
- Les handles Gfx de peinture ne sont pas explicitement détruits dans `CB2_QuitContestPainting`; ils sont seulement détruits/recréés lors d’un nouvel affichage via `LoadContestPaintingFrame`/`DoContestPaintingImageProcessing`. `src/contest_painting.c:188-205,431-454,637-642`.

## 6. Code bizarre / à revoir
- `InitPaintingMonOamData` vérifie `ReserveOamSlots`, mais continue à utiliser l’état d’OAM même si la réservation échoue; après le test, `CreateContestPaintingPicture` poursuit vers `LoadContestPaintingFrame`. `src/contest_painting.c:551-571`, symbole `InitPaintingMonOamData`.
- Branche `contestWinnerId > 1` et branche `else` affectent exactement les mêmes coordonnées OAM (`x=88`, `y=24`) dans `InitPaintingMonOamData`. `src/contest_painting.c:558-568`.
- Le chargement moderne du cadre recrée les trois handles/sheets successivement dans les fonctions de création mais garde un état statique global sans suivi par le callback de sortie. `src/contest_painting.c:431-540,637-655`.
