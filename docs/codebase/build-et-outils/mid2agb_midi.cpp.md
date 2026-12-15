# `tools/mid2agb/midi.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/mid2agb/midi.cpp`, `tools/mid2agb/midi.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (correctifs récents hérités de `pret` sur la comparaison de motifs dans `IsCompressionMatch`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Parseur et pipeline de transformation MIDI de l'outil `mid2agb`. Il lit l'en-tête et les pistes d'un fichier `.mid`, extrait les événements séquence et par canal, convertit les temps vers la base M4A (24 ou 48 clocks/beat), découpe les durées et silences, crée les liaisons (`TIE`/`EOT`), compresse les motifs répétitifs (`PATT`), puis passe chaque piste à `PrintAgbTrack()`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `ReadMidiFileHeader()` et `ReadMidiTracks()` sont appelés par `main()` (`tools/mid2agb/main.cpp:224,226`).
- **Structures & état global :**
  - `Event` (`midi.h:53`) : `time` (`int32_t`), `type` (`EventType`), `note` (`uint8_t`), `param1` (`uint8_t`), `param2` (`int32_t`).
  - Exporte `g_midiChan` (`int`) et `g_initialWait` (`int32_t`).
  - Buffers internes `s_seqEvents` (méta-événements de séquence : boucles `[`/`]`/`:`, tempo, signature rythmique) et `s_trackEvents` (événements MIDI du canal courant).
- **Fonctions clés :**
  - `ReadMidiFileHeader()` : valide `"MThd"`, format 0 ou 1, `g_midiTrackCount`, `g_midiTimeDiv`.
  - `ReadMidiTracks()` : lit les événements séquence de la première piste (`ReadSeqEvents()`), puis itère sur chaque piste MIDI et chaque canal (0..15) ; si le canal contient au moins une note (`s_minNote != 0xFF`), exécute le pipeline : `MergeEvents()` → `ConvertTimes()` → `InsertTimingEvents()` → `CreateTies()` → `std::stable_sort(EventCompare)` → `SplitTime()` → `CalculateWaits()` → `Compress()` (si `g_compressionEnabled`) → `PrintAgbTrack()`.
  - `Compress()` / `CalculateCompressionScore()` / `IsCompressionMatch()` / `CompressWholeNote()` : détectent les mesures identiques dont le score de compression est `>= 6` pour les factoriser en `EventType::Pattern`.
- **Interactions avec le reste du dépôt :**
  - Appelle `PrintAgbTrack()` ([`agb.cpp`](mid2agb_agb.cpp.md)), `RaiseError()` (`error.cpp`), et lit `g_inputFile`, `g_clocksPerBeat`, `g_exactGateTime`, `g_compressionEnabled` ([`main.h`](mid2agb_main.cpp.md)) ainsi que `g_noteVelocityLUT` et `g_noteDurationLUT` (`tables.h`).

## 4. Défauts, bugs & risques techniques
- **Spécificateur `printf` invalide (`tools/mid2agb/midi.cpp:60,66`) :** `RaiseError("failed to seek to %l", offset)` et `RaiseError("failed to skip %l bytes", offset)` utilisent `%l` au lieu de `%ld`.
- **Accès hors bornes potentiel si `events` ne contient pas `EndOfTrack` (`tools/mid2agb/midi.cpp:607-608,764,788,878,899`) :** Plusieurs boucles (`MergeEvents`, `CalculateWaits`, `CalculateCompressionScore`, `CompressWholeNote`, `Compress`) itèrent jusqu'à rencontrer `EventType::EndOfTrack` ou `IsPatternBoundary` sans vérifier la taille du vecteur, et `CalculateWaits` lit `events[i + 1]` sans vérifier `i + 1 < events.size()`.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Comparaison avec constante magique (`tools/mid2agb/midi.cpp:828`) :** `(int)lastType != 0x25` fait référence à une valeur d'enum absente de `EventType` (`midi.h:32-51`).
- **Utilisation de `ungetc` pour le running status (`tools/mid2agb/midi.cpp:189`) :** `DetermineEventCategory()` remet l'octet lu dans le flux `FILE*` via `ungetc` au lieu de gérer un tampon de lecture.
