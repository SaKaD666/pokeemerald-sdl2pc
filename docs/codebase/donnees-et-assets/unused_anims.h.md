# `unused_anims.h`

## 1. Carte d'identité
- **Fichiers :** `src/data/pokemon_graphics/unused_anims.h`
- **Module :** `donnees-et-assets`
- **Modifié dans le fork :** Oui — le fichier provient du dépôt pret mais la redécouverte/historique du fork l’a conservé tel quel; aucun fork n’a identifié d’usage actif.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier conserve une seconde bibliothèque d’animations Pokémon historiques explicitement marquée comme inutilisée et inconnue. Elle contient des commandes `ANIMCMD_FRAME/END`, 415 tableaux `sUnusedAnims_*` par espèce et une table `sUnusedAnimsTable[]` de 440 entrées. Aucun code externe ne pointe vers ces données dans l’état actuel.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/data.c:306` inclut ce header dans l’unité de données. Les symboles restent `static const`, donc ils sont internes à la compilation de `src/data.c` et ne peuvent pas être consommés par des fichiers `.c` externes.
- **Structures & état global :** le fichier contient 134 tableaux de frames nommés `sUnusedAnim_*[]`, 415 tableaux de pointeurs `sUnusedAnims_*[]` et `sUnusedAnimsTable[]` avec 440 entrées désignées jusqu’aux Unown historiques.
- **Fonctions clés :** aucune fonction n’est définie. Toutes les données sont construites avec `ANIMCMD_FRAME`/`ANIMCMD_END` et référencées seulement par la table locale `sUnusedAnimsTable`.
- **Interactions avec le reste du dépôt :** dépend de `sAnim_GeneralFrame0` et des constantes `SPECIES_*`. Aucune référence externe à `sUnusedAnimsTable`, `sUnusedAnim_*` ou `sUnusedAnims_*` n’a été trouvée avec `git grep`.

```mermaid
flowchart LR
  Species[SPECIES_*] --> UnusedTable[unused_anims.h:sUnusedAnimsTable]
  Frames[sUnusedAnim_*] --> UnusedPtrs[sUnusedAnims_*]
  UnusedPtrs --> UnusedTable
  UnusedTable -. aucune référence trouvée .-> X[Runtime]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut d’exécution confirmé: les tables ne sont référencées nulle part et sont donc mortes du point de vue du code actuel.
- Faible — l’inclusion dans `src/data.c:306` peut néanmoins conserver les données dans l’objet compilé si le compilateur ne les élimine pas; sur certains builds sans `-ffunction-sections/-fdata-sections`, ce fichier augmente inutilement la taille du binaire.

## 5. Oublis & parties incomplètes
- Rien à signaler pour des fonctions inachevées: le fichier ne contient que des commandes d’animation et tables historiques.
- Les espèces modernes 412–1666 n’ont aucune entrée dans `sUnusedAnimsTable`; ceci est cohérent avec son caractère historique/inutilisé mais aucun champ ne documente explicitement cette limite.

## 6. Code bizarre / à revoir
- Faible — le commentaire d’en-tête est typographique « unused and unkown » dans `src/data/pokemon_graphics/unused_anims.h:1`, sans équivalent plus précis pour l’origine ou le statut des frames.
- Faible — le fichier contient 1827 lignes pour une vaste duplication morte: 134 suites de frames, 415 pointeurs par espèce et une table finale de 440 entrées, sans marqueur build permettant de l’exclure ou de l’éliminer automatiquement.
