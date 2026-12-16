# `trainer_card.c`

## 1. Carte d'identité
- **Fichiers :** `src/trainer_card.c`, `include/trainer_card.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — restauration du verrou VBlank/HBlank à la fermeture avec `SetVBlankHBlankCallbacksToNull()`, migration wide du flip via offsets `CARD_VIEW_OFFSET_X/Y` et adaptation du chargement graphique.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche la Trainer Card locale ou reçue en lien/Union Room. Il assemble les informations du joueur — nom, ID, argent, Pokédex, temps, profile Easy Chat, badges, étoiles, statistiques link, Tower, concours, trades, Berry Crush, Union Room — puis anime le flip recto/verso avec HBlank/scaline effects.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ShowPlayerTrainerCard()` est appelé depuis le menu START/Frontier Pass et alloue `sData`; `ShowTrainerCardInLink()` ouvre une carte distante. Après initialisation par états, `CB2_TrainerCard()` exécute les tâches/sprites et les entrées mainState.
- **Structures & état global :** `gTrainerCards[4]` conserve les cartes générées pour les joueurs link. `sData` contient l’état de page/flip, carte courante, buffers texte/tilemap/tiles, badges, stickers, icônes et callbacks. `TrainerCard` expose les données liées entre jeux Emerald/Ruby/FRLG.
- **Fonctions clés :** `TrainerCard_GenerateCardForPlayer()` construit les données locales; `SetPlayerCardData()` lit sauvegarde/game stats; `LoadCardGfx()` décompresse les faces et badges par états; `PrintAllOnCardFront/Back()` imprime les pages; `FlipTrainerCard()`/les tâches flip font l’animation HBlank; `CloseTrainerCard()` rend le callback enregistré et libère les fenêtres/état.
- **Interactions avec le reste du dépôt :** appelants menu START, Frontier Pass, Union Room/cable club; dépendance save, Pokedex, Easy Chat, Money, game stats, battle frontier, trainer Pokémon sprites, icon palettes, scanline effects et link player data.

```mermaid
flowchart TD
  A[START / Union / Link] --> B[ShowPlayer/ShowTrainerCardInLink]
  B --> C[Alloc sData + generate/card copy]
  C --> D[CB2_InitTrainerCard states]
  D --> E[Load BG/windows/gfx/text]
  E --> F[CB2_TrainerCard input]
  F -->|L/R/A| G[FlipTrainerCard]
  G --> H[HBlank flip task]
  H --> F
  F -->|Close| I[Palette fade]
  I --> J[CloseTrainerCard]
  J --> K[saved callback]
```

## 4. Défauts, bugs & risques techniques
- **Critique — `src/trainer_card.c:1805,1824` — `ShowPlayerTrainerCard`, `ShowTrainerCardInLink` :** `sData` est alloué avec `AllocZeroed()` puis plusieurs champs/callbacks sont déréférencés sans vérifier le retour; une pénurie heap peut casser tout l’initialiseur avant les callbacks.
- **Moyenne — `src/trainer_card.c:370-375` — `CloseTrainerCard` :** le callback est restauré puis `sData` est libéré après `SetMainCallback2()`, mais le commentaire indique une dépendance précise à l’annulation VBlank/HBlank pour éviter l’UAF; l’ordre reste sensible aux callbacks qui rappellent immédiatement l’écran.
- **Faible — `src/trainer_card.c:1401-1435` — flip HBlank :** les divisions sont effectuées avec `cardHeight` calculé; les transitions doivent rester strictement `cardTop/cardBottom` dans les limites GBA/wide. Le code inclut le commentaire explicitement que la hauteur ne doit pas devenir zéro.

## 5. Oublis & parties incomplètes
- `src/trainer_card.c:174` conserve `sUnused_Pal[]` chargé depuis `graphics/trainer_card/unused.pal` sans appel actif.
- `src/trainer_card.c:60-61,834-835` contient `unused_E`/`unused_F`, initialisés explicitement mais sans lecteur identifié.
- `include/trainer_card.h:42` conserve `unused` dans `struct TrainerCard`, sans rôle de données link/local documenté dans ce fichier.

## 6. Code bizarre / à revoir
- **Faible — `src/trainer_card.c:814-825` — copie cross-version :** `CopyTrainerCardData()` utilise des tailles historiques `0x60`/`0x38` au lieu d’un copier typé champ par champ, dépendant de layouts précis et de l’ordre des structures.
- **Faible — `src/trainer_card.c:1390-1460,1510-1565` — flip scanline :** l’animation conserve des variables temporaires `r5/r10/r6/var_24` et des offsets fixes hérités de l’implémentation GBA; elle est correcte mais opaque pour le portage wide.
- **Faible — `src/trainer_card.c:1831-1862` — sélection de carte par version :** plusieurs branches `FRLG/EMERALD/RS` mélangent `gGameVersion`, `isHoenn`, `CARD_TYPE` et champs alloués Union Room; les invariants sont centralisés mais fragiles lors de cardes link hybrides.
