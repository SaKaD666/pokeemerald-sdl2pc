# TODO Audio — Fidelisation M4A avant correctifs symptomatiques

## Objectif

Rendre le chemin agbplay aussi proche que possible du comportement M4A/MP2K historique, puis seulement corriger les anomalies restantes observees en jeu.

L'objectif n'est pas d'ajuster arbitrairement le volume, le resampler ou le mixeur. Chaque ecart doit etre prouve, documente et corrige a sa source.

## Etat actuel

- [x] Les cris resolvent une espece via `SpeciesToCryId` et utilisent le chemin agbplay cry separe.
- [x] Le ducking BGM conserve/restaure maintenant les volumes par piste au lieu d'une restauration globale a `256`.
- [x] Les priorites des players sont configurees: BGM 0, SE1 1, SE2 2, SE3 3.
- [x] Les tailles historiques 10/3/9/1 tracks sont restaurees.
- [x] `m4aMPlayImmInit()` est raccorde a agbplay.
- [x] Volume, pitch, pan, MOD et LFO sont synchronises vers les tracks actifs.
- [x] Le journal audio optionnel existe avec `BOTIS_AUDIO_LOG`.
- [ ] Une reproduction finale de `SE_SELECT`, des cris et des sons courts reste necessaire apres les modifications.

## Perimetre de fidelisation M4A

### P0 — Demarrage, arret et priorites

- [x] Comparer exactement `m4aSongNumStart` historique et `agbplay_play_song` pour priority/status/pause: test P0 automatique passé; aucune divergence confirmée après activation des priorités SE1/SE2 et tailles historiques. BGM/SE3 remplacent toujours; SE1/SE2 remplacent sauf priorité strictement supérieure; inactifs/paused sont remplacés.
- [x] Comparer `m4aSongNumStartOrChange` avec `MP2KContext::m4aSongNumStartOrChange`: test P0 passé; correction de la comparaison vers `songHeaderPos` pour éviter un redémarrage du même header.
- [x] Verifier `songHeaderPos` vs `bankPos` dans `StartOrChange`: test P0 passé; même header ne redémarre pas, header différent redémarre même avec la même banque.
- [x] Verifier `m4aSongNumStartOrContinue` dans le fallback historique et son portage actuel: test P0 passé; raccordement ajouté vers `agbplay_play_song_or_continue`, distinct de `StartOrChange`.
- [x] Verifier `m4aMPlayStop` vs `MP2KContext::m4aMPlayStop`: test P0 passé; chaque player passe à `playing=false` et ses tracks sont arrêtés sans affecter les autres players.
- [x] Verifier `m4aMPlayContinue`/`MPlayContinue` vs `agbplay_mplay_continue`: test P0 passé; Stop puis Continue remet `playing=true` sur le player ciblé.
- [x] Comparer les conditions de changement de priorite sur players SE1/SE2/BGM/SE3: test P0 passé; priorité active sur SE1/SE2, remplacement sans priorité sur BGM/SE3, égalité remplacée.
- [x] Verifier `MPlayAllStop`/`MPlayAllContinue` sur tous les joueurs, sans passer par les cry players non standards: test P0 passé; les 4 players passent tous à 0 puis 1.

Acceptance: meme player selectionne, meme refus/remplacement selon priorite, meme fin/pause/continue.

### P0 — Tracks, channels et releases

- [ ] Comparer `TrackStop` GBA a `MP2KTrack::Stop()` puis `MP2KChn::Kill()`.
- [ ] Tester les channels PCM, CGB square 1/2, wave et noise.
- [ ] Verifier les releases normales, fast release, pseudo echo, die/dead.
- [ ] Verifier que Stop tue seulement les tracks du player vise, pas un autre player.
- [ ] Verifier que la reinitialisation d'un SFX ne coupe pas la meme voie esperee historiquement.
- [ ] Verifier `MP2KClearChain`/`ClearChain` entre les linked lists de channels.
- [ ] Ajouter un compteur de channels actifs avant/apres start, stop, repeat et change.

Acceptance: meme nombre/type de voies actives au meme instant qu'en M4A, sans canal residuel.

### P1 — Volume, pan, pitch, tempo

- [ ] Verifier la conversion M4A `volume/4` vers agbplay `volume >> 1`, bornes 0-127.
- [ ] Verifier la conversion pitch GBA key shift/pit/tune vers `MP2KTrack.pitch`.
- [ ] Verifier pan GBA 7-bit/signé vers `MP2KTrack.pan` et les gains gauche/droite.
- [ ] Verifier tempo: `(gMPlayTable tempoD * tempoU) >> 8` vs `player.bpm * tempo >> 8`.
- [ ] Verifier keyShift, bend, bendr, tune lors des notes actives.
- [ ] Verifier portamento/pitch bend/tie/endtie dans les tracks externes.
- [ ] Verifier que chaque modification active met aussi a jour les channels en cours via `updateVolume/updatePitch`.
- [ ] Verifier que les tracks inactifs ne sont pas recalcules/modifies.

Acceptance: meme waveform et volume relatif pour un SE, pitch, pan et tempo controles identiques.

### P1 — ADSR, MOD, LFO et pseudo echo

