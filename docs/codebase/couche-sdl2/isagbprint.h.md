# `isagbprint.h`

## 1. Carte d'identité
- **Fichier :** `include/gba/isagbprint.h`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Non (code d'origine `pret` issu de la synchronisation `pret_05_20221210`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Fournit les macros de journalisation et d'assertion de debug (`DebugPrintf`, `DebugPrintfLevel`, `DebugAssert`, `AGB_ASSERT`, `AGB_WARNING`, etc.) selon le gestionnaire de logs configuré (`LOG_HANDLER_MGBA_PRINT`, `LOG_HANDLER_NOCASH_PRINT` ou `AGBPrint` par défaut). En mode release (`NDEBUG` défini), toutes ces macros sont neutralisées à vide.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus par [`gba.h`](gba.h.md) dans tout le projet.
- **Structures & état global :** Aucune structure ni variable globale ; uniquement des constantes de niveau de log (`MGBA_LOG_FATAL` à `MGBA_LOG_DEBUG`, lignes 6-10) et des macros.
- **Fonctions clés :** Déclare `MgbaOpen`, `MgbaClose`, `MgbaPrintf`, `MgbaAssert`, `NoCashGBAPrintf`, `NoCashGBAAssert`, `AGBPrintf`, `AGBAssert`, `AGBPrintInit` (implémentées dans `src/libisagbprn.c` lorsque `NDEBUG` n'est pas défini).
- **Interactions avec le reste du dépôt :**
  - **Inclus par :** [`gba.h`](gba.h.md).
  - **Implémentation :** `src/libisagbprn.c`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **`include/gba/isagbprint.h` (permissions `100755`) :** Le fichier possède le bit exécutable inutilement.
