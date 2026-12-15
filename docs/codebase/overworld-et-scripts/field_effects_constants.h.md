# `include/constants/field_effects.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/field_effects.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout de `FLDEFF_EMOTE` comme alias de `FLDEFF_QUESTION_MARK_ICON` pour les émotes des followers Pokémon. Renommages historiques `POKEBALL` vers `POKEBALL_TRAIL`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce header définit les identifiants des effets de terrain, des sprites d'objets associés et des tags de palette. Ces valeurs relient les scripts de mouvement, `FieldEffectStart`, la table `gFieldEffectScriptPointers` et les templates de sprites pour les effets de herbe, eau, traces, déplacements, warp, base secrète et émotes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts utilisent `FLDEFF_*` dans les commandes `fieldeffect`/`waitfieldeffect`; `FieldEffectStart` transforme l'identifiant en index dans `gFieldEffectScriptPointers`; les scripts appelés chargent palettes/tiles et invoquent les callbacks C.
- **Structures & état global :** les constantes indexent `gFieldEffectScriptPointers`, `gFieldEffectArguments[]` et `sActiveList[]` dans `field_effect.c`, ainsi que les tableaux `FLDEFFOBJ_*` dans `field_effect_helpers.c`.
- **Fonctions clés :** aucune fonction. `FLDEFF_*` sélectionne les scripts d'effet, `FLDEFFOBJ_*` sélectionne les modèles graphiques d'objet, `FLDEFF_PAL_TAG_*` nomme les palettes chargées.
- **Interactions avec le reste du dépôt :** [`field_effect.c`](./field_effect.c.md) exécute les scripts, `field_effect_helpers.c` crée les sprites, les modules `fldeff_*` démarrent les mouvements, `data/field_effect_scripts.s` fournit le tableau de pointeurs et les scripts followers utilisent `FLDEFF_EMOTE`.

```mermaid
flowchart LR
    A[Script / fldeff module] --> B[FLDEFF_* id]
    B --> C[gFieldEffectScriptPointers]
    C --> D[Field effect bytecode]
    D --> E[FLDEFFOBJ_* sprite]
    D --> F[FLDEFF_PAL_TAG_* palette]
    E --> G[Sprite callback]
```

## 4. Défauts, bugs & risques techniques
- **Faible — collision d'identifiant entre question mark et emote** (`include/constants/field_effects.h:33-38`) : `FLDEFF_QUESTION_MARK_ICON` et `FLDEFF_EMOTE` valent tous deux `33`. La table ne contient qu'un seul slot, donc les scripts followers doivent compter sur le même script/base que les icônes historiques; cela fonctionne comme alias mais rend toute branche conditionnelle par ID impossible.

## 5. Oublis & parties incomplètes
- `FLDEFF_UNUSED_*`, `FLDEFF_NOP_47` et `FLDEFF_NOP_48` sont conservés avec des entrées historiques (`include/constants/field_effects.h:19-21,47-48`; `data/field_effect_scripts.s:27-29,54-55`). Ils restent des slots NOP ou sans effet actif confirmés plutôt que des remplacements libres; réutiliser ces IDs risquerait de modifier les ordinals de toutes les entrées suivantes.

## 6. Code bizarre / à revoir
- Les IDs sont des ordinals stricts dans un tableau écrit à la main (`data/field_effect_scripts.s:8-74`). L'ajout de l'alias 33 ne déplace pas les indices suivants, mais toute insertion ou suppression au milieu doit être synchronisée entre ce header, le tableau de pointeurs et les scripts.
