# `metatile_behavior.c`

## 1. Carte d'identité
- **Fichiers :** `include/metatile_behavior.h`, `src/metatile_behavior.c`
- **Module :** `overworld-et-scripts`
- **Modifié dans le fork :** Oui/Non/Inconnu — la plage historique visible ne montre aucune modification substantielle du fork dans `git log -n 5`; le contenu central reste du code pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier expose les prédicats qui interprètent les identifiants de comportement des métatuiles. Il sert au collision/mouvement, aux rencontres sauvages, au surf, aux portes/warps, aux herbes, bases secrètes, ponts, rails, escaliers, courants et interactions des objets.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fonctions appelées en continu lors du déplacement du joueur, de l'update des ObjectEvents, des contrôles de terrain, des rencontres, des effets de terrain et des scripts. Elles reçoivent généralement une valeur issue de `MapGridGetMetatileBehaviorAt`.
- **Structures & état global :** `sTileBitAttributes` est une table `const u8[NUM_METATILE_BEHAVIORS]` utilisée pour les rencontres et la surfabilité. Elle encode `TILE_FLAG_HAS_ENCOUNTERS`, `TILE_FLAG_SURFABLE` et un ancien bit `TILE_FLAG_UNUSED` jamais lu hors initialisation.
- **Fonctions clés :** `MetatileBehavior_IsEncounterTile`/`IsLandWildEncounter`/`IsWaterWildEncounter` identifient les rencontres; `IsSurfableWaterOrUnderwater` et ses variantes gèrent l'eau; les fonctions IsJump/Walk/Slide/Current pilotent les mouvements forcés; les fonctions Door/Warp/Ladder/Escalator et bases secrètes identifient les interactions; `GetBridgeType` centralise les ponts.
- **Interactions avec le reste du dépôt :** Consommé massivement par `src/field_control_avatar.c`, `src/event_object_movement.c`, `src/overworld.c`, `src/battle_setup.c`, `src/item_use.c`, `src/field_effect_helpers.c` et les modules de scripts; dépend de `include/constants/metatile_behaviors.h`.

## 4. Défauts, bugs & risques techniques
- Risque confirmé de lecture hors borne: `MetatileBehavior_IsEncounterTile` et `MetatileBehavior_IsSurfableWaterOrUnderwater` indexent directement `sTileBitAttributes[metatileBehavior]` dans `src/metatile_behavior.c:135-140,280-285`. Pour `MB_INVALID == UCHAR_MAX` ou une métatile externe corrompue, le comportement de dépendance peut lire hors table. Aucun garde `metatileBehavior < NUM_METATILE_BEHAVIORS` n'est présent.
- `MetatileBehavior_IsUnionRoomWarp` réutilise `MB_BRIDGE_OVER_OCEAN` au lieu de son comportement nominal dans `src/metatile_behavior.c:1142-1149`; c'est un alias historique explicite, mais toute nouvelle métatile utilisant le même comportement sera traitée comme warp Union Room.

## 5. Oublis & parties incomplètes
- `TILE_FLAG_UNUSED` est explicitement déclaré comme « set but never read » dans `src/metatile_behavior.c:5-7`; il ne participe à aucun prédicat actif.
- `MetatileBehavior_IsATile` retourne toujours TRUE dans `src/metatile_behavior.c:130-133` et sert comme prédicat terminal dans `sGroundEffectFuncs` de `src/event_object_movement.c:8354-8359`; son nom est trompeur et son comportement est un fallback historique.
- Plusieurs fonctions sont commentées `unused` ou dupliquées; voir section suivante.

## 6. Code bizarre / à revoir
- `MetatileBehavior_IsLongGrass_Duplicate` duplique `MetatileBehavior_IsLongGrass` dans `src/metatile_behavior.c:1380-1386`, sans différence de comportement.
- `MetatileBehavior_IsUnionRoomWarp` contient un commentaire « re-used for some reason » dans `src/metatile_behavior.c:1142-1149`, ce qui documente un alias de comportement mais pas une nomenclature robuste.
- Le fichier contient 144 fonctions très similaires, ce qui le rend volumineux mais reflète la API historico-domaines du moteur; un déplacement vers des tables plus complètes serait possible mais pourrait modifier le comportement actuel.
