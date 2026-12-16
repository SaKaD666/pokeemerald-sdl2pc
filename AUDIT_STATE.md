# État d'audit

## Prochain audit recommandé
- **Cible exacte :** `include/constants/item_effects.h` (module Combat et Pokémon)
- **Pourquoi :** après les constantes de poche objets, c'est la prochaine constante objets non audité directement liée à `gItems` et aux effets d'objet.
- **Premier point à vérifier :** les plages d'effets ITEM_EFFECT_*, les IDs de modification de stat et les usages actifs dans `src/item.c`.
