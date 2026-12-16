# `src/data/object_events/object_event_graphics.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/object_events/object_event_graphics.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — `INCGFX` remplace les inclusions historiques pour les assets PNG; le commit `901d60a36` neutralise les ressources field-effect en pointeurs NULL pour les charger depuis les ressources ROM du port.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est le catalogue des images 4bpp et des palettes des objets du monde. Il déclare les spritesheets des personnages, baies, objets, véhicules, Pokémon followers et nombreuses ressources accessoires utilisées par `ObjectEventGraphicsInfo`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** inclus depuis `src/event_object_movement.c:227`; les tableaux sont référencés par `object_event_graphics_info.h`, les pic tables, les field effects et les templates sprites.
- **Structures & état global :** principalement des tableaux `const u32` pour les tiles 4bpp et `const u16` pour les palettes `.gbapal`, dimensionnés implicitement par les macros `INCGFX_U32/U16`.
- **Fonctions clés :** aucune fonction locale. Les symboles sont consommés comme pointeurs dans `ObjectEventGraphicsInfo`, `SpriteFrameImage` et les tables de field effects.
- **Interactions avec le reste du dépôt :** liens avec les fichiers assets `graphics/object_events/pics/**` et `graphics/object_events/palettes/**`, les infos graphiques, les pic tables, les animations et les field effects.
- Vérification: 699 références `INCGFX_U32`, 36 `INCGFX_U16`, 734 chemins uniques vérifiés sans fichier PNG/PAL référencé manquant; le fichier couvre aussi le chargement des Pokémon followers et baies.

```mermaid
flowchart LR
    PNG[Assets graphics/*.png/.pal] --> INCGFX[INCGFX_U32/U16]
    INCGFX --> Pics[gObjectEventPic_*]
    INCGFX --> Pal[gObjectEventPal_*]
    Pics --> GraphicsInfo[ObjectEventGraphicsInfo]
    Pal --> GraphicsInfo
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/data/object_events/object_event_graphics.h:255-333`, symboles field-effect: 43 ressources sont déclarées comme pointeurs initialisés à NULL après la migration vers les données ROM. Aucun assignateur C actif n’est trouvé dans `src/` pour ces symboles. Si le loader SDL2/ROM ne les initialise pas, les field effects utilisant ces pointeurs reçoivent des images/palettes nulles.

## 5. Oublis & parties incomplètes
- Faible — `src/data/object_events/object_event_graphics.h:7-56,107,184-189,255-333`: le fichier conserve de nombreuses palettes Null, ressources `Unused`, fillers `sFiller` et pointeurs field-effect explicitement non chargés dans cette unité. Plusieurs sont des placeholders historiques, mais les pointeurs NULL doivent rester reliés à un chargeur external confirmé.

## 6. Code bizarre / à revoir
- Faible — `src/data/object_events/object_event_graphics.h:255-333`: les symboles field-effect sont mélangés avec les ressources object-event dans un même fichier; la migration les a remplacés par des pointeurs sans commentaire indiquant clairement le chargeur propriétaire.
