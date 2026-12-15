# `rtc.c`

## 1. Carte d'identité
- **Fichiers :** `src/rtc.c`, `include/rtc.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — `RtcCalcLocalTime()` synchronisé directement sur l'horloge système via `RtcGetRawInfo(&sRtc)` (sans `localTimeOffset`), et ajout de `RtcGetSeason()` (saisons météorologiques hémisphère nord à partir du mois système).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Interface entre le driver RTC (`siirtc.c`, émulé sur PC à partir de l'horloge système) et le jeu : lecture de la date/heure, validation des valeurs BCD, calcul de différences temporelles (`gLocalTime`, `CalcTimeDifference`) et détermination de la saison courante (`RtcGetSeason`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `RtcInit()` appelé au démarrage pour sonder le RTC (`SiiRtcProbe`) et valider `sRtc`.
  - `RtcCalcLocalTime()` appelé régulièrement (ex. dans l'overworld / menus) pour mettre à jour `gLocalTime`.
  - `RtcGetSeason()` appelé lors du chargement des palettes saisonnières de tilesets.
- **Structures & état global :**
  - `gLocalTime` (`COMMON_DATA struct Time`) : heure locale courante.
  - `sRtc` (`static struct SiiRtcInfo`), `sErrorStatus` (`u16`), `sProbeResult` (`u8`), `sSavedIme` (`u16`).
- **Fonctions clés :**
  - `RtcInit`, `RtcGetInfo`, `RtcGetRawInfo`, `RtcCheckInfo`, `RtcReset` : pilotage et vérification du RTC via `siirtc.c`.
  - `RtcCalcLocalTime` : lit `RtcGetRawInfo(&sRtc)` et remplit `gLocalTime` directement (modifié par le fork).
  - `RtcCalcTimeDifference`, `CalcTimeDifference`, `RtcCalcLocalTimeOffset` : calculs de deltas temporels.
  - `RtcGetSeason` : retourne `SEASON_SPRING`/`SUMMER`/`AUTUMN`/`WINTER` selon le mois système.
- **Interactions avec le reste du dépôt :**
  - Appelle `SiiRtc*` (`siirtc.c`), `ConvertIntToDecimalStringN` / `ConvertIntToHexStringN` (`string_util.c`).
  - Utilisé par `overworld.c`, `berry.c`, `clock.c`, `wallclock.c`, `tileset_anims.c` / palettes saisonnières.

## 4. Défauts, bugs & risques techniques
- **Lecture hors bornes dans `RtcCheckInfo()` :** `src/rtc.c:184,189` indexent `sNumDaysInMonths[month - 1]` alors que `month` vaut `0` ou `0xFF` en cas de mois invalide (`src/rtc.c:174`) — lecture hors limites du tableau de 12 entrées (`sNumDaysInMonths`).
- **Oubli de conversion BCD dans `RtcGetMinuteCount()` :** `src/rtc.c:343` utilise `sRtc.hour` et `sRtc.minute` directement au lieu de `ConvertBcdToBinary(sRtc.hour)` / `ConvertBcdToBinary(sRtc.minute)` (héritage `pret`).

## 5. Oublis & parties incomplètes
- **Fonctions de formatage inutilisées :** `FormatDecimalTime` (`src/rtc.c:218`), `FormatHexTime` (`src/rtc.c:228`), `FormatHexRtcTime` (`src/rtc.c:238`), `FormatDecimalDate` (`src/rtc.c:243`) et `FormatHexDate` (`src/rtc.c:253`) sont marquées `UNUSED`.

## 6. Code bizarre / à revoir
Rien à signaler.
