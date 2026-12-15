# `mystery_event_msg.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_event_msg.c`, `include/mystery_event_msg.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Non — catalogue de chaînes historique conservé sans changement fonctionnel constaté dans les cinq derniers commits ciblés.
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Ce fichier centralise les chaînes affichées lors de l'application d'un événement Mystery Event: baies, ruban spécial, Pokédex National, mot rare, Pokémon envoyé ou refusé, nouvel entraîneur et incompatibilité de données. Il fournit aussi une chaîne déclarée pour un adversaire du Battle Tower qui n'est pas raccordée actuellement au script.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Les chaînes sont des objets globaux constants compilés en données. Elles sont récupérées par `mystery_event_script.c` après traitement d'une commande Mystery Event, puis développées avec `StringExpandPlaceholders` dans `gStringVar4` avant affichage par `mystery_event_menu.c`.
- **Structures & état global :** Aucun état mutable propre au fichier. Les variables temporaires sont celles du moteur: `gStringVar1`, `gStringVar2` et surtout `gStringVar4`. Les chaînes restent externes via `include/mystery_event_msg.h`.
- **Fonctions clés :** Ce fichier ne contient aucune fonction: il expose onze tableaux `u8` terminés implicitement par l'encodage du moteur. Les placeholders `{STR_VAR_1}` et `{STR_VAR_2}` sont interprétés plus tard par `StringExpandPlaceholders`.
- **Interactions avec le reste du dépôt :** `mystery_event_script.c:16` inclut le header et consomme les messages de baie, ruban, Pokédex, mot rare, Pokémon, entraîneur et incompatibilité. `mystery_event_menu.c` affiche ces textes après réception via `gStringVar4`.

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture intégrale et vérification des appelants. Le texte à destination du joueur est statique et ne manipule aucune mémoire localement.

## 5. Oublis & parties incomplètes
- `gText_MysteryEventNewAdversaryInBattleTower` dans `src/mystery_event_msg.c:12` et son symbole dans `include/mystery_event_msg.h:13` n'ont aucun appel ni aucune référence hors ces déclarations. Le texte est donc actuellement une chaîne morte.

## 6. Code bizarre / à revoir
- Le catalogue mélange des messages activement utilisés avec une chaîne historique sans consommateur confirmé dans `src/mystery_event_msg.c:3-13`. L'origine exacte du cas Battle Tower reste à vérifier dans les données/script historiques; les preuves disponibles ne montrent aucune commande qui la sélectionne.
