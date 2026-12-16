# `src/battle_palace.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_palace.c`, `include/constants/battle_palace.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Modifié — aucune divergence fonctionnelle détectée dans les cinq derniers historiques; seul le renommage moderne du pointeur `static void (* const ...)` puis l’alias `VAR_TEMP_CHALLENGE_STATUS` proviennent des synchronisations/upstream du fork.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente les opérations C appelées par les macros script du Battle Palace: initialisation du défi, lecture/écriture des données, commentaires du couloir, adversaire, série de victoires, sauvegarde et loterie/prise du prix.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `CallBattlePalaceFunction` est enregistré comme spécial script dans `data/specials.inc:254`; les macros `palace_*` placent l’opération dans `gSpecialVar_0x8004` et les arguments dans `gSpecialVar_0x8005/8006`, puis appellent ce spécial.
- **Structures & état global :** manipule `gSaveBlock2Ptr->frontier` (prix, streaks, records, flags actifs, statut), `gTrainerBattleOpponent_A`, `gSpecialVar_*`, la warp dynamique et `gFacilityTrainers`; les tables statiques contiennent les dix handlers, les deux listes de prix et les quatre masques/flags 50/Open × singles/doubles.
- **Fonctions clés :** `CallBattlePalaceFunction` dispatch; `InitPalaceChallenge` initialise défi/warp/adversaire; `GetPalaceData`/`SetPalaceData` exposent prix/streak/actif; `GetPalaceCommentId` choisit un commentaire; `SetPalaceOpponent` choisit un adversaire; `IncrementPalaceStreak` incrémente streak/record; `SavePalaceChallenge` sauvegarde; `SetRandomPalacePrize`/`GivePalacePrize` sélectionnent et remettent le prix.
- **Interactions avec le reste du dépôt :** appelants scripts via [`battle_palace.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/asm/macros/battle_frontier/battle_palace.inc), constantes dans [`battle_palace.h`](/home/sakad/Botis/pokeemerald-sdl2pc/include/constants/battle_palace.h), championnats/save via `frontier_util.c`, adversaires via `battle_tower.c`, flags/items via leurs headers.

```mermaid
flowchart LR
  A[Script palace_*] --> B[VAR_8004/8005/8006]
  B --> C[CallBattlePalaceFunction]
  C --> D{sBattlePalaceFunctions}
  D --> E[Init / Get / Set]
  D --> F[Opponent / streak / save]
  D --> G[Prize]
  E --> H[gSaveBlock2Ptr frontier]
  F --> H
  G --> I[gStringVars / bag]
```

## 4. Défauts, bugs & risques techniques
- Haute — `src/battle_palace.c:79-82` — `CallBattlePalaceFunction` utilise `gSpecialVar_0x8004` comme index direct de `sBattlePalaceFunctions[]` sans borne contre 0–9. Une donnée script invalide peut indexer hors tableau et appeler une adresse invalide.
- Moyenne — `src/battle_palace.c:84-98,100-135,141-179,189-197` — `battleMode` vient de `VAR_FRONTIER_BATTLE_MODE` et `lvlMode` vient de la sauvegarde, puis indexent plusieurs tableaux `[2][2]` sans validation. Tout mode/hôte hors de la paire singles/doubles ou Level50/Open peut produire une lecture/écriture hors tableau.
- Haute — `src/battle_palace.c:166-177` — `IncrementPalaceStreak` contient une formule de record suspecte: `[ (lvlMode > record[battleMode][lvlMode]) ? 1 : 0 ]`, mélangeant le mode de niveau avec une valeur de streak puis sélectionnant tantôt l’index level1. Elle ne met pas toujours à jour la clé `[lvlMode]` et peut lire une autre case de streak que celle incrémentée.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_palace.c:154-164,189-211` — `SetPalaceOpponent`, `SetRandomPalacePrize` et `GivePalacePrize` ont des handlers actifs mais leurs macros sont Unused ou ne sont pas utilisées dans les scripts lobby examinés.
- Faible — `src/battle_palace.c:100-135` — les switchs `PALACE_DATA_*` n’ont aucun `default`; les clés inconnues ne mettent ni ne lisent explicitement un résultat stable.
- Rien à signaler pour les dix handlers principaux: chaque constante 0–9 correspond à une entrée de `sBattlePalaceFunctions[]`.

## 6. Code bizarre / à revoir
- Haute — `src/battle_palace.c:166-177` — commentaire `Whatever GF planned... messed up big time.` confirme que la formule de mise à jour du record est elle-même un hack historique; elle dépend d’une comparaison et d’un index ternaires difficiles à justifier.
- Faible — `src/battle_palace.c:154` — l’arithmétique entière `5 * (Random() % 255) / 64u` cache une distribution biaisée dans une formule hors table sans constante nommée ni borne explicite.
- Faible — `src/battle_palace.c:189-197` — seuil magique `> 41` partage la liste early/late sans constante de rupture, tandis que les deux listes sont des tableaux statiques sans sentinelle.
