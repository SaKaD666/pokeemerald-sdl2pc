# `abilities.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/text/abilities.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Oui — le fork ajoute les capacités de génération 4 à 9, élargit les IDs et fournit les noms/descriptions jusqu’à l’ID 320; deux slots restent explicitement anonymes.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier contient les noms affichés et les descriptions de toutes les capacités référencées par le moteur. Ces données alimentent l’écran résumé, les messages de combat, l’en-tête ROM et les outils externes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Chargé statiquement avec le reste du binaire. `gAbilityNames` est déclaré dans `include/battle_main.h:88` et utilisé par `pokemon_summary_screen.c:3520`, `battle_message.c:2513-2525,2846` et `rom_header_gf.c:154-155`. Les descriptions sont consultées par `pokemon_summary_screen.c:3526`.
- **Structures & état global :** `gAbilityNames[ABILITIES_COUNT][ABILITY_NAME_LENGTH+1]` contient 321 chaînes de capacité; `gAbilityDescriptionPointers[ABILITIES_COUNT]` contient 321 pointeurs vers les descriptions statiques. `ABILITIES_COUNT` vaut 321 dans `include/constants/abilities.h:327` et `ABILITY_NAME_LENGTH` vaut 12 dans `include/constants/global.h:114`.
- **Fonctions clés :** Les descriptions sont définies comme tableaux statiques `const u8`; les tables désignées relient chaque `ABILITY_*` à son nom et à son pointeur. L’index peut également être transporté dans les messages combat via `gLastUsedAbility` ou `sBattlerAbilities`.
- **Interactions avec le reste du dépôt :** Dépend des constantes de `include/constants/abilities.h`, des macros `_()` de chaînes, de `include/battle_main.h` pour les déclarations externes; consommé par résumé Pokémon, messages combat, en-tête ROM et systèmes IA.

```mermaid
flowchart LR
    A[include/constants/abilities.h] --> B[ABILITIES_COUNT / ABILITY_*]
    B --> C[gAbilityNames]
    B --> D[gAbilityDescriptionPointers]
    C --> E[pokemon_summary_screen.c]
    C --> F[battle_message.c]
    D --> E
    C --> G[rom_header_gf.c]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/text/abilities.h:646-648,660-665,700-701,718-719`, symboles `ABILITY_314`, `ABILITY_317`: ces capacités modernes possèdent des noms « ------- » et les descriptions génériques « No special ability. »/texte placeholder, donc elles ne disposent pas d’identité fonctionnelle ou textuelle vérifiée.
- Faible — `src/data/text/abilities.h:700-728`, symboles capacités 312–320: plusieurs capacités récemment ajoutées portent des descriptions fonctionnellement approximatives ou certaines restent non implémentées, par exemple `ABILITY_AURA_GUARD` décrit « Unimplemented. »; cela correspond à une couverture incomplète plutôt qu’à une corruption de table.

## 5. Oublis & parties incomplètes
- `ABILITY_314` et `ABILITY_317` sont uniquement des noms constants numériques dans `include/constants/abilities.h:315,318`, sans noms naturels dans `gAbilityNames`.
- Plusieurs identifiants modernes peuvent avoir une implémentation battle absente même si leur texte existe; `[À VÉRIFIER : implémentations réelles de chaque capacité 312–320 dans src/battle_*]`.

## 6. Code bizarre / à revoir
- `ABILITY_314`, `ABILITY_317`, `ABILITY_PIERCING_DRILL`, `ABILITY_DRAGONIZE`, `ABILITY_EELEVATE`, `ABILITY_MEGA_SOL`, `ABILITY_FIRE_MANE` et `ABILITY_SPICY_SPRAY` ressemblent à des ajouts fork ou personnalisés, et leurs descriptions/noms doivent être distingués des capacités officielles Generation 4–9 pour éviter une future confusion de couverture.
