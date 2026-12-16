# `berry.c`

## 1. Carte d'identité
- **Fichiers :** `include/berry.h`, `src/berry.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — `berry.c` provient du fork/port SDL2 mais son historique ajoute surtout des synchronisations pret et un changement explicitement conservé concernant le calcul de rendement; `ClearEnigmaBerries`, les tables et la logique centrale restent issues du code pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier définit les métadonnées de toutes les baies, les données Berry Crush, la baie Enigma personnalisée, ainsi que l’état et la croissance des pieds de baie. Il relie la sauvegarde aux interactions objet, aux scripts carte, au sac, à l’horloge et aux écrans/combats qui lisent les propriétés d’une baie.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ClearBerryTrees` est appelé à la création d’une partie; `BerryTreeTimeUpdate` est appelé par `clock.c` lors du calcul des minutes écoulées; `SetBerryTreesSeen` est appelé au déplacement de la caméra; les interactions sont appelées par les scripts et les commandes champ.
- **Structures & état global :** `gBerries[]` contient les propriétés statiques `struct Berry`; `gSaveBlock1Ptr->berryTrees[]` contient 128 `struct BerryTree` avec baie, stade, temps restant, rendement, arrosage et cycles de repousse; `gSaveBlock1Ptr->enigmaBerry` contient une `struct EnigmaBerry` exportable/importable pour la baie Enigma.
- **Fonctions clés :** `GetBerryInfo` retourne les données Enigma validées ou la baie standard; `BerryTreeGrow` fait avancer les cinq stades et calcule le rendement lors de la floraison; `BerryTreeTimeUpdate` traite les minutes hors ligne; `PlantBerryTree` initialise un pied; `ObjectEventInteractionWaterBerryTree` mémorise les quatre arrosages; `SetBerryTreesSeen` libère la croissance des pieds visibles.
- **Interactions avec le reste du dépôt :** appelé depuis [`clock.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/clock.c), [`field_camera.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/field_camera.c), [`new_game.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/new_game.c), [`scrcmd.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/scrcmd.c), les écrans berry/blender et le combat via `GetBerryInfo`.

```mermaid
flowchart LR
    Clock[clock.c] -->|minutes écoulées| Time[BerryTreeTimeUpdate]
    Time --> Grow[BerryTreeGrow]
    Grow --> Save[(berryTrees[])]
    Script[scrcmd.c / interactions objet] --> Plant[Plant / Water / Pick]
    Plant --> Save
    Camera[field_camera.c] --> Seen[SetBerryTreesSeen]
    Seen --> Save
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/berry.c:994-1138,1204,1255,1326` — `GetBerryTreeInfo`, `RemoveBerryTree`, `AllowBerryTreeGrowth`, `GetNumStagesWateredByBerryTreeId` et les fonctions qui indexent `berryTrees[]` n’effectuent aucune validation de `id` avant d’accéder à `gSaveBlock1Ptr->berryTrees[id]`. Les appels peuvent donc produire une lecture/écriture hors tableau si un bytecode ou un identifiant d’événement est corrompu ou étendu hors `BERRY_TREES_COUNT`.

## 5. Oublis & parties incomplètes
- Faible — `src/berry.c:940-944` — `ClearEnigmaBerries` est explicitement marquée « unused » et aucune référence active n’a été trouvée hors sa déclaration; l’état Enigma est malgré tout initialisé/sauvegardé via `SetEnigmaBerry` et `IsEnigmaBerryValid`.
- `Rien à signaler` pour les fonctions de croissance principales: elles possèdent des chemins actifs vérifiés.

## 6. Code bizarre / à revoir
- Faible — `src/berry.c:1214-1229` — le fork a explicitement retiré un correctif de rendement par arrondi; `CalcBerryYieldInternal` utilise désormais une sélection uniforme plus les arrondis vers le haut avec un commentaire indiquant qu’elle « préfère légèrement les rendements du milieu ». Cette variante doit être confirmée contre les modifications locales attendues.
- Faible — `src/berry.c:1078-1097` — `BerryTreeTimeUpdate` vide complètement un arbre dès que les minutes dépassent `durée de stade × 71`, seuil dépendant du type de baie; aucune documentation locale n’explique pourquoi 71 remplace exactement une limite de temps plus directe.
