# `pokemon_animation.c`

## 1. Carte d'identité
- **Fichiers :** `include/pokemon_animation.h`, `src/pokemon_animation.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui/partiel — adaptation SDL2 récente de `SetAffineData` pour sortir immédiatement si le sprite n’est pas affine, afin d’éviter l’accès à une matrice invalide.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce pair fournit les animations d’apparition du Pokémon: mouvements du sprite frontal de combat/résumé et mouvements du sprite arrière selon la nature. Il centralise les callbacks d’animation et les variants rapides/lentes associées aux sets arrière.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `pokemon.c` appelle les lanceurs depuis les animations frontales/résumé/arrière à `src/pokemon.c:8159-8201`. `Task_HandleMonAnimation` initialise les données du sprite puis assigne le callback choisi.
- **Structures & état global :** `struct PokemonAnimData` conserve delay/speed/runs/rotation/data; `sAnims[MAX_BATTLERS_COUNT]` contient l’état des battlers; `sSpeciesToBackAnimSet[]` mappe les espèces vers un set arrière; `sBackAnimationIds[]` mappe un set + variante nature vers un ID `ANIM_*`.
- **Fonctions clés :** `GetSpeciesBackAnimSet` lit le set arrière, `LaunchAnimationTaskForFrontSprite` démarre une task pour l’ID frontal, `LaunchAnimationTaskForBackSprite` ajoute la variante nature, `StartMonSummaryAnimation` affecte directement le callback du résumé.
- **Interactions avec le reste du dépôt :** la table frontale est dans `src/pokemon.c:2662`; le pair utilise `sBackAnimNatureModTable`, les données nature et les sprites OAM. Les constantes sont déclarées dans `include/pokemon_animation.h`.

```mermaid
flowchart LR
    A[pokemon.c front/back species] --> B[pokemon_animation.c]
    B --> C[Task_HandleMonAnimation]
    C --> D[sMonAnimFunctions]
    D --> E[Sprite callback]
```

## 4. Défauts, bugs & risques techniques
- Moyenne: `GetSpeciesBackAnimSet(u16 species)` indexe directement `sSpeciesToBackAnimSet[species]` sans borne locale: `src/pokemon_animation.c:885-890`. Les appelants attendent une espèce valide, mais `BattleAnimateBackSprite` reçoit une espèce provenant du combat; une valeur étendue ou non valide pourrait dépasser la table.
- Moyenne: `StartMonSummaryAnimation` utilise `sMonAnimFunctions[frontAnimId]` sans validation: `src/pokemon_animation.c:935-940`. L’ID provient de `sMonFrontAnimIdsTable`, mais aucune garde ne vérifie les limites du dispatch callback.

## 5. Oublis & parties incomplètes
- Plusieurs entrées du dispatch sont marquées `// Unused`: `src/pokemon_animation.c:639-717`. Elles restent conservées pour la compatibilité/complétude historique sans référence active confirmée.
- `sDontFlip` et les commentaires indiquent que l’état résumé dépend d’une initialisation préalable implicite: `src/pokemon_animation.c:38,937-939`.

## 6. Code bizarre / à revoir
- `Task_HandleMonAnimation` réinitialise les `sprite->data[2..]` puis restaure battler/species après l’animation: `src/pokemon_animation.c:898-925`. Cela utilise fortement des slots partagés avec l’API sprite et doit rester aligné avec les callbacks, mais aucune documentation locale ne décrit leur contrat complet.
