# `egg_hatch.c`

## 1. Carte d'identité
- **Fichiers :** `src/egg_hatch.c`, `include/egg_hatch.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — cadrage SDL2 via `platform/framedraw.h`, buffers basés sur `BG_SCREEN_SIZE`, attente DMA lors des transitions/naming screen, restauration explicite du cadre GBA et traitement SDL2 de la sortie.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier exécute la scène d'éclosion complète: conversion de l'œuf en Pokémon, sprites/animation des fissures, fanfare, message d'éclosion, proposition de surnom et retour au terrain. Il fournit aussi les specials utilisés pour vérifier les mails de Pension et compter les Pokémon vivants non-œufs.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `EggHatch()` est appelé après que `ShouldEggHatch()` trouve un œuf prêt dans `daycare.c`. Il lance une tâche qui bascule vers `CB2_LoadEggHatch()`, puis `CB2_EggHatch()` pilotée par état.
- **Structures & état global :** `sEggHatchData` contient l'ID du slot, les IDs de sprites/œuf, l'état, timers, vitesse des éclats, fenêtre et espèce. Les données graphiques egg/shards/palette sont statiques; les Pokémon sont lus/écrits directement dans `gPlayerParty`.
- **Fonctions clés :** `EggHatch()` verrouille le champ; `CB2_LoadEggHatch()` initialise BG, fenêtres, sprites et Pokémon; `CreateHatchedMon()` recrée le Pokémon en conservant personnalité, IV, moves, marques, Pokérus et met-game; `AddHatchedMonToParty()` le transforme en mon normal; `CB2_EggHatch()` pilote l'animation et le naming screen; `FreeEggHatchScene()` nettoie les ressources.
- **Interactions avec le reste du dépôt :** suit `ShouldEggHatch()`/`GiveEggFromDaycare()` dans `daycare.c`, est appelé depuis les scripts jour-care, dépend de `naming_screen.c`, `pokemon.c`, `sprite.c`, `bg.c`, `window.c`, `pokedex.c` et des assets egg under `graphics/pokemon/egg/`.

```mermaid
flowchart TD
    Daycare[daycare.c ShouldEggHatch] --> EggHatch[EggHatch]
    EggHatch --> Task[Task_EggHatch]
    Task --> Load[CB2_LoadEggHatch]
    Load --> Scene[CB2_EggHatch]
    Scene --> Create[AddHatchedMonToParty / CreateHatchedMon]
    Scene --> Anim[Shake / shards / reveal]
    Anim --> Prompt[Nickname Yes/No]
    Prompt --> Naming[DoNamingScreen]
    Prompt --> Field[CB2_ReturnToField]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/egg_hatch.c:499-502,579-592`, symboles `CB2_LoadEggHatch`, `FreeEggHatchScene`: `Alloc(sizeof(*sEggHatchData))` et les allocations des deux tilemaps ne sont pas vérifiées avant lecture/écriture. Une allocation native échoue peut laisser des pointeurs nuls suivis de détection GBA/SDL2 ou de nettoyage.
- Moyenne — `src/egg_hatch.c:501-502,548-556`, symbole scène d'éclosion: `gSpecialVar_0x8004` est recopié dans `eggPartyId` sans vérifier `PARTY_SIZE` ni que ce slot contient bien un œuf. Un appel spécial script hors état normal produit un index hors partie.
- Moyenne — `src/egg_hatch.c:633,806,914-925,928-938`, symboles création de sprites: les valeurs retournées par `CreateSprite()` ne sont pas vérifiées avant accès à `gSprites[spriteId]`; en cas d'OAM plein, des IDs invalides peuvent être utilisés comme indices.
- Faible — `src/egg_hatch.c:356-362`, symbole `AddHatchedMonToParty`: `isEgg = 0x46` est affecté à `MON_DATA_IS_EGG` au lieu d'une constante booléenne; le champ reçoit une valeur non binaire, même si les lectures historiques semblent normaliser cette donnée par des valeurs non nulles.

## 5. Oublis & parties incomplètes
- Faible — `src/egg_hatch.c:424-464`, symbole `EggHatchCreateMonSprite`: le chemin `useAlt == TRUE` est explicitement « Never reached » et conserve un allocation positionnel alternatif qui ne fait pas partie du flux actif.
- Faible — `src/egg_hatch.c:790-833`, symbole `SpriteCB_Egg_Shake3`: la troisième fissure finale reste sur l'ancien frame sans `BUGFIX`; ce manque est corrigé conditionnellement et documenté par un commentaire adjacent.

## 6. Code bizarre / à revoir
- `src/egg_hatch.c:356-362`, symbole `AddHatchedMonToParty`: valeur magique `0x46` pour effacer l'état œuf, sans constante ou champ booléen.
- `src/egg_hatch.c:706-739`, symbole prompt naming: libère toute la scène avant d'entrer dans le naming screen puis rappelle `EggHatchSetMonNickname`; cette sortie dépend du callback pour restaurer la carte et nécessite une vérification DMA déjà ajoutée dans le fork.
