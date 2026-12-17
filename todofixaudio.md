# TODO — Correction complète de l’audio

## Objectif

Diagnostiquer puis corriger les anomalies suivantes sans masquer les symptômes par des ajustements arbitraires :

1. Le volume augmente ou devient instable après certains cris.
2. Certains sons courts sont coupés, redémarrés ou sonnent bizarrement.
3. La musique de fond peut rester trop faible ou être restaurée à un niveau incorrect.

## Constat confirmé par le journal `/tmp/botis-audio.log`

- Aucun clip float n’a été détecté pendant la reproduction observée : `masterClips=0`, `cryClips=0`.
- Les pics combinés restent inférieurs à 1.0 dans les mesures disponibles, mais certains crêtes sont élevées, par exemple `combinedPeak=0.88930`.
- Le cri est ajouté séparément au mixage agbplay avec un gain calculé depuis `pan` et `volume`.
- Le BGM est ducké à `85` puis restauré à `256` plusieurs fois :
  - `[10:32:47] mplay:volume ... volume=85`
  - `[10:32:47] mplay:volume ... volume=256`
- Plusieurs sons courts redémarrent plusieurs fois : notamment `song:start id=5`, `id=7`, `id=15` et `id=17`.
- Les répétitions peuvent être des appels normaux de plusieurs effets distincts, mais l’origine C/C++ de chaque appel reste à confirmer.
- Aucune taille de buffer anormale n’a été observée dans les échantillons reçus : `frames=800`, `leftover=0`.
- Cas de reproduction confirmé proposé : utiliser Coupe (SCI) sur un arbre coupable. L’effet utilise `SE_M_CUT` (`include/constants/songs.h:135`) depuis `src/fldeff_cut.c:685`.
- Journal de reproduction Coupe : l’effet court apparaît sous `SE_M_CUT = 128`; un ou plusieurs duckings BGM à `85` sont suivis d’une restauration globale à `256`.

## Avancement

- [x] Reproduire le bug de cri à partir d’une action connue (Coupe sur un arbre).
- [x] Confirmer l’absence de clip float dans le journal observé.
- [x] Identifier la restauration globale à `256` comme problème candidat fort.
- [x] Ajouter une capture/restauration par piste des volumes BGM avant/après ducking dans `src/sound.c`.
- [x] Valider en jeu que Coupe ne provoque plus de montée ou de baisse de volume persistante : le nouveau journal ne contient plus de restauration BGM à `256`.
- [x] Build Linux 64 debug validé après correction de restauration BGM.
- [x] Le problème principal des cris est résolu dans le parcours reproduit : aucun clip, pas de restauration globale à `256`, pic combiné observé `0.95171` sans dépassement.
- [ ] Continuer l’enquête sur les sons courts : `SE_SELECT` a été confirmé comme redémarré volontairement par spamming.
- [ ] Hypothèse à exclure : le redémarrage ne vient pas simplement de `m4aSongNumStart`; vérifier les samples PCM, resampler, stop des pistes, priorité MPlay, taille du buffer et son multi-frame.
- [x] Aucun autre ID du dernier log ne présente de répétitions anormales : seul `SE_SELECT` (50 démarrages, dont 39 `duplicate=1`).
- [ ] `StartOrChange` retiré : cette modification ne corrige pas le problème réel.
- [x] Test SFX global `StartOrChange` retiré après absence de correction démontrée.
- [ ] Valider le spamming de `SE_SELECT` avec le nouveau pont audio.
- [x] Build debug Linux 64 validé après synchronisation ImmInit/pitch/pan/volume/mod/LFO avec agbplay.
- [ ] Mapper les redémarrages des sons courts `SE_*` à leur source C exacte.

## Zones à auditer

### 1. Ducking du BGM

Fichiers :

- `src/sound.c`
- `src/m4a.c`
- `deps/agbplay/src/agbplay/agbplay_c.cpp`
- `deps/agbplay/src/agbplay/MP2KTrack.cpp`
- `deps/agbplay/src/agbplay/SequenceReader.cpp`

Questions à résoudre :

