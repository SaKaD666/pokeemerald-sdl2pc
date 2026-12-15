# `debug_tools.h`

## 1. Carte d'identité
- **Fichiers :** `include/platform/debug_tools.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — Ajouté par le fork pour le logging fichier, le snapshot F9 et le décalage de saison en mode debug (`BOTIS_DEBUG_TOOLS`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header d'abstraction des outils de débogage plateforme. Lorsque `BOTIS_DEBUG_TOOLS` est défini, il déclare les fonctions de journalisation, de capture d'état (F9) et de test de saison ; sinon, il les remplace par des macros no-op (`((void)0)` ou `0`) pour un coût nul en build release.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `DebugLogInit()` est appelé au démarrage dans `src/platform/sdl2.c:278`.
  - `DebugDumpSnapshot()` est déclenché sur appui de F9 dans `src/platform/sdl2.c:955`.
  - `DebugLog(const char *fmt, ...)` est utilisable dans tout le moteur (`bg.c`, `malloc.c`, `sprite.c`, `window.c`, `pokemon.c`, `platform/gfx.c`, `platform/vulkan_video.c`, etc.).
  - `DebugGetSeasonOffset()` est implémenté dans `src/platform/sdl2.c:116`.
- **Structures & état global :** Aucune structure ni variable globale déclarée dans ce header.
- **Fonctions clés :**
  - `DebugLogInit(void)` : initialise le fichier de log debug.
  - `DebugLog(const char *fmt, ...)` : écrit une ligne formatée dans le log debug.
  - `DebugDumpSnapshot(void)` : capture un snapshot d'état et une capture d'écran (F9).
  - `DebugGetSeasonOffset(void)` : retourne un décalage de saison (`unsigned char` / `u8`) en mode debug, ou `0` en release.
- **Interactions avec le reste du dépôt :**
  - Implémentation : [`sdl2.c`](sdl2.c.md)

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
