# `pokemon_icon.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokemon_icon.h`, `src/pokemon_icon.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — la table est patchée depuis la ROM native et étendue avec de nombreux icons/palettes modernes; plusieurs entrées sont fallback ou remplies depuis les assets GBA.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair construit et anime les mini-icônes de Pokémon utilisées dans les listes de partie, stockage, résumé, Pokédex et écrans de sélection. Il fournit aussi les palettes et le choix de forme Unown/Deoxys.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les fonctions sont appelées par les écrans depuis des parties, stockage, menus et battle scripts. `CreateMonIcon` normalise l’espèce avec `GetMonIconPtr`, choisit une palette puis appelle `CreateMonIconSprite`: `src/pokemon_icon.c:3528-3553,3769-3794`.
- **Structures & état global :** `gMonIconTable[]` associe les espèces à des pointeurs tiles; `gMonIconPaletteIndices[]` associe chaque espèce à une palette; `gMonIconPaletteTable[]` contient les sprites palettes; l’état est chargé dans les palettes runtime.
- **Fonctions clés :** `GetIconSpecies` transforme Unown selon la personnalité et invalide les espèces hors plage via `INVALID_ICON_SPECIES`; `GetMonIconTiles` récupère les tiles et traite Deoxys; `UpdateMonIconFrame` avance les frames 32×32; les loaders/free gèrent les palettes du système sprite.
- **Interactions avec le reste du dépôt :** `RomGraphics_Init` patch `gMonIconTable` depuis l’offset Pokémon ROM: `src/platform/rom_graphics.c:295`. Les appelants incluent stockage, menus, trainer card, battle scripts et contest utilities.

```mermaid
flowchart LR
    A[Species/personality] --> B[GetIconSpecies]
    B --> C[gMonIconTable]
    C --> D[CreateMonIconSprite]
    D --> E[UpdateMonIconFrame]
    E --> F[Menu/party/storage]
```

## 4. Défauts, bugs & risques techniques
- Moyenne: plusieurs getters indexent directement leurs tables sans garde: `GetMonIconTiles`/`GetMonIconPaletteIndexFromSpecies` peuvent recevoir une espèce invalide avant que `CreateMonIcon` ait normalisé: `src/pokemon_icon.c:3688-3695,3718-3721`. Les variantes Safe/Valid existent, mais ne sont pas utilisées partout.
- Moyenne: `CreateMonIconNoPersonality` construit `.paletteTag` avec `gMonIconPaletteIndices[species]` avant toute normalisation locale: `src/pokemon_icon.c:3556-3569`. Une espèce hors plage peut donc être utilisée comme index palette avant `GetMonIconTiles`.
- Faible: `gMonIconTable[]` contient initialement beaucoup de `NULL` puis est patchée en SDL2; selon `RomGraphics_Init`, les assets modernes ajoutés après la plage GBA dépendent du patch/entrée disponible: `src/pokemon_icon.c:24-260`, `src/platform/rom_graphics.c:295`.

## 5. Oublis & parties incomplètes
- `SafeLoadMonIconPalette` est explicitement marquée unused: `src/pokemon_icon.c:3641-3650`.
- Certaines palettes/tables modernes peuvent être fallback/question-mark; le dernier historique ajoute des icons Gen 4–9 mais plusieurs entrées restent des fallback confirmés dans les commits précédent/suivant.

## 6. Code bizarre / à revoir
- `GetMonIconTiles` ajoute `0x400` à un pointeur icon pour sélectionner Deoxys Speed: `src/pokemon_icon.c:3690-3694`. C’est un hack offset dépendant du layout GBA/patch, difficile à vérifier comme données natives modernes.