- [ ] Pourquoi `256` est-il considéré comme le volume de restauration alors que le chemin M4A conserve aussi un volume interne `volX` exprimé différemment ?
- [ ] Quel était le niveau réel du BGM avant chaque ducking ?
- [ ] Plusieurs tâches peuvent-elles duquer/restaurer le même BGM simultanément ?
- [ ] Une restauration peut-elle intervenir alors qu’un second cri ou un autre effet utilise encore le BGM ?
- [ ] Le volume externe agbplay doit-il utiliser une valeur multiplicative au lieu d’une écriture absolue sur toutes les pistes ?
- [ ] Quel est le comportement du mixeur pour les pistes dont les volumes internes sont déjà différents de `256/85` ?

### 2. Chevauchement et priorité des cris

Fichiers :

- `src/sound.c`
- `deps/agbplay/src/agbplay/agbplay_c.cpp`
- `src/pokemon.c`
- `src/data/pokemon/cry_ids.h`

Questions à résoudre :

- [ ] Vérifier que `SpeciesToCryId()` reste dans les bornes avant chaque accès.
- [ ] Vérifier les espèces modernes >=412, volontairement ignorées dans `PlayCryInternal()`.
- [ ] Vérifier si les appels doubles peuvent écraser ou chevaucher un cri actif.
- [ ] Vérifier que `StopCry()` / `StopCryAndClearCrySongs()` arrêtent exactement le bon état.
- [ ] Vérifier que `Task_DuckBGMForPokemonCry` reprend le BGM uniquement après la fin effective du cri.
- [ ] Vérifier si `priority=10` doit empêcher un nouveau cri de remplacer un cri actif.

### 3. Sons courts / effets sonores

Fichiers :

- `src/sound.c`
- `src/m4a.c`
- `deps/agbplay/src/agbplay/MP2KContext.cpp`
- `deps/agbplay/src/agbplay/MP2KPlayer.cpp`
- `deps/agbplay/src/agbplay/SequenceReader.cpp`

Questions à résoudre :

- [ ] Mapper chaque `song:start` répétitif à sa fonction appelante C, son fichier et sa ligne.
- [ ] Déterminer si les sons `id=5`, `id=7`, `id=15`, `id=17` correspondent à des effets indépendants ou à des redémarrages accidentels.
- [ ] Vérifier si `m4aSongNumStart()` devrait démarrer, superposer ou remplacer un effet existant.
- [ ] Vérifier si `m4aSongNumStartOrChange()` est utilisé aux bons endroits.
- [ ] Vérifier les priorités de lecteurs/notes et les seuils de remplacement.
- [ ] Vérifier les tracks abrégées en fin de sample : env, release, loop, halt et changement de chanson.
- [ ] Vérifier si les stops arrivent immédiatement après les starts pour un même ID.
- [ ] Vérifier les sons courts dont le joueur rapporte les coupures ou les artifacts audios.

### 4. Pipeline float / SDL

Fichiers :

- `src/music_player.c`
- `src/platform/sdl2.c`
- `deps/agbplay/src/agbplay/agbplay_c.cpp`
- `deps/agbplay/src/agbplay/SoundMixer.cpp`

Questions à résoudre :

- [ ] Confirmer que `masterAudioBuffer` reste en mono/stéréo float comme attendu.
- [ ] Vérifier que `leftover` contient bien des paires `(left,right)` et non des interleavés mal comptés.
- [ ] Vérifier que `frames` représente bien des frames stéréo dans chaque appel.
- [ ] Vérifier que `Platform_QueueAudio()` reçoit bien des octets float32 plutôt que des frames comme taille.
- [ ] Vérifier les appels concurrents ou la réentrance éventuelle du buffer statique de `m4aSoundVSync()`.
- [ ] Ajouter un soft-clipping ou limiter uniquement après avoir établi la source réelle du volume excessif.
- [ ] Ne pas masquer une erreur de mixage par un simple clamp global permanent.

## Logging actuel

Un journal optionnel est disponible avec :

```bash
BOTIS_AUDIO_LOG=/tmp/botis-audio.log ./botisdebug
```

Il couvre actuellement :

