# `field_effect_object_template_pointers.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/field_effects/field_effect_object_template_pointers.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Modifié — les externs ont été complétés historiquement pour fiabiliser l’édition du lien, mais aucune logique SDL2 spécifique n’est visible dans ce fichier.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier expose la table `gFieldEffectObjectTemplatePointers[]`, qui associe les 37 IDs `FLDEFFOBJ_*` aux `struct SpriteTemplate` des effets visuels de terrain. Il relie donc l’overworld aux sprites d’ombrage, herbe, éclaboussures, traces, déguisements, bulles et événements graphiques spéciaux.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus dans `src/event_object_movement.c:486` avec les autres tables d’object-events; les appelants indexent directement la table lors de la création de sprites d’effets.
- **Structures & état global :** 37 déclarations `extern const struct SpriteTemplate`; `gFieldEffectObjectTemplatePointers[FLDEFFOBJ_*]` contient exactement 37 pointeurs; les définitions sont dans `src/data/field_effects/field_effect_objects.h`.
- **Fonctions clés :** la table est consultée par `CreateSpriteAtEnd`/`CreateSprite` dans `field_effect.c`, `field_effect_helpers.c`, `fldeff_misc.c`, `faraway_island.c` et `event_object_movement.c`; elle ne contient ni allocation ni logique d’exécution.
- **Interactions avec le reste du dépôt :** les indices viennent de `include/constants/field_effects.h:67-103`; les templates sont définis dans `src/data/field_effects/field_effect_objects.h`; `event_object_movement.c:486` inclut cette table au chargement des données d’object-events.

```mermaid
flowchart LR
    A[FLDEFFOBJ_* ID] --> B[gFieldEffectObjectTemplatePointers]
    B --> C[SpriteTemplate pointer]
    C --> D[field_effect.c / helpers]
    C --> E[event_object_movement.c]
    C --> F[fldeff_misc.c / faraway_island.c]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Les indices `FLDEFFOBJ_UNUSED_*` portent toujours des noms historiques mais restent associés à des templates réels: `src/data/field_effects/field_effect_object_template_pointers.h:57-59`, définis dans `src/data/field_effects/field_effect_objects.h:713-777`. Ils sont néanmoins appelés explicitement par `field_effect_helpers.c:909-941`, donc ils ne sont pas des pointeurs vides malgré leur nomenclature.
