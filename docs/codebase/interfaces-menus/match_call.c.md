# `match_call.c`

## 1. Carte d'identité
- **Fichiers :** `src/match_call.c`, `include/match_call.h`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Oui — la fenêtre textuelle Match Call est recentrée pour l'affichage SDL2 wide à partir de `sMatchCallTextWindow`, tandis que les anciens chemins GBA ont été supprimés.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier gère les appels Match Call entrants du PokéNav : sélection du dresseur enregistré, fréquence des appels, choix du sujet, génération du texte avec variables dynamiques, animation de l'appel et nettoyage de la fenêtre. Il fournit aussi le cadre graphique réutilisé par certains écrans PokéNav Match Call et l'évaluation du Pokédex annoncée par Professor Birch.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `TryStartMatchCall()` est appelé depuis `src/field_control_avatar.c` pendant le contrôle du terrain. `StartMatchCallFromScript()` est appelé par `src/field_message_box.c` pour un appel déclenché depuis le script. Les écrans PokéNav utilisent `SelectMatchCallMessage()`, `LoadMatchCallWindowGfx()` et `DrawMatchCallTextBoxBorder()` depuis les modules `pokenav_match_call_*`.
- **Structures & état global :** `MatchCallState` contient les compteurs minutes/pas, le dresseur actif et l'origine script. `MatchCallTrainerTextInfo` relie chaque dresseur rematch à ses sujets de texte. L'état est stocké dans deux objets `EWRAM_DATA` statiques. Les chaînes utilisent `gStringVar1` à `gStringVar4`.
- **Fonctions clés :** `TryStartMatchCall()` applique toutes les conditions de déclenchement aléatoire; `SelectMatchCallMessage()` choisit demande rematch, souvenir de combat ou sujet général; `BuildMatchCallString()` remplit les noms, cartes, espèces, installations et streaks; la machine `ExecuteMatchCall()` charge les graphismes, imprime le texte, anime puis ferme l'appel.
- **Interactions avec le reste du dépôt :** Appelle les APIs des sauvegardes, cartes, objets d'overworld, Pokédex, RTC, trainers, rematches et wild encounters. Elle est appelée par le contrôle joueur, les messages de script et les sous-écrans Match Call du PokéNav. Fiches liées disponibles: [field_message_box.c](../overworld-et-scripts/field_message_box.c.md), [rematches.h](../moteur-coeur/rematches.h.md).

```mermaid
flowchart TD
  A[Champ / script] --> B[TryStartMatchCall / StartMatchCallFromScript]
  B --> C[ExecuteMatchCall]
  C --> D[GFX / fenêtre]
  D --> E[SelectMatchCallMessage]
  E --> F[Variables dynamiques]
  F --> G[Impression / attente A/B]
  G --> H[Nettoyage / dégel joueur]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/match_call.c:1519-1528`, symbole `GetTrainerMatchCallId`: parcourt `sMatchCallTrainers` sans borne ni sentinelle. Si un identifiant valide pour `gRematchTable` mais absent de la table locale est fourni à `SelectMatchCallMessage()`, la fonction continue hors tableau jusqu'à trouver une valeur ou rencontrer une mémoire arbitraire.
- Faible — `src/match_call.c:1172-1176`, symbole `StartMatchCallFromScript`: le paramètre `message` est ignoré. Le contrat fonctionne uniquement parce que l'appelant a déjà copié son texte dans `gStringVar4` dans `src/field_message_box.c:84-86`; une autre utilisation directe pourrait afficher un contenu incohérent.

## 5. Oublis & parties incomplètes
- `src/match_call.c:102-103`, symbole `MatchCallTrainerTextInfo.unused`: champ réservé `unused` conservé dans toute la table sans lecture identifiée.
- `src/match_call.c:1226`, symbole `ExecuteMatchCall`: `data[1]` est explicitement remis à zéro avec le commentaire « Never read » et ne contient donc aucun état actif.
- Rien d'autre de bloquant: aucune branche TODO/FIXME ou stub SDL2 laissé dans les fonctions principales.

## 6. Code bizarre / à revoir
- `src/match_call.c:1535-1538`, symbole `GetBattleMatchCallText`: un `textId` nul déclenche `SpriteCallbackDummy(NULL)` comme reliquat de débogage. Cela ne sélectionne aucune donnée utile et masque surtout une incohérence de table.
- `src/match_call.c:1232-1237`, symbole `sMatchCallTextWindow`: recentrage SDL2 dépend directement de `DISPLAY_WIDTH`, `DISPLAY_HEIGHT` et d'une largeur constante de 28 tuiles; c'est spécifique au port wide et à surveiller lors d'un changement de résolution.
- `src/match_call.c:1755-1757`, symbole `PopulateSpeciesFromTrainerLocation`: la première vérification du terminateur wild header est décrite par le commentaire « ??? This check is nonsense. » et devrait être remplacée par une borne explicite du tableau si possible.
