# `include/constants/field_specials.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/field_specials.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — historique pret: ajout des résultats `DEOXYS_ROCK_*` lors du nettoyage des fonctions de champ. Le reste provient de la base historique synchronisée avec le port.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header regroupe les constantes numériques utilisées par plusieurs spécialistes de terrain: lieux du PC et du S.S. Tidal, états de trajet du ferry, identifiants de menus déroulants, étages du grand magasin, membres du Lilycove Fan Club et états de l'interaction du rocher Deoxys.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts chargent ces constantes dans `VAR_0x8004–0x8007`, comparent `VAR_RESULT`, sélectionnent des éléments de menu ou choisissent des branches de carte; `field_specials.c` traduit les constantes en tâches, menus et transitions.
- **Structures & état global :** aucune structure définie ici. Les familles pilotent des variables script, des indices de tableaux locaux et des états de sauvegarde/menus.
- **Fonctions clés :** aucune fonction. Les familles importantes sont les lieux PC/Tidal, les ordinals `SCROLL_MULTI_*`, les étages de magasin, les compteurs membres du Fan Club et `DEOXYS_ROCK_*`.
- **Interactions avec le reste du dépôt :** [`field_specials.c`](./field_specials.c.md) utilise les menus, le Tidal, le Fan Club et Deoxys; `script_menu.c`/`region_map.c`/`field_special_scene.c` utilisent certaines familles; les scripts dans `SSTidal*`, Lilycove, le Département Store et `BirthIsland_Exterior` font les comparaisons de runtime.

```mermaid
flowchart LR
    A[Script / data.specials] --> B[Constante field_specials]
    B --> C{Famille}
    C --> D[field_specials.c]
    C --> E[script_menu / region_map]
    C --> F[goto/switch script]
    D --> G[Menu, tâche ou transition]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler pour le header: les principales familles possèdent des consommateurs visibles dans `field_specials.c` ou les scripts associés.

## 6. Code bizarre / à revoir
- Le fichier mélange plusieurs domaines indépendants — PC, ferry, menus, étages, Fan Club et Deoxys — dans un seul catalogue sans espaces de noms C (`include/constants/field_specials.h:4-87`). Les préfixes évitent la plupart des collisions, mais l'échelle globale rend les modifications faciles à localiser dans le mauvais groupe.
