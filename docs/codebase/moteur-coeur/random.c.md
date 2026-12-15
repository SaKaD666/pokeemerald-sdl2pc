# `random.c`

## 1. Carte d'identité
- **Fichiers :** `src/random.c`, `include/random.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — remplacement du LCG ISO (`ISO_RANDOMIZE1`) par un générateur **PCG32** (`Pcg32Next`, `Pcg32Seed`) sur 64 bits (`sPcgState`, `sPcgState2`), avec détection de modification externe de `gRngValue` (`sLastRngValue`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit le générateur de nombres pseudo-aléatoires principal (`Random()`, `Random32()`, `SeedRng()`) et le générateur secondaire (`Random2()`, `SeedRng2()`) utilisés dans tout le moteur (boucle principale, combat, captures, overworld, mini-jeux).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Initialisé au démarrage et lors de certaines transitions via `SeedRng(u16)` / `SeedRng2(u16)`.
  - Appelé à la demande via `Random()`, `Random32()` ou `Random2()` (y compris chaque frame dans la boucle principale pour faire avancer le RNG).
- **Structures & état global :**
  - `gRngValue` et `gRng2Value` (`COMMON_DATA u32`) : exposés publiquement (compatibilité avec le code qui lit ou écrit directement `gRngValue`).
  - `sPcgState`, `sPcgState2` (`u64`) et constantes impaires `sPcgInc`, `sPcgInc2` : état interne PCG32.
  - `sLastRngValue` (`u32`) : permet à `Random()` de détecter si `gRngValue` a été modifié directement par un appelant externe et de réensemencer `sPcgState` en conséquence.
- **Fonctions clés :**
  - `Pcg32Next(u64 *state, u64 inc)` / `Pcg32Seed(u64 *state, u64 inc, u64 initstate)` : cœur PCG32 (XSH-RR, 64 -> 32 bits).
  - `Random(void)` / `Random2(void)` : retournent les 16 bits de poids fort (`>> 16`) de la sortie 32 bits de `Pcg32Next`.
  - `SeedRng(u16 seed)` / `SeedRng2(u16 seed)` : réinitialisent l'état PCG32 correspondant et synchronisent `gRngValue` / `gRng2Value`.
- **Interactions avec le reste du dépôt :**
  - Appelé par `main.c`, `battle_*`, `overworld.c`, `pokemon.c`, etc. Aucune dépendance vers d'autres modules.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Variables statiques écrites mais jamais lues :** `sUnknown` (`src/random.c:4`, mis à 0 dans `SeedRng` ligne 52) et `sRandCount` (`src/random.c:5`, incrémenté dans `Random` ligne 43) ne sont jamais lus (vestiges `pret`).
- **Ordre d'évaluation non spécifié dans `Random32()` :** `include/random.h:12` définit `#define Random32() (Random() | (Random() << 16))` ; l'ordre d'évaluation des deux appels à `Random()` dépend du compilateur.
