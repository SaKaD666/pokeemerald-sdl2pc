# `battle_factory.inc`

## 1. Carte d'identité
- **Fichiers :** `asm/macros/battle_frontier/battle_factory.inc`
- **Module :** `couche-sdl2`
- **Modifié dans le fork :** Oui — conflits résolus lors du merge `pret` (`9dc350d73`) ; aucune divergence fonctionnelle spécifique au portage SDL2.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Définit les macros assembleur de scripts overworld (`factory_*`) pour l'Usine de Combat (Battle Factory), afin d'appeler les fonctions C correspondantes via `special CallBattleFactoryFunction`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Inclus globalement par `asm/macros.inc:12`. Chaque macro prépare `VAR_0x8004` (`BATTLE_FACTORY_FUNC_*`), éventuellement `VAR_0x8005` / `VAR_0x8006`, puis appelle `special CallBattleFactoryFunction` (`src/battle_factory.c:193`).
- **Structures & état global :** Manipule les variables de script `VAR_0x8004`, `VAR_0x8005`, `VAR_0x8006` (et `VAR_RESULT` selon la sous-fonction).
- **Fonctions clés (macros) :**
  - `factory_init`, `factory_get`, `factory_set`, `factory_save` (`asm/macros/battle_frontier/battle_factory.inc:2-33`) : initialisation, lecture/écriture des données et sauvegarde.
  - `factory_rentmons`, `factory_swapmons`, `factory_setswapped`, `factory_generaterentalmons` (`asm/macros/battle_frontier/battle_factory.inc:36-51`, `79-82`) : location et échange de Pokémon.
  - `factory_setopponentmons`, `factory_setparties`, `factory_setopponentgfx`, `factory_generateopponentmons`, `factory_getopponentmontype`, `factory_getopponentstyle`, `factory_resethelditems` (`asm/macros/battle_frontier/battle_factory.inc:54-100`) : gestion des équipes adverses, indices et objets tenus.
- **Interactions avec le reste du dépôt :**
  - Inclus par `asm/macros.inc:12`.
  - Dispatché côté C par `CallBattleFactoryFunction` dans `src/battle_factory.c:193` (déclaré dans `include/battle_factory.h:4`, enregistré dans `data/specials.inc:258`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