- [ ] Comparer les ADSR GBA (init/attack/decay/sustain/release) avec envState/envLevel MP2K.
- [ ] Verifier MODT pitch/volume/pan.
- [ ] Verifier `lfos`, `lfodl`, `lfodlCount`, `lfoPhase`, `lfoValue` sur pistes actives.
- [ ] Verifier pseudo echo volume/length/delay.
- [ ] Verifier mod depth + lfo speed pendant une note active.
- [ ] Ajouter des tests de comparaison hors jeu pour au moins un SE PCM, un SE CGB square, une fanfare et un BGM.

Acceptance: envelopes proches du timing GBA; aucune coupure ni envelope residuelle anormale.

### P1 — CGB

- [ ] Verifier mono strict/smooth/polyphony sur square 1/2, wave et noise.
- [ ] Verifier CH3 quantization/volume avec les options actuelles.
- [ ] Verifier sustain bug CGB et release exact.
- [ ] Verifier noise patterns fine/rough.
- [ ] Verifier sweep square 1.
- [ ] Comparer les options actuelles par defaut: mono strict, CH3 accurate, sustain bug ON.

Acceptance: meme substitution/preemption des notes CGB qu'avant; pas de voix fantome.

### P1 — Fades, reverb et master volume

- [ ] Comparer fade in/out temporaire/permanente avec les compteurs M4A.
- [ ] Verifier `fadeGain/fadeStep/fadeOutActive` face aux players locaux.
- [ ] Verifier reverb set/reset lors du demarrage d'une nouvelle chanson.
- [ ] Verifier master volume et PCM master volume face au mode GBA.
- [ ] Verifier que la correction BGM utilise bien le volume reel avant/apres le ducking.
- [ ] Verifier le changement de map/fanfare/BGM sans duck residuel.

Acceptance: aucun niveau persistant trop bas/trop haut, aucune fade restee active.

### P1 — Cris Pokemon

- [ ] Verifier `StopCry`, `IsCryPlaying`, `IsCryFinished` avec le chemin agbplay cry.
- [ ] Verifier stop/restart Pokedex apres 2 frames dans `pokedex_cry_screen.c`.
- [ ] Verifier pitch, volume, pan, release, reverse, length et chorus.
- [ ] Verifier les priorities de cry Normal/Duck/NoDucking/ambient.
- [ ] Verifier les IDs cry hors table et les fallback modernes.

Acceptance: un cri nouveau remplace bien l'ancien, puis Stop/Finished sont synchrones.

### P2 — Buffer, mixeur et SDL

- [ ] Conserver le format float32 stereo 48 kHz.
- [ ] Verifier `leftoverPos`, 512 frames Linux / 1024 Switch, et aucun frame split incorrect.
- [ ] Confirmer que `Platform_QueueAudio()` recoit des octets, pas des frames.
- [ ] Supprimer tout doublon de logs/diagnostics release.
- [ ] Mesurer master peak, cry peak, clip count en temps reel si necessaire.
- [ ] Ne pas ajouter de soft clip permanent avant preuve d'un bug float reel.

Acceptance: WAV/float identiques pour le meme sample hors jeu, aucun clip non explique.

## Harnnais hors jeu existant

- `tools/test_audio_matrix.py`
- `tools/audio_matrix_runner.cpp`
- ROM locale BPEE pour `SE_SELECT`, BGM et autres SFX.

### Extensions requises

- [ ] Tester plusieurs reprises du meme SE sur le meme player.
- [ ] Tester deux SE differents sur le meme player avec priorite basse/petite/egale.
- [ ] Tester un SE plus prioritaire pendant un SE actif.
- [ ] Tester volume/pan/pitch/tempo/mod/LFO sur un track actif.
- [ ] Exporter WAV, peak, RMS, onset, tail, nombre de channels actifs.
- [ ] Ajouter des labels source a chaque appel dans `m4a.c` si le journal runtime reste ambigu.

## Validation en jeu

- [ ] Cruiser Pokedex avec pression longue sur D-pad.
- [ ] Appuyer Start, naviguer, choisir, quitter: `SE_WIN_OPEN`, `SE_SELECT`, possibles BGM/fanfare.
- [ ] Couper un arbre: `SE_M_CUT` sur player 1.
- [ ] Faire deux sons du meme player a 100 ms.
- [ ] Comparer un SFX seul, BGM seul, BGM+SFX, SFX+SFX.
- [ ] Tester Coupe, menu, combat, fade, map change et fanfare.
- [ ] Reproduire les cris une seule fois puis plusieurs fois rapidement.
- [ ] Faire switch/polyphonie/mod options disponibles dans le menu audio.

## Criteres de fin

- [ ] Aucun bip menu n'est coupe plus tot que l'equivalent historique attendu.
- [ ] Les cris restent synchrones avec stop/finished.
- [ ] Les BGM retrouvent exactement leur volume precedent apres ducking.
- [ ] Aucun player/canal n'est stoppe par un autre player sans priorite autorisee.
- [ ] Aucun changement d'option audio ne cause de degradation irreversible.
- [ ] Les logs runtime permettent d'associer chaque anomalie a un player, song ID, track, source C et frame.
- [ ] Build debug passe; build cross-target passe avant commit.

## Changements a ne pas faire maintenant

- Ne pas modifier les samples ROM.
- Ne pas changer le resampler comme solution principale.
- Ne pas ajouter de soft clipping permanent.
- Ne pas modifier globalement les gains BGM/SE.
- Ne pas remplacer tous les `m4aSongNumStart` par `StartOrChange` globalement.
- Ne pas supprimer les cris pour masquer un volume.
- Ne pas ajuster SDL/audio device a l'aveugle.
