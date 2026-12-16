# `front_pic_anims.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/front_pic_anims.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le fichier reste surtout issu de la base `pokeemerald`, mais le tableau d’index doit être recoupé avec les 1255 espèces/formes ajoutées par le fork; aucune entrée moderne dédiée n’a été ajoutée ici.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Ce fichier contient les commandes d’animation des sprites Pokémon vus de face en combat, puis expose `gMonFrontAnimsPtrTable[]`. Chaque espèce historique est reliée à une suite de frames 0/1 avec durées, flips ou boucles. Ces données contrôlent les respirations et clignements du sprite frontal pendant les écrans de battle et les écrans qui utilisent les portraits Pokémon.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:321` inclut cette table dans les données globales. Les loaders utilisent `gMonFrontAnimsPtrTable[species]` dans `src/trainer_pokemon_sprites.c:280-281`, `src/pokemon.c:4826-4831`, `src/reshow_battle_screen.c:234,270` et `src/battle_gfx_sfx_util.c:1024-1028`.
- **Structures & état global :** les tableaux sont des `static const union AnimCmd` suivis de pointeurs `const union AnimCmd *const`; le tableau global est déclaré `const union AnimCmd *const *const gMonFrontAnimsPtrTable[]`. Les macros `SINGLE_ANIMATION(name)` et `DOUBLE_ANIMATION(name)` dans `src/data/pokemon_graphics/front_pic_anims.h:4810-4823` construisent les listes contenant la frame générale puis une ou deux animations spécifiques.
- **Fonctions clés :** aucune fonction n’est définie dans le fichier. `SINGLE_ANIMATION` et `DOUBLE_ANIMATION` sont des macros de données. Les consommateurs utilisent surtout `StartSpriteAnim()` puis le moteur lit `sprite->anims[sprite->animNum][sprite->animCmdIndex]` dans `src/sprite.c:1392-1442`.
- **Interactions avec le reste du dépôt :** dépend des constantes `SPECIES_*` et des commandes `ANIMCMD_FRAME/END/JUMP/LOOP` définies ailleurs dans le moteur sprite. Produit les pointeurs d’animation consommés par les templates frontaux dans `trainer_pokemon_sprites.c` et les templates multi-usage de `pokemon.c`.

```mermaid
flowchart LR
  Species[SPECIES_*] --> Table[front_pic_anims.h]
  Table --> Template[SpriteTemplate.anims]
  Template --> Sprite[Sprite créé]
  Sprite --> Engine[sprite.c: ContinueAnim]
```

## 4. Défauts, bugs & risques techniques
- Critique — seules 440 entrées historiques sont initialisées dans `gMonFrontAnimsPtrTable`; les IDs modernes 412–1666 n’ont aucune entrée dédiée dans `src/data/pokemon_graphics/front_pic_anims.h:5255-5697`. Comme le tableau est agrandi implicitement jusqu’à `SPECIES_UNOWN_QMARK`, les espèces modernes reçoivent un pointeur initialisé à zéro par l’agrégat C, donc `sCreatingSpriteTemplate.anims = NULL` dans `src/trainer_pokemon_sprites.c:280-281` puis les fonctions de sprite peuvent déréférencer `sprite->anims` lors de `ContinueAnim` dans `src/sprite.c:1397-1442`.
- Critique — les formes modernes peuvent indexer `gMonFrontAnimsPtrTable[]` directement dans `src/pokemon.c:4829-4831` ou dans les transformations, sans garde locale ni fallback vers une animation générale. Un pointeur nul peut être affecté au sprite au lieu d’une animation valide.
- Faible — aucune vérification `_Static_assert` ne garantit que chaque `SPECIES_*` inférieur à `NUM_SPECIES` possède une liste d’animation dédiée.

## 5. Oublis & parties incomplètes
- Critique — aucune animation frontale moderne n’est définie pour Torterra, Sprigatito, Pecharunt ou les autres 1255 IDs modernes/formes. Le fichier s’arrête aux espèces historiques jusqu’à Chimecho puis aux Unown historiques dans `src/data/pokemon_graphics/front_pic_anims.h:5255-5697`.
- Critique — aucune entrée fallback moderne pointe vers `gAnims_MonPic` ou vers une animation générale sûre. Cette absence est distincte de la table de pixels frontale: elle peut survivre comme tableau de pixels tout en conservant un pointeur d’animation nul.

## 6. Code bizarre / à revoir
- Moyenne — le tableau contient 440 initialisateurs explicites, puis s’étend artificiellement jusqu’aux IDs Unown à cause d’initialisateurs désignés plus élevés. Les trous modernes sont invisibles dans l’écriture du tableau mais deviennent des pointeurs nul implicites.
- Faible — les deux macros `SINGLE_ANIMATION`/`DOUBLE_ANIMATION` sont utilisées comme générateurs de données sans macro de garantie que tous les noms `sAnim_*_1` référencés existent réellement dans la table.
