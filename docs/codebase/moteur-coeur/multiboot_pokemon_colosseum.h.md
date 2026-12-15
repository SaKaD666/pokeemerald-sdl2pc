# `multiboot_pokemon_colosseum.h`

## 1. Carte d'identité
- **Fichiers :** `include/multiboot_pokemon_colosseum.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (le commit `40d09fdcf` a uniquement changé les permissions du fichier en `100755`; le contenu déclaré reste inchangé.)
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Déclare le symbole `gMultiBootProgram_PokemonColosseum_Start`, une image GBA embarquée sous forme d'un tableau de `0x14000` éléments `u16`. Le header expose cette image au code C, mais aucune fonction ni aucun appel de transfert n'y est déclaré.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Le header est inclus par `src/intro.c:14`, après `global.h` qui fournit `u16`. Aucun autre fichier ne référence le symbole en C ou en assembleur. L'asset est défini par `data/multiboot_pokemon_colosseum.s:3-4`, qui utilise `.incbin` sur `data/mb_colosseum.gba`.
- **Structures & état global :** Le symbole est déclaré `const u16[0x14000]`, soit 163 840 octets. L'image suivie dans le dépôt fait exactement 163 840 octets (`data/mb_colosseum.gba`), ce qui correspond à la taille déclarée. Le header ne définit aucun état mutable.
- **Fonctions clés :** Aucune. Le fichier ne contient qu'une garde d'inclusion et un `extern`.
- **Interactions avec le reste du dépôt :** `src/intro.c` inclut ce header mais n'utilise pas `gMultiBootProgram_PokemonColosseum_Start`; `data/multiboot_pokemon_colosseum.s` fournit la définition de début et incorpore l'image. Le protocole distinct GameCube JOY Bus est décrit dans [libgcnmultiboot.s](libgcnmultiboot.s.md), mais aucune référence ne relie son flux à ce symbole.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après vérification de la définition et de la taille de l'image.

## 5. Oublis & parties incomplètes
- **Faible — Interface sans consommateur :** `gMultiBootProgram_PokemonColosseum_Start` est déclaré ici et défini dans `data/multiboot_pokemon_colosseum.s:3-4`, mais aucune source ne le référence autrement. L'intro inclut le header (`src/intro.c:14`) sans utiliser l'image; aucun chemin de transfert depuis ce symbole n'est implémenté dans les sources auditées.

## 6. Code bizarre / à revoir
- **Faible — Permissions de fichier :** le header est enregistré en mode exécutable `100755` bien qu'il s'agisse d'un fichier d'inclusion C (`include/multiboot_pokemon_colosseum.h:1-6`). Aucun besoin d'exécution n'est associé à ce fichier.