- [ ] démarrage des chansons;
- [ ] arrêt des chansons;
- [ ] stop_all;
- [ ] volume/pitch/pan des MPlay;
- [ ] démarrage exact des cris;
- [ ] paramètres du cry agbplay;
- [ ] pic maître, pic combiné, pic du cri, clips et état actif;
- [ ] shutdown agbplay.

### Logs à compléter

- [ ] Empilement des appels `m4aSongNumStart/StartOrChange/Stop` avec source C.
- [x] Empilement agbplay avec compteur `audio_event`, joueur, état avant démarrage et détection `duplicate` pour chaque chanson.
- [x] Pic mix immédiat lors d’un seuil significatif (`combinedPeak>=0.5`, `cryPeak>=0.25`) ou d’un clip.
- [ ] Ajouter la source C exacte à chaque appel; hors périmètre possible sans macro centralisée ou wrapper instrumenté.
- [ ] Durée effective et état de chaque MPlay.
- [ ] Volume réel avant ducking.
- [ ] Volume réel après restauration.
- [ ] Association d’un cri avec sa tâche de ducking.
- [ ] Nombre de frames réellement copiées depuis `leftover`.
- [ ] Dernières 120 frames autour des pics les plus élevés.
- [ ] Identifiant/nom de test de la scène, map ou combat pour chaque reproduction.
- [ ] Horodatage ou compteur monotone plus précis que les secondes.

## Résultat du harnais hors jeu

- Script : `tools/test_audio_matrix.py`.
- Runner : `tools/audio_matrix_runner.cpp`.
- Test : `SE_SELECT` (song 5), 5 resamplers × 12 fréquences PCM.
- Résultat : les 60 WAV ont exactement le même SHA-256 (`16a1e428...d65`).
- Métriques identiques : peak `0.167079`, RMS `0.020258`, 11136 frames actives, onset `800`, tail `11971`.
- Conclusion : resampler normal/fixed et fréquence PCM ne modifient pas isolément ce test. Ils sont donc fortement exclus comme cause principale de `SE_SELECT`.
- Test CGB/polyphonie hors jeu : poly0 = 0.167079 peak / 0.020258 RMS / 11136 frames; poly1 = 0.244109 / 0.021708 / 11132; poly2 = 0.379242 / 0.029402 / 12187.
- La durée CH3 n’a pas changé entre `CH3_VOLUME=0` et `1` pour les mêmes modes polyphonie.
- Suspect suivant : routes CGB/polyphonie, Stop/Kill/restart du channel, ou ordering du mix, plutôt que le resampler/PCM.
- Test multi-SFX hors jeu : SE_SELECT, SE_WIN_OPEN, SE_WALL_HIT, SE_BALL_OPEN et SE_M_CUT donnent tous un signal valide avec une queue audible; aucun autre SFX court n’est silencieux.
- Test hors jeu des blocs de génération : 512, 800 et 1024 frames donnent exactement le même SHA-256 et les mêmes métriques pour `SE_SELECT`; SDL ne coupe donc pas ce signal.
- Test hors jeu BGM+SE : BGM seul RMS `0.0688206`, SE seul RMS `0.020258`, mix avec 20 répétitions RMS `0.0717189`; avec duck `85` puis restauration `256`, RMS `0.0717287`. Aucun clipping ni pic anormal.
- Test répétitif hors jeu : avec 20 redémarrages, poly0 reste à peak `0.167079`/RMS `0.020258`; poly1 à `0.244109`/`0.021708`; poly2 à `0.379242`/`0.029402`.
- Résultat notable : seul poly2 augmente fortement la durée/amplitude; mono strict et mono smooth ne permettent pas une accumulation durable.
- Test Stop/Kill/restart hors jeu : stop puis restart à 800, 8000 ou 40000 frames produit les mêmes métriques que le démarrage unique.

## Différence confirmée — priorité des lecteurs

