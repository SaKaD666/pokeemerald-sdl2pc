# `global.tv.h`

## 1. Carte d'identité
- **Fichiers :** `include/global.tv.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Non (uniquement des synchronisations `pret` : `mapsec_u8_t` et `daysBeforeOutbreak`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Header inclus par `include/global.h` définissant l'union `TVShow` (0x24 octets par émission), la structure `PokeNews` et `struct GabbyAndTyData`, toutes trois stockées dans `SaveBlock1`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Fichier purement déclaratif inclus via [`global.h`](global.h.md).
- **Structures & état global :**
  - `TVShow` (`include/global.tv.h:6-493`) : union de toutes les variantes d'émissions TV locales, de Record Mixing et d'apparitions massives (`massOutbreak`), stockée dans `SaveBlock1.tvShows[TV_SHOWS_COUNT]`.
  - `PokeNews` (`include/global.tv.h:495-500`) : actualités TV stockées dans `SaveBlock1.pokeNews[POKE_NEWS_COUNT]`.
  - `struct GabbyAndTyData` (`include/global.tv.h:502-521`) : état des interviews de Gabby & Ty dans `SaveBlock1.gabbyAndTyData`.
- **Interactions avec le reste du dépôt :**
  - Inclus par [`global.h`](global.h.md), inclut `constants/tv.h`, et est consommé par `tv.c` et les scripts d'overworld.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
