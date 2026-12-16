# `pokenav_match_call_data.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokenav_match_call_data.c`, `include/pokenav.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — fork modified/data history only; recent upstream-like fork changes include descriptive text-end and gym-leader rematch text documentation, with no dedicated SDL2 rendering in this file.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est la base de données statique du PokéNav Match Call. Il associe chaque contact à son type, son drapeau d'activation, sa zone, son éventuel indice dans la table des rematches, son nom, sa description et ses messages progressifs. Il fournit aussi les noms/messages utilisés par les listes, les pages Check et les appels spéciaux tels que Wally, les rivaux, les champions et Professor Birch.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les fonctions publiques sont appelées par `src/pokenav_match_call_list.c` lors de la construction de la liste PokéNav, le choix d'un contact, l'affichage du check page et l'obtention du message. `SetMatchCallRegisteredFlag()` est appelée par les scripts/field specials lors de l'enregistrement d'un dresseur.
- **Structures & état global :** `match_call_text_data_t` associe texte, drapeau de disponibilité et drapeau à poser à la fin. Plusieurs structures spécialisées représentent NPC, dresseur, leader, Wally, Birch et rival. Elles sont stockées dans `sMatchCallHeaders[]` sous une union `match_call_t`. Les tableaux `sMatchCallGet*Funcs[]` répartissent les opérations selon le type.
- **Fonctions clés :** `MatchCall_GetEnabled()` vérifie la disponibilité; `MatchCall_GetMapSec()` et `MatchCall_GetRematchTableIdx()` fournissent localisation et rematch; `MatchCall_GetMessage()` sélectionne le texte courant; `MatchCall_BufferCallMessageTextByRematchTeam()` traite les quatre phases des champions/dresseurs d'arène; `MatchCall_GetNameAndDesc()` choisit les noms selon les tables trainer/rematch.
- **Interactions avec le reste du dépôt :** Consomme `gRematchTable`, `gTrainers`, `gSaveBlock1Ptr`, les flags d'événement, `gym_leader_rematch.h`, `match_call.h` et les chaînes `match_call_messages.h`. Ses appels principaux sont consommés par `pokenav_match_call_list.c`, `pokenav_match_call_gfx.c` et `field_specials.c`. Fiche liée: [match_call.c](match_call.c.md).

```mermaid
flowchart TD
  A[Liste PokéNav] --> B[sMatchCallHeaders]
  B --> C[MatchCallGetFunctionIndex]
  C --> D1[Enabled / MapSec]
  C --> D2[Rematch Table / Check Page]
  C --> D3[Name / Description]
  C --> D4[Message]
  D4 --> E[Flags + tables de texte]
  E --> F[Placeholders StringExpand]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokenav_match_call_data.c:735-738`, symbole `GetTrainerIdxByRematchIdx`: aucun contrôle de `rematchIdx` avant `gRematchTable[rematchIdx].trainerIds[0]`. La fonction est publique et plusieurs appels l'utilisent après avoir reçu un `headerId`; une corruption d'état ou un index externe hors plage produit une lecture hors tableau.
- Faible — `src/pokenav_match_call_data.c:823-830`, symbole `MatchCall_GetMapSec_Wally`: la boucle parcourt `locationData` jusqu'à `0xFFFF`, sans borne d'ARRAY_COUNT. Le tableau déclaré contient bien un sentinelle, mais une modification future pourrait rendre la condition non terminale et lire hors mémoire.

## 5. Oublis & parties incomplètes
- `src/pokenav_match_call_data.c:597-617`, symbole `sMatchCallHeaders`: les cellules sont remplies par indices de designateur mais rien ne vérifie statiquement qu'aucun enum de contact manque ou qu'une union est renseignée avant utilisation.
- `src/pokenav_match_call_data.c:1156-1160`, symbole `SetMatchCallRegisteredFlag`: si `GetRematchIdxByTrainerIdx()` échoue, aucun drapeau n'est posé et aucun chemin de diagnostic n'existe.

## 6. Code bizarre / à revoir
- `src/pokenav_match_call_data.c:171-175`, symboles `REMATCH_CALL_START`, `ALWAYS_AVAILABLE`, `NO_FLAG_TO_SET`: plusieurs sentinelles 0xFFFE/0xFFFF sont codées dans des champs `u16`, avec des valeurs identiques mais des significations différentes selon le contexte.
- `src/pokenav_match_call_data.c:741-747`, symbole `GetRematchIdxByTrainerIdx`: contrairement à `GetTrainerIdxByRematchIdx`, cette recherche vérifie correctement les bornes de `REMATCH_TABLE_ENTRIES`, mais aucune symétrie d'API ne borne l'index inverse.
