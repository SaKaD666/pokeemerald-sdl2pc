# `pokemon.c`

## 1. Carte d'identité
- **Fichiers :** `src/pokemon.c`, `include/pokemon.h`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — large ajout moderne: Pokédex étendue, 32/64 bits, capacités modernisées, séparations physique/spécial, météo/terrain modernes, nouveaux objets/effets, indices National/Hoenn élargis et gestion des sprites PC.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Cœur central des données Pokémon. Initialise les Pokémon en boîte/partie, chiffre/déchiffre les sous-structures enregistrées, calcule les statistiques, exp et évolutions, apprend les attaques, applique les relations de nature et fournit les données utilisées par le combat, les menus, le stockage et les écrans graphiques.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** créé depuis `CreateMon*` lors des nouveaux jeux, captures, échanges, Battle Frontier, scripts et chargements; les données sont lues/écrites par `GetMonData*`/`SetMonData*`; `CalculateMonStats` est appelé après génération, gains de niveau, items et évolution.
- **Structures & état global :** `Pokemon` contient un `BoxPokemon` sécurisé plus HP/stats/status courants; `BoxPokemon` contient PID, OT, surnom, checksum et quatre sous-structures; `BattlePokemon` ajoute les stats de combat, stages, PP, types et états. `gPlayerParty`, `gEnemyParty`, managers de sprites et tables espèces/déplacement sont les principaux états.
- **Fonctions clés :** création/reset (`CreateMon`, `CreateBoxMon`, `CreateMonWith*`); stockage sécurisé (`GetSubstruct`, `EncryptBoxMon`, checksum, `Get/Set(Box)MonData`); progression (`CalculateMonStats`, `MonTryLearningNewMove`, `GetEvolutionTargetSpecies`, `GetLevelFromMonExp`); combat (`CalculateBaseDamage`, `CountAliveMonsInBattle`, `GetAbilityBySpecies`, `GetMonAbility`); sprites/palettes (`GetMonFrontSpritePal`, managers de buffers); Pokédex (`SpeciesToHoenn/NationalPokedexNum`).
- **Interactions avec le reste du dépôt :** appelé par pratiquement tous les modules combat/menus via `include/pokemon.h`; dépend de `gSpeciesInfo`, `gExperienceTables`, `gLevelUpLearnsets`, `gBattleMoves`, `gItemEffectTable`, données trainer, save, random, RTC et sprite/palette. Les structures sont utilisées par battle, storage, summary, party menu, wild encounters, trainer parties et scripts.

```mermaid
flowchart TD
    Create[CreateMon/CreateBoxMon] --> Box[BoxPokemon sécurisé]
    Box --> Access[Get/SetMonData]
    Access --> Encrypt[Checksum + sous-structures]
    Box --> Stats[CalculateMonStats]
    Stats --> Battle[BattlePokemon]
    Level[EXP/Niveau] --> Evolution[GetEvolutionTargetSpecies]
    Evolution --> Species[SpeciesInfo]
    Battle --> Damage[CalculateBaseDamage]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/pokemon.c:4139-4143`, symbole `CalculateMonStats`: sans `BUGFIX`, `currentHP` peut devenir <=0 après le calcul de Pomeg Berry; il reste stocké dans un champ `u16` au lieu d'être ramené à 1.
- Moyenne — `src/pokemon.c:7198-7205`, symbole `ModifyStatByNature`: sans `BUGFIX`, le résultat de multiplication est stocké dans un `u16` et peut tronquer les stats étendues modernes comme indiqué dans le commentaire local.
- Moyenne — `src/pokemon.c:6991-7004`, symboles `SpeciesToNationalPokedexNum/SpeciesToHoennPokedexNum`: les deux getters indexent les tables avec `species - 1` sans vérifier `species < NUM_SPECIES`; une valeur corrompue peut lire hors tableau.
- Moyenne — `src/pokemon.c:3639-3657` : `CreateMonWithEVSpread()` calcule `MAX_TOTAL_EVS / statCount` sans garde. Si `evSpread == 0`, `statCount` vaut zéro et la division entière provoque une division par zéro sur PC/GBA. Une variante proche utilise `SAFE_DIV` à `src/pokemon.c:3819-3841`.
- Moyenne — `src/pokemon.c:8338-8347` : `InitMonSpritesGfx_FullParty()` utilise `i * gfx->numSprites + j` pour les `frameImages`, au lieu de `i * gfx->numFrames + j`. Même si les indices ne dépassent pas toujours, les offsets deviennent incorrects dès que le nombre de sprites diffère du nombre de frames, laissant des pointeurs image hors séquence.
- Faible — `src/pokemon.c:7859-7867` : `GetMonSpritePalStructFromOtIdPersonality()` ne vérifie pas que `species` est inférieur ou égal à `NUM_SPECIES`, contrairement à `GetMonSpritePalFromSpeciesAndPersonality()` à `src/pokemon.c:7859-7867`. Une espèce invalide peut lire hors des tables de palettes structurées.
- Faible — `src/pokemon.c:4090-4160` : `CalculateMonStats()` utilise des opérations 32 bits non documentées dans plusieurs branches modernes; les macros base stats doivent rester cohérentes avec `u16` pour éviter des retours tronqués sur les valeurs extrêmes ajoutées au fork.

## 5. Oublis & parties incomplètes
- Faible — `src/pokemon.c:7114-7129,8208` : fonctions Spinda et battler-link sont conservées comme `UNUSED`; elles ne participent pas aux chemins actifs actuels.
- Faible — `src/pokemon.c:5012,5387` : protections `UBFIX` désactivent certains chemins historiques; elles doivent être réévaluées avant toute correction de pointeurs ou décodeurs Pokémon.

## 6. Code bizarre / à revoir
- Moyenne — `src/pokemon.c:220-1676,1677-2600` : deux grands catalogues Pokédex Hoenn/National occupent des centaines de macros/données explicites; une entrée de forme non Nationale vaut 0 et peut masquer une espèce valide si les indexes sont modifiés sans régénération.
- Faible — `include/pokemon.h:84-175,260-555` : structures Pokémon utilisent des champs `bitfield`, unions et pointeurs intercalés, ce qui impose des offsets GBA historiques sur une représentation PC à 64 bits.
