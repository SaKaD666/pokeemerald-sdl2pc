# `secret_bases.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/secret_bases.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Modifié — aucune différence détectée avec `origin/battle`; l'historique vérifié concerne surtout la documentation du fichier et la prolongation de son catalogue.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header catalogue les six types d'emplacements de bases secrètes et les 24 emplacements physiques du jeu. Il encode aussi les 1–3 ou 1–4 emplacements extérieurs de chaque map et convertit un ID de base en offset dans la table de positions d'entrée.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les constantes servent à nommer les entrées de `sSecretBaseEntrancePositions` dans `src/secret_base.c:111-135` et à convertir les IDs courants via `SECRET_BASE_ID_TO_GROUP()` dans `src/secret_base.c:414,490`.
- **Structures & état global :** Aucun état runtime propre au header. `SECRET_BASE_GROUP(idx)` calcule un offset de 4 octets; chaque groupe contient map number, warp ID, X du PC et Y du PC. `SECRET_BASE_ID_TO_GROUP(baseId)` utilise `baseId / 10` selon la convention décrite dans le header.
- **Fonctions clés :** Aucune fonction n'est déclarée. Les macros fournissent les IDs des types, les IDs des emplacements, les offsets de groupe et `NUM_SECRET_BASE_GROUPS = 24`.
- **Interactions avec le reste du dépôt :** Les types 1–6 sont utilisés avec les metatiles de base secrète. Les IDs sont associés aux layouts `LAYOUT_SECRET_BASE_*`, aux maps `MAP_SECRET_BASE_*` et à `gSaveBlock1Ptr->secretBases`/registres. `src/secret_base.c` est le consommateur central.

```mermaid
flowchart LR
    A[Secret base ID 1..233] --> B[SECRET_BASE_ID_TO_GROUP]
    B --> C[Offset 0..92 dans sSecretBaseEntrancePositions]
    C --> D[mapNum / warpId / PC X / PC Y]
    E[SECRET_BASE_* type 1..6] --> F[Metatile entrance type]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte. Les offsets sont des entiers arithmétiques petits et correspondent aux entrées quadruples de la table.

## 5. Oublis & parties incomplètes
Rien à signaler. Les 24 groupes sont tous présents dans `sSecretBaseEntrancePositions`, avec une taille exacte de `NUM_SECRET_BASE_GROUPS * 4`.

## 6. Code bizarre / à revoir
- Faible — les IDs d'emplacements sont des nombres historiques encodés en décimal (`xxx1_1`, `xxx1_2`, etc.); l'enregistrement du map et du slot est implicite par les dizaines/unités plutôt que par des enums séparés (`include/constants/secret_bases.h:11-20,22-167`). Cette convention est compacte mais fragile pour ajouter un emplacement hors du système de 10 slots par map.