- `m4aSongNumStart()` historique appelait `MPlayStart()`, qui vérifie le `priority` du player et du header avant redémarrage.
- Le bridge initialise `PlayerTableInfo playerTable(4)` puis ne fixe jamais `usePriority`; toutes les valeurs restent donc à `0` (`deps/agbplay/src/agbplay/agbplay_c.cpp:116-118`, `Types.hpp:146-150`).
- `MP2KContext::m4aMPlayStart()` vérifie la priorité uniquement si `player.usePriority != 0` (`MP2KContext.cpp:169-176`).
- Dans l’état actuel, `SE_SELECT` (priority 5), `SE_WIN_OPEN` (priority 5), `SE_WALL_HIT` (priority 2) et `SE_M_CUT` (priority 4) peuvent tous redémarrer un player sans la logique historique.
- Si deux SFX sont assignés au même player, le dernier appel peut couper/replacer le précédent même avec une priorité plus basse.
- Correction appliquée : SE1 (player 1) et SE2 (player 2) ont `usePriority=1`; BGM (player 0) et SE3 (player 3) ont `usePriority=0`, conformément à `gMPlayTable` (`src/m4a_tables.c:12-18`).
- Les tailles historiques sont aussi restaurées : BGM 10, SE1 3, SE2 9, SE3 1 tracks.
- Validation restante : vérifier qu’un SFX de priorité inférieure ne coupe pas un SFX actif de même player et qu’une priorité supérieure démarre normalement.

## Différence confirmée avant/après agbplay

- Avant agbplay, les SFX étaient produits par le mélangeur M4A/MP2K GBA historique, par DMA PCM DirectSound et avec les routines assembleur `src/m4a_1.s`.
- Après agbplay, `m4aSongNumStart()` ne démarre plus le mixeur C/GBA mais délègue à `deps/agbplay/src/agbplay/MP2KContext.cpp`.
- Les PCM sont désormais résamplés vers un buffer logiciel float 48 kHz stéréo puis ajoutés à `SDL_QueueAudio` par `src/platform/sdl2.c:829`.
- Le changement couvre donc le PCM, le pitch, le resampling, les envelopes, le pan et le Stop/Restart des channels simultanément.
- L’hypothèse la plus probable n’est pas uniquement `SE_SELECT`: c’est une différence de resampler/Pitch/PCM ou de cycle Stop/Start dans agbplay.
- Le redémarrage répété de `SE_SELECT` est réel dans le log, mais il n’est pas suffisant seul pour prouver qu’il casse les sons : un comportement de navigation identique existait aussi potentiellement côté M4A historique.
- Ne pas continuer avec des corrections SFX globales avant d’avoir isolé le signal PCM et testé les modes resampler disponibles.

## Oublis confirmés du pontage audio

- `src/music_player.c::MP2KPlayerMain`, `TrackStop`, `MP2KClearChain` et `SoundMainBTM` sont des compatibilités no-op; le moteur réel est désormais agbplay.
- `src/m4a.c::m4aMPlayImmInit` ne réinitialise que les structures M4A locales; aucune API agbplay équivalente n’est appelée.
- Les wrappers tempo/pitch/pan/volume/mod/LFO mettent à jour les deux mondes, mais le chemin externe ne possède pas toujours le même état que les structs locales.
- `AgbplayPlayerIdx` fait une correspondance linéaire locale; les Pokémon Cry hors `gMPlayTable` retournent `-1` et sont hors de cette conversion.
- Ces écarts sont documentés comme première zone à corriger si une modification active de piste est impliquée.

## Correctifs proposés

### Priorité P0 — Restaurer correctement le BGM

- [x] Ajouter un état partagé pour la quantité exacte de ducking active.
- [x] Conserver l’ancien volume réel au lieu d’utiliser une restauration globale à `256`.
- [x] Ajouter la synchronisation active des pitches/pans/volumes/mod/LFO externes via `agbplay_mplay_*`.
- [x] Ajouter `agbplay_mplay_imm_init()` pour synchroniser `m4aMPlayImmInit()` avec les pistes externes.
- [ ] Restaurer seulement après que tous les cris concernés sont terminés.
- [ ] Eviter plusieurs `Task_DuckBGMForPokemonCry` concurrentes.
- [ ] Ne pas écraser un autre ducking déjà demandé par une cinématique, combat ou fondu.
- [ ] Rejeter les restaurations si le BGM a été arrêté/remplacé pendant le cri.

### Priorité P0 — Instrumenter les appels SE/Cri avant correction

