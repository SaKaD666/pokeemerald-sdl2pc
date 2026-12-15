# `asm/macros/m4a.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/m4a.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui (commits `548e97615`, `bd67e4006`, `bcc62472d` : adaptation 32/64 bits via `ptrvalue`, `space64` et `voice_size` conditionné par `VER_64BIT`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur (`gas`) pour générer les tables de morceaux, de lecteurs audio (`MusicPlayer`), de groupes de voix (`voice_group`) et de `keysplit` du moteur audio M4A.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus dans les fichiers de données audio `.s` au moment de l'assemblage. Dépend de [`asm/macros/bit_width.inc`](asm_macros_bit_width.inc.md) (`ptrvalue`, `space64`) et de `VER_64BIT`.
- **Structures & état global :**
  - `voice_size` (`asm/macros/m4a.inc:17-21`) : `0x18` (24 octets) en 64 bits (`VER_64BIT == 1`), `0xC` (12 octets) en 32 bits.
  - Symboles internes `_last_note` et `_last_split` utilisés pour valider la progression monotone des `split`.
- **Fonctions clés :**
  - `song label:req, music_player:req, unknown:req` (`asm/macros/m4a.inc:1-6`) : génère une entrée `Song` avec pointeur `ptrvalue` et `space64 4` de padding en 64 bits.
  - `music_player info_struct:req, track_struct:req, num_tracks:req, unknown:req` (`asm/macros/m4a.inc:8-15`) : génère une entrée `MusicPlayer` avec deux pointeurs `ptrvalue` et `space64 4` de padding en 64 bits.
  - `voice_group label:req, starting_note` (`asm/macros/m4a.inc:23-31`) : déclare `voicegroup_\label` (ou calcule son offset relatif via `voice_size`).
  - `keysplit` / `split` (`asm/macros/m4a.inc:33-59`) : génère les tables de correspondance de notes avec vérification d'ordre croissant (`.error` si `ending_note < _last_note`).
- **Interactions avec le reste du dépôt :** Utilisé par les données audio M4A (`sound/songs.s`, `sound/voicegroups.s`, etc.).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
