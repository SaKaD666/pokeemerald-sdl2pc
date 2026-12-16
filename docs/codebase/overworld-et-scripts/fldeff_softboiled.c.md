# `fldeff_softboiled.c`

## 1. Carte d'identité
- **Fichiers :** `src/fldeff_softboiled.c`, `include/fldeff.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non visible — aucune différence fonctionnelle significative n'a été trouvée avec les branches amont examinées; seules les modifications historiques communes au dépôt apparaissent.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente le choix et le transfert de PV pour le field move Softboiled/Milk Drink. Il vérifie que le Pokémon utilisateur est assez en forme, ouvre la sélection de cible dans le menu de groupe, retire jusqu’à un cinquième des PV maximum à l’utilisateur puis restaure la cible.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `SetUpFieldMove_SoftBoiled()` est appelé par `sFieldMoveCursorCallbacks[FIELD_MOVE_SOFT_BOILED/MILK_DRINK]` dans `src/party_menu.c:3764-3775`. `ChooseMonForSoftboiled()` initialise `PARTY_ACTION_SOFTBOILED` et affiche le menu cible. Le callback `Task_HandleChooseMonInput` appelle `Task_TryUseSoftboiledOnPartyMon()` après sélection.
- **Structures & état global :** utilise `gPlayerParty`, `gPartyMenu.slotId` (utilisateur), `gPartyMenu.slotId2` (cible), `gTasks` et les callbacks de suivi de `party_menu.c`. Aucune allocation ni ressource native.
- **Fonctions clés :** `SetUpFieldMove_SoftBoiled()` exige les PV courants supérieurs à `maxHp/5`; `ChooseMonForSoftboiled()` configure la cible; `Task_TryUseSoftboiledOnPartyMon()` valide la cible puis lance les deux animations HP; `Task_SoftboiledRestoreHealth()` restaure la cible; `Task_DisplayHPRestoredMessage()` affiche le montant; `Task_FinishSoftboiled()` clôt le choix.
- **Interactions avec le reste du dépôt :** appelé depuis `src/party_menu.c` via `include/fldeff.h:20-23`; utilise `PartyMenuModifyHP()` dans `src/party_menu.c:1867-1897`, les constantes `PARTY_ACTION_SOFTBOILED`, les sons `SE_USE_ITEM/SE_SELECT` et les chaînes localisées de `strings.h`.

```mermaid
flowchart TD
    A[Field move sélectionné] --> B[SetUpFieldMove_SoftBoiled]
    B --> C[ChooseMonForSoftboiled]
    C --> D[Task_HandleChooseMonInput]
    D --> E[Task_TryUseSoftboiledOnPartyMon]
    E --> F{Cible valide?}
    F -- non --> G[CantUseSoftboiledOnMon]
    F -- oui --> H[PartyMenuModifyHP utilisateur -1]
    H --> I[Task_SoftboiledRestoreHealth]
    I --> J[PartyMenuModifyHP cible +1]
    J --> K[Message puis retour choix]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/fldeff_softboiled.c:46-48` : `Task_TryUseSoftboiledOnPartyMon()` accepte `recipientPartyId == PARTY_SIZE` avec `> PARTY_SIZE` au lieu de `>= PARTY_SIZE`. Une cible égale à 6 passe à `GetMonData(&gPlayerParty[6], ...)` et peut lire hors du tableau de 6 Pokémon selon `PARTY_SIZE`.
- Moyenne — `src/fldeff_softboiled.c:71` : `Task_SoftboiledRestoreHealth()` calcule `hpDifference` avec `GetMonData(&gPlayerParty[gPartyMenu.slotId])`, donc les PV maximum de l’utilisateur, même si l’opération doit restaure `recipientPartyId/gPartyMenu.slotId2`. Le montant cible est alors trop grand ou trop petit lorsque les deux Pokémon ont des HP max différents; `PartyMenuModifyHP()` limite en fin de compte à `tMaxHP`, mais le nom de montant affiché peut aussi rester lié au mauvais nombre d’itérations.

## 5. Oublis & parties incomplètes
- Faible — `src/fldeff_softboiled.c:23-29` : `SetUpFieldMove_SoftBoiled()` appelle deux fois `GetCursorSelectionMonId()` sans cacher le résultat; aucun cas limite ne vérifie directement l’état du curseur, mais l’appel aux fonctions est aussi utilisé pour la cible initiale.
- `Rien à signaler` pour les fonctions non implémentées ou stubs: toutes les fonctions publiques/statiques ont un traitement actif.

## 6. Code bizarre / à revoir
- Faible — `src/fldeff_softboiled.c:63-71` : le coût comme le gain sont animés séparément avec des appels successifs à `PartyMenuModifyHP()` plutôt qu’une seule transaction; une tâche ou une interruption peut laisser l’utilisateur en état partiel si la deuxième phase échoue. Le chemin normal passe toutefois correctement du suivi utilisateur au suivi cible.
