# `siirtc.c`

## 1. Carte d'identité
- **Fichiers :** `src/siirtc.c`, `include/siirtc.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — suppression des chemins GPIO GBA (`#else` de `PORTABLE`), délégation directe aux fonctions `Platform_*` (`Platform_GetStatus`, `Platform_SetStatus`, `Platform_GetDateTime`, `Platform_SetDateTime`, `Platform_GetTime`, `Platform_SetTime`, `Platform_SetAlarm`), et correction du verrou `sLocked = FALSE;` dans `SiiRtcReset()`.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Driver bas niveau du composant RTC Seiko S-3511A (`SIIRTC_V001`). Sur ce portage PC/SDL2, il sert de couche d'abstraction entre `rtc.c` et les implémentations plateforme `Platform_*` (qui lisent l'horloge système).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé exclusivement par [`rtc.c`](rtc.c.md) (`RtcInit`, `RtcGetStatus`, `RtcGetDateTime`, `RtcReset`).
- **Structures & état global :**
  - `struct SiiRtcInfo` (`include/siirtc.h:33-45`) : champs date/heure/alarme en BCD + `status`.
  - `sLocked` (`static bool8`) : verrou logiciel empêchant les appels concurrents (`SiiRtcProtect` / `SiiRtcUnprotect`).
- **Fonctions clés :**
  - `SiiRtcUnprotect`, `SiiRtcProtect` : gèrent `sLocked`.
  - `SiiRtcProbe` : vérifie le mode 24h et le `TEST_MODE` au démarrage.
  - `SiiRtcReset` : réinitialise le statut à `SIIRTCINFO_24HOUR`.
  - `SiiRtcGetStatus`, `SiiRtcSetStatus`, `SiiRtcGetDateTime`, `SiiRtcSetDateTime`, `SiiRtcGetTime`, `SiiRtcSetTime` : délèguent aux fonctions `Platform_*`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`rtc.c`](rtc.c.md).
  - Appelle `Platform_GetStatus`, `Platform_SetStatus`, `Platform_GetDateTime`, `Platform_SetDateTime`, `Platform_GetTime`, `Platform_SetTime`, `Platform_SetAlarm` (`platform/`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Prototypes `static` sans définition :** `src/siirtc.c:76-81` déclarent `WriteCommand`, `WriteData`, `ReadData`, `EnableGpioPortRead`, `DisableGpioPortRead` qui ne sont plus définis depuis la suppression du code GBA.
- **`TODO` dans `SiiRtcReset()` :** `src/siirtc.c:150` contient `// TODO` (le reset matériel GPIO n'a pas d'équivalent PC, seul `rtc.status = SIIRTCINFO_24HOUR` est appliqué).
- **Fonction inutilisée :** `SiiRtcSetAlarm` (`src/siirtc.c:233`) est marquée `UNUSED`.

## 6. Code bizarre / à revoir
- **Variables GPIO GBA mortes :** `GPIO_PORT_DATA`, `GPIO_PORT_DIRECTION`, `GPIO_PORT_READ_ENABLE`, `alarmOn`, `GPIOPortDirection`, `sDummy`, `AgbLibRtcVersion` (`src/siirtc.c:64-73,83`) ne sont plus utilisées depuis la suppression du chemin GBA.
