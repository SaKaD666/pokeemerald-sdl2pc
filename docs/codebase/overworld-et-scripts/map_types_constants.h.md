# `map_types.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/map_types.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non — aucune modification fonctionnelle visible face à `origin/battle`; l'historique vérifié ne montre que la synchronisation avec Pokémon FireRed et la documentation progressive des noms.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header définit deux familles utilisées dans les métadonnées de cartes: les catégories physiques/logiques des maps (`town`, `city`, `route`, underground, underwater, indoor, secret base, etc.) et les scènes de combat associées à certaines cartes (gymnases, Team Magma/Aqua, Elite Four, Frontier).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Chaque `map.json` fournit `map_type` et `battle_scene`; les outils génèrent les headers de carte et `gMapHeader.mapType`/`battleType`. `src/overworld.c:1500-1544` classe les cartes pour les règles d'extérieur/intérieur, Fly/téléportation et récupère la scène de combat.
- **Structures & état global :** `mapType` est un `u8` dans `struct MapHeader` (`include/global.fieldmap.h:191`) et `battleType` contient la scène de combat correspondante. Les macros fournissent les ordinals stockés dans ces champs et comparés partout dans le dépôt.
- **Fonctions clés :** `IsMapTypeOutdoors()` inclut route, town, underwater, city et ocean route; `Overworld_MapTypeAllowsTeleportAndFly()` autorise seulement route, town, ocean route et city; `IsMapTypeIndoors()` couvre indoor et secret base. `battle_bg.c` utilise les scènes pour choisir les fonds de combat.
- **Interactions avec le reste du dépôt :** Les map types sont consommés par `overworld.c`, `day_night.c`, `battle_setup.c`, `battle_script_commands.c`, `bike.c`, `fldeff_flash.c`, `secret_base.c`, `field_control_avatar.c` et les effets de champ. Les scènes alimentent `battle_bg.c`, les backgrounds de combat et les données de map JSON.

```mermaid
flowchart LR
    A[map.json map_type/battle_scene] --> B[MapHeader.mapType/battleType]
    B --> C[IsMapTypeOutdoors]
    B --> D[AllowsTeleportAndFly]
    B --> E[IsMapTypeIndoors]
    B --> F[Scene Battle BG]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les familles sont des ordinals u8 compatibles avec les champs des headers générés.

## 5. Oublis & parties incomplètes
- `MAP_TYPE_UNKNOWN` 7 est déclaré comme non utilisé par une map, et aucune utilisation visible de ce symbole n'a été trouvée hors des tables de transition Flash (`src/fldeff_flash.c:54,62`) et du catalogue lui-même. Ce n'est pas un stub actif, mais une valeur historique réservée par la transition underwater/underground.

## 6. Code bizarre / à revoir
- Faible — `MAP_TYPE_NONE` 0 et `MAP_TYPE_UNKNOWN` 7 portent des significations différentes malgré les deux formes `none/unknown` (`include/constants/map_types.h:4-12`). Aucun type 0 n'est apparemment utilisé pour désigner une carte réelle; ces valeurs ont surtout des rôles historiques/réservés.
