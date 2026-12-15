# `dewford_trend.c` / `dewford_trend.h`

## 1. Carte d'identité
- **Fichiers :** `src/dewford_trend.c`, `include/dewford_trend.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (synchronisé depuis `pret`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Gère la « Tendance de Myokara » (*Dewford Trend*), une paire de mots Easy Chat stockée dans `gSaveBlock1Ptr->dewfordTrends[SAVED_TRENDS_COUNT]` (5 entrées triées par popularité). La tendance courante (`dewfordTrends[0]`) influence les dialogues de Myokara, les cases de Barpau (*Feebas*), les machines à sous et le Match Call.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `InitDewfordTrend()` (`src/dewford_trend.c:71`) initialise 5 tendances aléatoires au démarrage d'une nouvelle partie.
  - `UpdateDewfordTrendPerDay(days)` (`src/dewford_trend.c:90`) fait évoluer `trendiness` et `gainingTrendiness` à chaque changement de jour RTC, puis retrie le tableau.
  - `TrySetTrendyPhrase(phrase)` (`src/dewford_trend.c:151`) est appelé depuis les scripts de Myokara lorsqu'un joueur propose une nouvelle phrase.
  - `ReceiveDewfordTrendData` (`src/dewford_trend.c:229`) fusionne les tendances lors du *Record Mixing* en multijoueur.
- **Structures & état global :**
  - `struct DewfordTrend` dans `gSaveBlock1Ptr->dewfordTrends[]` (`words[2]`, `trendiness`, `maxTrendiness`, `gainingTrendiness`, `rand`).
- **Fonctions clés :**
  - `SortTrends` / `CompareTrends` (`src/dewford_trend.c:209, 328`) : tri à bulles des tendances.
  - `BufferTrendyPhraseString` (`src/dewford_trend.c:290`), `IsTrendyPhraseBoring` (`src/dewford_trend.c:298`), `GetDewfordHallPaintingNameIndex` (`src/dewford_trend.c:320`) : fonctions appelées par les scripts (`special`).
- **Interactions avec le reste du dépôt :** Utilise `easy_chat.c`, `tv.c` (`TryPutTrendWatcherOnAir`), `link.c` (`GetLinkPlayerCount`), `malloc.c` (`Alloc`/`Free`) et `gSaveBlock1Ptr`.

## 4. Défauts, bugs & risques techniques
- `BufferTrendyPhraseString` (`src/dewford_trend.c:292`) indexe `gSaveBlock1Ptr->dewfordTrends[gSpecialVar_0x8004]` sans vérifier que `gSpecialVar_0x8004 < SAVED_TRENDS_COUNT` (supposé garanti par les scripts appelants).

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- `SORT_MODE_MAX_FIRST` (`src/dewford_trend.c:60, 339`) est un mode de tri inutilisé conservé dans `CompareTrends`.
