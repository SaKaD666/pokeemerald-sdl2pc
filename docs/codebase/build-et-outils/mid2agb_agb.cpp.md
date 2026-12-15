# `tools/mid2agb/agb.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/mid2agb/agb.cpp`, `tools/mid2agb/agb.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (portage 64 bits : inclusion de `asm/macros/bit_width.inc`, remplacement de `.quad` par `ptrvalue` et `.space 4` par `space64 4`, mise en commentaire de `wholeNoteCount`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Émetteur de code assembleur AGB pour l'outil `mid2agb`. Il traduit les événements MIDI parsés (`std::vector<Event>`) en directives et opcodes assembleur compatibles avec le moteur audio M4A (`MPlayDef.s`) et avec l'architecture cible (32/64 bits via `bit_width.inc`).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - `PrintAgbHeader()` et `PrintAgbFooter()` sont appelés par `main()` (`tools/mid2agb/main.cpp:225,227`).
  - `PrintAgbTrack(std::vector<Event>& events)` est appelé par `ReadMidiTracks()` (`midi.cpp`) pour chaque piste MIDI convertie.
- **Structures & état global :**
  - Exporte `g_agbTrack` (`int`).
  - Maintient l'état de compression et de contexte de piste dans des variables `static` (`s_lastOpName`, `s_blockNum`, `s_keepLastOpName`, `s_lastNote`, `s_lastVelocity`, `s_noteChanged`, `s_velocityChanged`, `s_inPattern`, `s_extendedCommand`, `s_memaccOp`, `s_memaccParam1`, `s_memaccParam2`), réinitialisées par `ResetTrackVars()`.
- **Fonctions clés :**
  - `PrintAgbHeader()` : émet les `.include` (`bit_width.inc`, `MPlayDef.s`), les `.equ` (`_grp`, `_pri`, `_rev`, `_mvl`, `_key`, `_tbs`, `_exg`, `_cmp`) et la section `.rodata`.
  - `PrintAgbTrack()` : parcourt les `Event` jusqu'à `EventType::EndOfTrack`, gère les motifs (`PATT`/`PEND`), les boucles (`GOTO`), les notes (`PrintNote`, `PrintEndOfTieOp`), les contrôleurs (`PrintControllerOp`, `PrintMemAcc`, `PrintExtendedOp`), le tempo, les changements d'instrument et le pitch bend, puis termine par `FINE`.
  - `PrintAgbFooter()` : émet l'en-tête de la table de piste (`trackCount`, `0`, `_pri`, `_rev`, `space64 4`, `ptrvalue <label>_grp`) suivi des pointeurs `ptrvalue <label>_<i>` pour chaque piste.
- **Interactions avec le reste du dépôt :**
  - Lit les globales de [`main.h`](mid2agb_main.cpp.md) (`g_outputFile`, `g_asmLabel`, `g_voiceGroup`, `g_priority`, `g_reverb`, `g_masterVolume`, `g_clocksPerBeat`, `g_exactGateTime`, `g_compressionEnabled`) et les tables de `tables.h` (`g_noteVelocityLUT`, `g_noteDurationLUT`, `g_noteTable`, `g_minusNoteTable`).

## 4. Défauts, bugs & risques techniques
- **Boucle `while` sans garde de fin de tableau (`tools/mid2agb/agb.cpp:511-512`) :** Lors du traitement de `EventType::Pattern`, `while (!IsPatternBoundary(events[i + 1].type)) i++;` suppose qu'un `EventType::EndOfTrack` (ou une autre frontière de motif) est toujours présent avant la fin du vecteur, sans vérifier `i + 1 < events.size()`.
- **Déréférencement négatif potentiel sur `note % 12` (`tools/mid2agb/agb.cpp:208,251`) :** Si `note < 0`, `note % 12` en C++ est négatif, ce qui indexerait `g_minusNoteTable` hors bornes (en pratique `note` vient de MIDI 0..127, donc `note >= 0`).

## 5. Oublis & parties incomplètes
- **Commandes étendues incomplètes (`tools/mid2agb/agb.cpp:344,415`) :** Deux `TODO` présents dans le code d'origine (`TODO: support for other extended commands` dans `PrintExtendedOp`, `TODO: loop op` dans `PrintControllerOp` cas `0x1E`).

## 6. Code bizarre / à revoir
- **Nom de fonction trompeur (`tools/mid2agb/agb.cpp:147`) :** `PrintQuad` émet désormais `\t ptrvalue\t` (pour supporter 32 et 64 bits via `bit_width.inc`) mais conserve son ancien nom `PrintQuad`.
- **Code mort commenté (`tools/mid2agb/agb.cpp:430,433,469-470,542`) :** Plusieurs lignes commentées (`wholeNoteCount`, bannières `@****************`).
