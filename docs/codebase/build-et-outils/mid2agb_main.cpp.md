# `tools/mid2agb/main.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/mid2agb/main.cpp`, `tools/mid2agb/main.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (hérité de `pret` / merge battle : `g_voiceGroup` passé de `int` (`0`) à `std::string` (`"_dummy"`) pour supporter les noms de voicegroups)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Point d'entrée de l'outil CLI `mid2agb` (exécuté au moment du build via `audio_rules.mk` et `Makefile`), chargé de convertir un fichier MIDI (`.mid`) en fichier assembleur AGB (`.s`) compatible avec le moteur audio M4A / MusicPlayer du jeu.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exécuté en tant que binaire hôte lors de la compilation des musiques et bruitages (`$(MID)` dans `Makefile:320`, invoqué selon les règles de `audio_rules.mk`).
- **Structures & état global :** Déclare et exporte via `main.h` les variables globales de configuration et les flux I/O :
  - `g_inputFile`, `g_outputFile` (`FILE*`)
  - `g_asmLabel` (`std::string`, défaut : `BaseName(outputFilename)`)
  - `g_masterVolume` (`int`, défaut : `127`)
  - `g_voiceGroup` (`std::string`, défaut : `"_dummy"`)
  - `g_priority` (`int`, défaut : `0`)
  - `g_reverb` (`int`, défaut : `-1`, désactivé)
  - `g_clocksPerBeat` (`int`, défaut : `1` soit 24 clocks/beat, `2` avec `-X` pour 48 clocks/beat)
  - `g_exactGateTime` (`bool`, défaut : `false`)
  - `g_compressionEnabled` (`bool`, défaut : `true`)
- **Fonctions clés :**
  - `main(int argc, char** argv)` : parse les options CLI (`-E`, `-G`, `-L`, `-N`, `-P`, `-R`, `-V`, `-X`) et les noms de fichiers, valide les extensions `.mid` et `.s`, ouvre les fichiers, puis orchestre `ReadMidiFileHeader()`, `PrintAgbHeader()`, `ReadMidiTracks()`, `PrintAgbFooter()`.
  - `GetArgument(int argc, char **argv, int& index)` : extrait la valeur d'une option collée (`-Lfoo`) ou dans l'argument suivant (`-L foo`).
  - `StripExtension()`, `GetExtension()`, `BaseName()` : manipulation basique des chemins et extensions.
- **Interactions avec le reste du dépôt :**
  - Appelle `ReadMidiFileHeader()`, `ReadMidiTracks()` (`midi.cpp`), `PrintAgbHeader()`, `PrintAgbFooter()` (`agb.cpp`), et `RaiseError()` (`error.cpp`).
  - Les globales de `main.h` sont consommées directement par `agb.cpp` (notamment `g_asmLabel`, `g_voiceGroup`, `g_priority`, `g_reverb`, `g_masterVolume`, `g_clocksPerBeat`, `g_exactGateTime`, `g_compressionEnabled`).

## 4. Défauts, bugs & risques techniques
- **Exceptions non attrapées sur `std::stoi` (`tools/mid2agb/main.cpp:167,173,179`) :** `g_priority`, `g_reverb` et `g_masterVolume` utilisent `std::stoi(arg)` sans bloc `try/catch` (`std::invalid_argument`, `std::out_of_range`), ce qui provoque un `std::terminate` (crash) si un argument non numérique est passé aux options `-P`, `-R` ou `-V`.
- **Comportement indéfini potentiel avec `std::toupper` (`tools/mid2agb/main.cpp:143`) :** `std::toupper(option[1])` reçoit un `char` signé sans cast en `unsigned char`, ce qui est un comportement indéfini en C/C++ si `option[1]` est négatif (caractère non-ASCII).

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- **Usage de `std::set` inutilisé (`tools/mid2agb/main.cpp:27`) :** L'en-tête `<set>` est inclus mais jamais utilisé dans le fichier.
- **Validation stricte des extensions (`tools/mid2agb/main.cpp:202,208`) :** `GetExtension()` est sensible à la casse (`.MID` ou `.S` sont rejetés).
