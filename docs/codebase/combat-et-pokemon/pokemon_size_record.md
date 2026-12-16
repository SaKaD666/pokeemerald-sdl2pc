# `pokemon_size_record.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokemon_size_record.c`, `include/pokemon_size_record.h`, `include/constants/pokemon_size_record.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — retrait du chemin GBA `#ifndef PORTABLE` et usage de champs `u32` uniquement, sans nouvelle logique de records. Dans l'historique récent, les valeurs de retour ont aussi été nommées via les constantes `COMPARE_SIZE_*`.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère les records de taille des Seedot et Lotad affichés dans la maison correspondante de Sootopolis. Il convertit les IV/personnalité d'un Pokémon en paramètre de taille, calcule une taille en décimètres puis la formate en cm ou pouces, compare le Pokémon choisi au record sauvegardé, et initialise les records au début d'une partie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts utilisent les specials enregistrées dans `data/specials.inc`; `new_game.c` appelle `InitSeedotSizeRecord()` et `InitLotadSizeRecord()`. Les scripts de la maison de Sootopolis demandent les infos ou comparent la sélection via `gSpecialVar_Result`.
- **Structures & état global :** les records sont stockées dans les variables de sauvegarde `VAR_SEEDOT_SIZE_RECORD` et `VAR_LOTAD_SIZE_RECORD`. `sBigMonSizeTable` associe des seuils du hash de taille à une base, un pas et un offset. Les tailles formatées sont écrites dans `gStringVar1`, `gStringVar2` ou `gStringVar3`.
- **Fonctions clés :** `GetMonSizeHash()` combine personnalité et IV; `TranslateBigMonSizeTableIndex()` choisit un intervalle; `GetMonSize()` applique la taille Pokédex et la table; `CompareMonSize()` valide la sélection, calcule l'ancien/nouveau record et met à jour la variable; `GetMonSizeRecordInfo()` prépare le nom, le propriétaire et la taille affichée.
- **Interactions avec le reste du dépôt :** appelé depuis `new_game.c` et les scripts de `SootopolisCity_LotadAndSeedotHouse`; dépend de `pokedex.c` via `GetPokedexHeightWeight()`, de `pokemon.c` via `GetMonData()`, de `event_data.c` pour les variables et de `string_util.c` pour le formatage.

```mermaid
flowchart LR
    NewGame[new_game.c] --> Init[InitSeedot/LotadRecord]
    Script[scripts.inc] --> Special[Get*/Compare*]
    Special --> Hash[GetMonSizeHash]
    Hash --> Calc[GetMonSize]
    Calc --> Format[FormatMonSizeRecord]
    Compare[CompareMonSize] --> Vars[VAR_* / gSpecialVar_Result]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/pokemon_size_record.c:106-138`, symbole `CompareMonSize`: dès que `gSpecialVar_Result != PARTY_NOTHING_CHOSEN`, la valeur est utilisée comme index direct de `gPlayerParty[gSpecialVar_Result]` sans vérifier `gSpecialVar_Result < PARTY_SIZE`. Une valeur de script corrompue ou hors plage peut lire hors du tableau de la partie.
- Faible — `src/pokemon_size_record.c:66-86`, symbole `GetMonSize`: les champs `unk4` négatifs sont stockés dans des `u16`, puis soustraits à un autre `u16` sans garde explicite. Les calculs correspondent au chemin historique, mais restent difficiles à vérifier avec les outils génériques 64 bits du fork; conserver des offsets signés explicites rendrait le comportement vérifiable.

## 5. Oublis & parties incomplètes
- Faible — `src/pokemon_size_record.c:12-40`, symboles `UnknownStruct`, `sBigMonSizeTable`, champs `unk0/unk2/unk4`: les noms historiques ne décrivent pas leur rôle réel (taille de base, incrément, seuil). Cette structure n'est pas incomplète fonctionnellement, mais son manque de nomenclature rend les bornes moins auditables.
- Rien d'autre de confirmé: le paquet n'a pas de stub ni TODO actif.

## 6. Code bizarre / à revoir
- `src/pokemon_size_record.c:12-40`, symbole `sBigMonSizeTable`: les offsets négatifs sont codés en valeurs littérales dans un champ `u16` (`-17826`, `-7826`, etc.), une représentation qui dépend du wrap u16 et masque l'intention arithmétique.
- `src/pokemon_size_record.c:140-150`, symbole `GetMonSizeRecordInfo`: le record par défaut `0x8000` est traité comme celui de Marco; toute taille initialisée ou sauvegardée avec cette valeur reçoit le nom Marco sans d'autres validations.
