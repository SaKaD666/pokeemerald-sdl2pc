# `slot_machine.h`

## 1. Carte d'identité
- **Fichiers :** `include/constants/slot_machine.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Non identifié — seules les étiquettes des six IDs et la constante de 12 machines proviennent de l'historique pret; aucun changement SDL2 propre visible.
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Ce header définit le nombre de machines physiques sélectionnées dans le Casino et les six niveaux de chance utilisés pour leurs probabilités. Les IDs servent à indexer les tables de tirages spéciaux et de biais du moteur de machines à sous.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** les macros sont utilisées lors de la sélection d'une machine dans `GetSlotMachineId` puis passent l'ID à `PlaySlotMachine_Internal`; `src/slot_machine.c` consulte ensuite cet ID dans les tables de probabilités.
- **Structures & état global :** aucune structure/donnée runtime n'est déclarée. `SLOT_MACHINE_COUNT` décrit 12 machines physiques; `NUM_SLOT_MACHINE_IDS` décrit six catégories de chance stockées dans les tables `[NUM_SLOT_MACHINE_IDS]`.
- **Fonctions clés / constantes structurantes :**
  - `SLOT_MACHINE_COUNT = 12` : taille des tableaux de sélection normale/service day dans `src/field_specials.c:1291-1318`.
  - `SLOT_MACHINE_UNLUCKIEST` à `LUCKIEST` : IDs 0–5 continus.
  - `NUM_SLOT_MACHINE_IDS = 6` : borne utilisée par les matrices de probabilité de `src/slot_machine.c:5330-5408`.
- **Interactions avec le reste du dépôt :** consommée par `src/field_specials.c` pour choisir une machine selon le trend, les événements PokeNews et le hasard, puis par `src/slot_machine.c` pour les probabilités, biais et tirages de mise.

```mermaid
flowchart LR
    A[GetSlotMachineId] -->|rnd % 12| B[ID machine 0-5]
    B --> C[PlaySlotMachine]
    C --> D[sSpecialDrawOdds]
    C --> E[sBiasProbabilities]
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après vérification de la continuité des IDs 0–5 et de leur utilisation dans les matrices dimensionnées par `NUM_SLOT_MACHINE_IDS`.

## 5. Oublis & parties incomplètes
- Rien à signaler. `SLOT_MACHINE_COUNT` est cohérent avec 12 entrées dans les deux tableaux de `src/field_specials.c:1291-1318`.

## 6. Code bizarre / à revoir
- **Faible — `include/constants/slot_machine.h:4-13` — deux notions distinctes :** `SLOT_MACHINE_COUNT` compte les machines physiques (12), tandis que `NUM_SLOT_MACHINE_IDS` compte les profils de chance (6); ce nommage doit rester séparé pour éviter de confondre la taille des positions physiques avec la dimension des probabilités.
