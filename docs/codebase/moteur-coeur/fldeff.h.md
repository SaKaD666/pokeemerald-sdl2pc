# `include/fldeff.h`

## 1. Carte d'identité
- **Fichier :** `include/fldeff.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui — `gSpritePalette_CutGrass` passé en non-`const` (`901d60a36` pour chargement dynamique depuis la ROM) et ajout de `RestoreFieldControlsAfterFailedMove()` (`384bcd962`).
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Déclare les fonctions et variables publiques des effets de terrain (capacités hors combat : Coupe, Escalator, E-Coque, Flash, Force, Doux Parfum, Téléport, Tunnel, Éclate-Roc).

## 3. Fonctionnement interne & contexte
- **Fonctions clés :**
  - Coupe : `SetUpFieldMove_Cut`, `FldEff_UseCutOnGrass`, `FldEff_UseCutOnTree`, `FldEff_CutGrass`, `FixLongGrassMetatilesWindowTop/Bottom`.
  - Escalator : `StartEscalator`, `StopEscalator`, `IsEscalatorMoving`.
  - E-Coque : `SetUpFieldMove_SoftBoiled`, `Task_TryUseSoftboiledOnPartyMon`, `ChooseMonForSoftboiled`.
  - Flash : `SetUpFieldMove_Flash`, `CB2_DoChangeMap`, `GetMapPairFadeToType`, `GetMapPairFadeFromType`.
  - Force / Doux Parfum / Téléport / Tunnel / Éclate-Roc : `SetUpFieldMove_*`, `FldEff_*`, `RestoreFieldControlsAfterFailedMove`.
- **État global :** `gSpritePalette_CutGrass` (`struct SpritePalette` non-`const`), `gPlayerFacingPosition` (`struct MapPosition`).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- `include/fldeff.h` possède les permissions exécutables (`100755`).
