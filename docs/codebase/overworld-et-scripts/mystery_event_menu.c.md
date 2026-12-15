# `mystery_event_menu.c`

## 1. Carte d'identité
- **Fichiers :** `src/mystery_event_menu.c`, `include/mystery_event_menu.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — la mise en page a été adaptée au canevas native 16:9, puis les chemins GBA/conditonnels ont été retirés; le tampon de script a aussi remplacé `gDecompressionBuffer` par un buffer statique aligné local.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente l'écran « Mystery Event » du menu principal. Il ouvre une liaison câblée, attend exactement deux joueurs compatibles, reçoit puis exécute un programme de script Mystery Event, affiche les messages d'état et redémarre ensuite le jeu proprement en cas de fin ou d'annulation.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ACTION_MYSTERY_EVENTS` dans `src/main_menu.c:1093` appelle `CB2_InitMysteryEventMenu` comme nouveau callback principal. L'initialisation configure les BG, fenêtres, VBlank, musique et passe à `CB2_MysteryEventMenu`, une machine à états pilotée par `gMain.state`.
- **Structures & état global :** `sBgTemplates` et `sWindowTemplates` décrivent le BG 0 et les fenêtres message/chargement. Le code utilise `gMain.state`, `gLinkType`, `gLinkStatus`, `gLinkPlayers`, `gReceivedRemoteLinkPlayers`, `gStringVar4` et les services de tâches/palette. Le fork utilise `sMysteryEventScriptBuf[0x7D4]`, statique aligné sur 4 octets, pour recevoir/exécuter le script de l'événement.
- **Fonctions clés :** `CB2_InitMysteryEventMenu` initialise l'écran et installe le callback; `VBlankCB` transfère OAM, sprites et palettes; `CB2_MysteryEventMenu` pilote tout le protocole; `GetEventLoadMessage` traduit un statut Mystery Event en texte; `PrintMysteryMenuText` affiche le message dans une fenêtre.
- **Interactions avec le reste du dépôt :** Appelé depuis `src/main_menu.c:1093`. Délègue l'interprétation à `RunMysteryEventScript` dans `src/mystery_event_script.c:89-95`. Utilise les services de liaison de `link.c`, les fenêtres/BG, les tâches, les sons et les sauvegardes. Les scripts Mystery Event disposent de leur propre table d'opcodes dans `scrcmd.c` et des commandes déclarées dans `include/mystery_event_script.h`.

```mermaid
stateDiagram-v2
  [*] --> Initialisation: CB2_InitMysteryEventMenu
  Initialisation --> AttenteLien: callback CB2_MysteryEventMenu
  AttenteLien --> Chargement: A avec 2 joueurs
  Chargement --> VerificationLangue: connexion établie
  VerificationLangue --> Reception: langues compatibles
  Reception --> ExecutionScript: blocs reçus puis clôture du lien
  ExecutionScript --> AffichageResultat
  AffichageResultat --> [*]: A puis fondu
  AttenteLien --> Annulation: B
  Annulation --> [*]: fondu puis DoSoftReset
```

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique confirmé après vérification du contexte. Le sous-système reste sensible aux erreurs de protocole parce que le résultat d'échange et les transitions sont principalement contrôlés par des états numériques, mais aucune lecture hors bornes ou déréférence explicitement invalide n'a été identifiée.

## 5. Oublis & parties incomplètes
- `sUnused` dans `src/mystery_event_menu.c:27` est déclaré, écrit dans l'état 13 puis dans aucune lecture utile. Il s'agit d'un résidu historique sans effet fonctionnel.
- Les succès `MEVENT_STATUS_SUCCESS` dans `GetEventLoadMessage` renvoient FALSE mais ne remplacent aucun texte: `src/mystery_event_menu.c:115-129`. Le message affiché ensuite dépend donc du contenu préexistant de `gStringVar4`; le chemin mérite un test explicite.

## 6. Code bizarre / à revoir
- La boucle principale utilise quinze états numériques 0–16 sans enum dans `src/mystery_event_menu.c:131-305`, ce qui rend les sauts vers 13/15 difficiles à auditer.
- Le fork expose deux politiques de mise en page possibles historiques dans le dépôt, mais le fichier actif conserve directement une géométrie 16:9 64×32 dans `src/mystery_event_menu.c:35-63,107`. Cette adaptation doit rester cohérente avec les valeurs des fenêtres et le moteur SDL2.
