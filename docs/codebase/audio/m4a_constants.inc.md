# `m4a_constants.inc`

## 1. Carte d'identité
- **Fichiers :** `constants/m4a_constants.inc`
- **Module :** `audio`
- **Modifié dans le fork :** Non sur la logique active : l’inclusion garde provient du synchronisation pret historique, et le champ `unk_3A` a été renommé `timer` après la documentation upstream. Le port SDL2 ne modifie pas les valeurs principales.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce fichier assembleur centralise les constantes M4A/MP2K utilisées par `src/m4a_1.s` et décrit les décalages mémoire des structures audio. Il permet au code assembleur historique d’accéder aux champs de `SoundInfo`, `SoundChannel`, `MusicPlayerTrack`, `MusicPlayerInfo` et `CgbChannel` sans réimplémenter leurs offsets en nombres magiques.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus uniquement par `src/m4a_1.s` au début de l’unité assembleur. Ses `.equiv` sont résolus à l’assemblage; les `.struct` des macros locales établissent les offsets cumulés.
- **Structures & état global :** Le fichier décrit des vues binaires correspondant aux structures C de `include/gba/m4a_internal.h`. Il fournit notamment `ID_NUMBER`, `PCM_DMA_BUF_SIZE`, `MAX_DIRECTSOUND_CHANNELS`, les drapeaux `MPT_FLG_*`, `SOUND_CHANNEL_SF_*` et `CGB_CHANNEL_MO_*`.
- **Fonctions clés :** Les macros `struct_begin` et `struct_field` construisent les symboles `o_*` utilisés comme offsets assembleur. `o_MusicPlayerTrack_timer` correspond au champ C `timer` ajouté par la documentation upstream, et `o_MusicPlayerTrack_ToneData_keySplitTable` reprend l’alias sur la zone d’enveloppe attack.
- **Interactions avec le reste du dépôt :** [m4a.c](./m4a.c.md) manipule les mêmes structures via C. `src/m4a_1.s` est l’unique consommateur assembleur confirmé. `include/gba/m4a_internal.h` est la contrepartie C des offsets; `constants/gba_constants.inc` fournit les adresses de registres utilisées avant ce fichier.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

Les tailles déclarées doivent rester synchronisées avec les structures C de `include/gba/m4a_internal.h`; aucune divergence structurale des champs audités n’a été trouvée, notamment pour `MusicPlayerTrack::timer` aux lignes 314-315 du header versus `o_MusicPlayerTrack_timer` dans ce fichier.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- Le fichier mélange constantes `.equiv` et description manuelle d’offsets via un état global de macro `.struct` (`constants/m4a_constants.inc:1-253`). C’est cohérent avec le style assembleur pret, mais toute modification de structure C doit être répercutée ici.
