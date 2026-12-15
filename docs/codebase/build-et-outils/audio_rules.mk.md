# `audio_rules.mk`

## 1. Carte d'identité
- **Fichiers :** `audio_rules.mk`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (ajouté dans le fork, adapté après la migration `.aif` → `.wav`)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Définit les règles Make pour convertir les fichiers `.wav` en `.bin` via `wav2agb`, les fichiers `.mid` en `.s` via `mid2agb` (d'après `sound/songs/midi/midi.cfg`), et compiler les fichiers assembleur audio en `.o`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Inclus par [`Makefile`](Makefile.md) (`Makefile:443`).
  - Crée `SPECIAL_OUTDIRS` dès le parsing (`audio_rules.mk:9-11`) et génère dynamiquement une règle par ligne de `sound/songs/midi/midi.cfg` (`audio_rules.mk:32-44`).
- **Règles principales :**
  - `$(CRY_BIN_DIR)/%.bin: $(CRY_SUBDIR)/%.wav` (`audio_rules.mk:22-24`) : compresse les cris Pokémon via `$(WAV2AGB) -b -c -l 1 --no-pad`.
  - `$(SOUND_BIN_DIR)/%.bin: sound/%.wav` (`audio_rules.mk:27-28`) : convertit les sons non compressés via `$(WAV2AGB) -b`.
  - `MID_RULE` / `MID_EXPANSION` (`audio_rules.mk:35-44`) : génère les règles `$(MID_ASM_DIR)/$1.s: $(MID_SUBDIR)/$1.mid` avec les options de `midi.cfg`.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Règles orphelines après migration `agbplay` (`audio_rules.mk:14-19`) :** `$(SONG_BUILDDIR)/%.o: $(SONG_SUBDIR)/%.s` utilise `SONG_BUILDDIR` et `SONG_SUBDIR` qui ne sont définis nulle part, et `$(MID_BUILDDIR)/%.o` n'est plus utilisé car `MID_SRCS` / `MID_OBJS` sont vides dans [`Makefile`](Makefile.md) (`Makefile:383-384`).

## 6. Code bizarre / à revoir
- **Exécution systématique au parsing (`audio_rules.mk:11, 44`) :** `$(shell mkdir -p $(SPECIAL_OUTDIRS) )` et `$(shell cat $(MID_CFG_PATH) ...)` s'exécutent à chaque invocation de `make` (y compris `make clean`), même si les cibles MIDI ne sont plus liées.