- [ ] Ajouter les noms/positions source des appels `m4aSongNumStart` et `m4aSongNumStop`.
- [ ] Associer les IDs de chanson aux constantes `MUS_*` / `SE_*` possibles.
- [ ] Logger les changements de MPlay BGM, SE1, SE2 et SE3 séparément.
- [ ] Différencier BGM, SE, fanfare et cry dans le mixeur.

### Priorité P1 — Gestion des sons courts

- [ ] Définir le comportement exact pour un SFX déjà actif : superposition, remplacement ou ignore.
- [ ] Implémenter une politique homogène par lecture, sans toucher au mixeur global.
- [ ] Corriger les releases/cuts seulement après avoir reproduit chaque cas précis.
- [ ] Utiliser une garde de temps ou priorité pour éviter les redémarrages inutiles.
- [ ] Vérifier les effets de sortie de boucle, stop-all et changement de map.

### Priorité P1 — Priorité des cris

- [ ] Rendre la politique de remplacement explicite : dernier appel, priorité, ou ignorer les nouveaux appels.
- [ ] Ajouter une vérification de fin réelle dans `IsCryFinished()` si nécessaire après confirmation du runtime.
- [ ] Retirer les limites conservatrices sur les espèces modernes seulement après avoir fourni les données cry.

### Priorité P2 — Durcissement du journal

- [ ] Désactiver tout log détaillé par défaut en release.
- [ ] Donner au journal un format machine lisible et stable.
- [ ] Limiter la fréquence des lignes `mix:*` sans perdre les pics/anomalies.
- [ ] Ajouter les pics instantanés au lieu d’échantillons moyens toutes les 120 appels.
- [ ] Ajouter un compteur de frames pour reconstruire les événements temporels.

## Validation obligatoire

### Validation statique

- [ ] Build Linux 64 debug.
- [ ] Recompiler agbplay Linux 64.
- [ ] Vérifier le build avec `Werror` ou les flags modernes déjà utilisés par le projet.
- [ ] Vérifier qu’aucun fichier hors `src/`, `include/`, `deps/agbplay/` et fichiers liés n’est modifié sans besoin.
- [ ] Retirer tout journal permanent et toute instrumentation temporaire avant livraison finale si elle n’est pas volontairement conservée.

### Reproduction audio

- [ ] Déclencher le même cri une seule fois et mesurer avant/durant/après.
- [ ] Déclencher le même cri plusieurs fois rapidement.
- [ ] Croiser deux Pokémon avec des cris différents.
- [ ] Tester les modes doubles, encounter, faint, roar, growl et echo.
- [ ] Quitter un écran pendant un cri puis vérifier la restauration du BGM.
- [ ] Changer de map, lancer une fanfare et refaire un cri pendant la transition.
- [ ] Redémarrer plusieurs sons courts `SE` dans les 100 ms.
- [ ] Comparer BGM seul, BGM+SE, BGM+cri et SE+cri.
- [ ] Reproduire sur Linux, puis sur Windows/Switch si disponibles.

### Critères d’acceptation

- [ ] Aucun pic combiné inattendu après les cas précédents.
- [ ] Aucun clip float observé lors des tests reproduits.
- [ ] Le niveau du BGM revient exactement au niveau précédant le cri.
- [ ] Aucun cri ne reste actif après son arrêt demandé.
- [ ] Aucun son court n’est coupé ou rejoué sans raison identifiable.
- [ ] La durée, la pan, le pitch et le volume des cris restent cohérents.
- [ ] Le journal permet d’associer chaque anomalie à une chanson, un cri, une tâche et une source C exacte.

## Changement à ne pas faire

- Ne pas ajouter un soft-clipping global comme solution principale.
- Ne pas remplacer simplement `85` par une autre valeur magique.
- Ne pas multiplier arbitrairement tous les tracks.
- Ne pas désactiver les cris pour supprimer le pic.
- Ne pas supposer que les redémarrages `song:start` sont faux sans mapper les appels appelants.
- Ne pas modifier le mélange float tant que la mesure ne confirme pas un défaut dans `agbplay_process()` ou `Platform_QueueAudio()`.
