# `strings.c`

## 1. Carte d'identité
- **Fichiers :** `src/strings.c` (1829 lignes), `include/strings.h` (3032 lignes)
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (ajout des poches BetterBag dans `5055c623a` puis retrait de la poche PowerUp dans `ecd33b9b0`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Centralise les chaînes de caractères globales (`const u8 gText_*[]`) encodées via la macro `_()` (`charmap.txt`) pour les menus, l'écran titre, le sac (BetterBag), le Pokédex, les messages système et les placeholders d'expansion de texte. `include/strings.h` regroupe les déclarations `extern const u8` de ces chaînes ainsi que de nombreuses chaînes définies dans d'autres fichiers de données (`src/data/text/*`, `src/battle_message.c`, etc.).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Données statiques en lecture seule (`const u8[]`), compilées dans le binaire après prétraitement par `preproc` (`tools/preproc`) qui convertit les littéraux `_("...")` selon `charmap.txt`.
- **Structures & état global :** Aucune logique exécutable ni état mutable ; uniquement des tableaux `const u8` (avec `ALIGNED(4)` sur `gText_ExpandedPlaceholder_Empty` en `src/strings.c:6`).
- **Interactions avec le reste du dépôt :**
  - Inclus par la majorité des fichiers d'interface et de moteur (`src/item_menu.c`, `src/main_menu.c`, `src/pokedex.c`, `src/battle_pyramid_bag.c`, etc.).
  - Dépend de `charmap.txt` et `tools/preproc` pour l'encodage des caractères GBA.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Chaînes inutilisées héritées de `pret` :** Quelques chaînes marquées `// Unused` subsistent (ex. `gText_UpdatingSaveExternalData`, `gText_SaveFileUpdated`, `gText_Player`, `gText_Pokedex` à `src/strings.c:33-34, 39-40`).
