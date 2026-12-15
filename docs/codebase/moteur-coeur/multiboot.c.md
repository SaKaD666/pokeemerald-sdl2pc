# `multiboot.c`

## 1. Carte d'identité
- **Fichiers :** `src/multiboot.c`, `include/multiboot.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (commit `a735b6e58` : suppression complète du code GBA `#ifndef PORTABLE`, laissant `src/multiboot.c` réduit à 4 `#include`).
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Fournissait le protocole matériel GBA Multiboot (envoi de ROM vers une GBA esclave via câble Link, notamment pour le programme de correction de baies `berry_fix_program.c`). Sur le portage PC/SDL2, toute l'implémentation a été supprimée de `src/multiboot.c` et remplacée par des stubs dans `src/stub.c:222-226`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `MultiBootInit`, `MultiBootMain`, `MultiBootStartProbe` et `MultiBootCheckComplete` sont appelés par `src/berry_fix_program.c:237-263`.
- **Structures & état global :** Utilise `struct MultiBootParam` (défini dans `include/gba/multiboot.h`). `src/multiboot.c` ne contient plus aucune fonction ni variable.
- **Fonctions clés :** Déclarées dans `include/multiboot.h:15-19` (`MultiBootInit`, `MultiBootMain`, `MultiBootStartProbe`, `MultiBootStartMaster`, `MultiBootCheckComplete`), mais implémentées comme `STUB_FUNC` dans `src/stub.c:222-226`.
- **Interactions avec le reste du dépôt :** `src/berry_fix_program.c`, `src/stub.c`.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié dans `src/multiboot.c` (fichier vide de code).

## 5. Oublis & parties incomplètes
- **Implémentation supprimée (`src/multiboot.c:1-4`, `src/stub.c:222-226`) :** Le protocole Multiboot est entièrement stubbé sur PC ; `berry_fix_program.c` ne peut pas transférer de programme vers une GBA.

## 6. Code bizarre / à revoir
- **Unité de compilation vide (`src/multiboot.c:1-4`) :** `src/multiboot.c` ne contient plus que 4 `#include` après la suppression du bloc `#ifndef PORTABLE`.
