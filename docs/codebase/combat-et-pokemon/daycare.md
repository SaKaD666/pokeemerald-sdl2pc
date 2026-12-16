# `daycare.c`

## 1. Carte d'identité
- **Fichiers :** `src/daycare.c`, `include/daycare.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — renommage récent de `GetDaycareCost` vers `GetDaycareCostAndPrepareString`, types métadonnées mis à jour pour les œufs; aucune modification fonctionnelle SDL2 majeure identifiée dans les derniers commits.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère la Pension: rangement/retrait des Pokémon, expérience accumulée, coût des soins, compatibilité des parents, production et personnalité des œufs, héritage des IV, moves hérités, incubation dans la partie et mélange des données avec les records mixtes.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les scripts `data/scripts/day_care.inc` appellent les specials exposées dans `include/daycare.h`; `ShouldEggHatch()` est appelé périodiquement après les pas pour incrémenter les compteurs et cycles d'éclosion.
- **Structures & état global :** `struct DayCare` contient deux `DaycareMon`, le compteur d'étapes, la personnalité de la progéniture et l'état d'œuf pending. Les buffers EWRAM conservent temporairement les moves de père/mère/niveau/œuf lors de `BuildEggMoveset()`.
- **Fonctions clés :** `StorePokemonInDaycare` copie le BoxMon, prend son mail et compactifie la partie; `TakeSelectedPokemonFromDaycare` applique l'expérience; `GetDaycareCompatibilityScore` calcule la relation; `TriggerPendingDaycareEgg` choisit personnalité/nature; `GiveEggFromDaycare` crée l'œuf, inhérence les IV/moves; `TryProduceOrHatchEgg` traite pas, cycles et hachage.
- **Interactions avec le reste du dépôt :** appelé par les scripts de Route 117/Pension, `egg_hatch.c`, `party_menu.c`, `record_mixing.c`, `pokemon.c`, `pokemon_storage_system.c`, `script_pokemon_util.c` et les données `egg_moves.h`.

```mermaid
flowchart TD
    Script[Script Pension] --> Store[StoreSelectedPokemonInDaycare]
    Script --> Take[TakePokemonFromDaycare]
    Steps[ShouldEggHatch / pas] --> Compat[GetDaycareCompatibilityScore]
    Compat --> Pending[TriggerPendingDaycareEgg]
    Pending --> Give[GiveEggFromDaycare]
    Give --> IV[InheritIVs]
    Give --> Moves[BuildEggMoveset]
    Steps --> Hatch[Cycles œuf / partie]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/daycare.c:147-188`, symboles `Daycare_FindEmptySpot`, `StorePokemonInEmptyDaycareSlot`: si les deux slots sont occupés, `slotId` vaut `-1`; il est ensuite utilisé comme indice de `daycare->mons[-1]` puis un déréférencement hors tableau. Le script doit normalement vérifier la place, mais il n'y a aucune garde locale.
- Moyenne — `src/daycare.c:281-283,329-330`, symboles `TakePokemonFromDaycare`, `GetDaycareCostAndPrepareString`: `gSpecialVar_0x8004` est utilisé directement comme index 0/1 sans borne locale. Une variable script corrompue ou hors plage peut indexer hors du tableau Daycare.
- Moyenne — `src/daycare.c:803-816`, symbole `_GiveEggFromDaycare`: aucune vérification de place dans la partie avant `gPlayerParty[PARTY_SIZE - 1]`; le chemin script doit normalement attendre un emplacement libre, mais l'écriture par défaut peut écraser ou confondre l'emplacement si l'état diverge.

## 5. Oublis & parties incomplètes
- Faible — `src/daycare.c:344-370,373-376`, fonctions `Debug_AddDaycareSteps`, `ClearAllDaycareData` explicites comme UNUSED; aucune consommation active identifiée.
- Faible — `src/daycare.c:432-435`, fonction `TriggerPendingDaycareMaleEgg`/`_TriggerPendingDaycareMaleEgg` conservée mais explicitement non active dans les chemins normaux.
- Faible — `src/daycare.c:650-660`, commentaire historique d'un bug IV: le chemin `BUGFIX` est conditionnel; la branche historique reste explicite selon la configuration.

## 6. Code bizarre / à revoir
- `src/daycare.c:269-279`, symbole `TakeSelectedPokemonFromDaycare`: écrit toujours le Pokémon retiré dans `gPlayerParty[PARTY_SIZE - 1]` avant `CompactPartySlots`, délégant ensuite l'emplacement réel à la compaction.
- `src/daycare.c:884-894`, symbole `TryProduceOrHatchEgg`: calcule la compatibilité seulement à chaque `steps & 0xff == 0xff`, puis compare une compatibilité à `(Random()*100)/USHRT_MAX`; la formule est sensible à l'ordre d'appel du RNG mais est intentionnelle pour les probabilités historiques.
