# `pointillism_points.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pointillism_points.h`
- **Module :** Données et assets
- **Modifié dans le fork :** Inconnu comme ajout? Le dépôt d’origine historique montre seulement le déplacement de la table vers `src/data/`; aucune modification SDL2 fork dédiée n’est visible dans les 5 derniers commits du chemin.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier fournit les 3200 points précalculés utilisés par l’effet de peinture « pointillism » appliqué aux Canvas contest. Chaque entrée encode une position 64×64 et des paramètres d’altération couleur sur trois octets.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/image_processing_effects.c:56` inclut ce header. Quand `ApplyImageProcessingEffects` reçoit `IMAGE_EFFECT_POINTILLISM`, `ApplyImageEffect_Pointillism` parcourt toute `sPointillismPoints[]`: `src/image_processing_effects.c:171-175`.
- **Structures & état global :** `sPointillismPoints[][3]` est statique et contient les coordonnées `x,y` dans les deux premiers octets. Le troisième octet encode delta, type de couleur et orientation avec les macros `GET_POINT_*`: `src/data/pointillism_points.h:1-7`.
- **Fonctions clés :** `PT(x,y,delta,colorType,offsetDownLeft)` encode le troisième octet avec `(delta << 3) | (colorType << 1) | offsetDownLeft`: `src/data/pointillism_points.h:5`. `AddPointillismPoints` décode ce champ, construit jusqu’à 6 pixels voisins et modifie les composantes RGB selon le type: `src/image_processing_effects.c:406-500`.
- **Interactions avec le reste du dépôt :** le fichier est consommé uniquement par `src/image_processing_effects.c`; cet module est appelé depuis le rendu des concours, notamment `src/contest_painting.c`, qui fournit la taille/canvas via `struct ImageProcessingContext`.

```mermaid
flowchart LR
    A[src/data/pointillism_points.h] --> B[AddPointillismPoints]
    B --> C[Decode coords/delta/type]
    C --> D[Canvas 64x64]
    D --> E[Peinture Contest]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale et vérification des 3200 entrées: les coordonnées restent dans 0–63, les deltas sont 2–6, les types couleur sont 0–3, et les dimensions correspondent à `MAX_DIMENSION 64`.

## 5. Oublis & parties incomplètes
Rien à signaler. La table est complète dans les limites de son format.

## 6. Code bizarre / à revoir
- Les coordonnées ont des répétitions légitimes; l’audit a trouvé 776 groupes de coordonnées répétés sur 3200 entrées, sans information indiquant qu’elles devraient être uniques.
