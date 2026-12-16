# `event_scripts.h`

## 1. Carte d'identité
- **Fichiers :** `include/event_scripts.h`
- **Module :** Overworld et scripts
- **Modifié dans le fork :** Oui — ajout des scripts followers, des textes TV Battle Tower/secret bases, des scripts QoL field moves et d'autres symboles fork, en plus des déclarations amont historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier est le catalogue central des prototypes externes des scripts `.inc` et des chaînes utilisées comme tableaux `const u8[]` par le moteur. Il permet aux fichiers C d’appeler des scripts sous forme de pointeurs C, sans leur donner d’adresse physique compilée dans chaque unité.

Il couvre notamment les événements trainer, baies, TV, concours, menus, bases secrètes, field moves, followers, pyramide, objets cachés, PC, loupés de warp et scripts overworld.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** ce header ne s’exécute pas. Il est inclus par les modules C; les symboles sont résolus vers des tableaux de bytecode générés depuis `data/scripts/*.inc` ou vers des chaînes compilées.
- **Structures & état global :** aucune structure; 613 déclarations `extern const u8 <symbole>[]` dans un seul namespace global. La majorité des entrées sont des chaînes TV/texte, les autres sont des points d’entrée de script (`EventScript_*`, `AbnormalWeather_*`, `SecretBase_*`, etc.).
- **Fonctions clés :** les consommateurs passent les pointeurs à `ScriptContext`, `ScriptJump`, `ScriptCall`, `RunScriptImmediately` ou aux fonctions de callback `ScrCmd_*`. `src/scrcmd.c:2080-2081` saute/appelle par exemple `EventScript_FollowerEnd` et `EventScript_FollowerLovesYou`; `src/field_control_avatar.c` utilise des scripts PC/TV/objets; `src/overworld.c` utilise les scripts de respawn, warp et interactions.
- **Interactions avec le reste du dépôt :** inclus dans 25 fichiers C vérifiés, dont `scrcmd.c`, `overworld.c`, `field_control_avatar.c`, `event_object_movement.c`, `item_use.c`, `tv.c`, `secret_base.c`, `battle_setup.c` et les modules field effect. Les définitions se trouvent principalement sous `data/scripts/*.inc` et dans les fichiers texte/scripts assemblés associés.

```mermaid
flowchart LR
    Header[event_scripts.h extern declarations] --> C[Modules C / scrcmd.c / overworld.c]
    C --> VM[Script VM / ScriptCall / ScriptJump]
    Scripts[data/scripts/*.inc] --> Linker[Symboles bytecode/textes]
    Linker --> Header
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture intégrale. Cependant, les deux entrées `EventScript_TestSignpostMsg` et `EventScript_CableBoxResults` sont chacune déclarées deux fois dans le même header (`include/event_scripts.h:30,377,548,561`). Les déclarations externes répétées sont autorisées par C, sans corruption ni mauvais lien détecté, mais elles peuvent produire des divergences lors d’éditions futures.

## 5. Oublis & parties incomplètes
Rien à signaler pour les familles principales. Plusieurs groupes sont incomplets par nature: certains noms sont des chaînes textuelles, pas des scripts exécutables, et certains symboles fork ont des rôles isolés. Le header ne possède pas de section ou validation explicite permettant de distinguer ces deux catégories.

## 6. Code bizarre / à revoir
- Faible — `include/event_scripts.h:1-613` : 613 déclarations sont regroupées dans un seul header sans séparation structurée par sous-système. Cette taille mélange scripts trainer, TV, field moves, followers, secret bases, battle pyramid, chaînes Mauville et liens, ce qui complique la maintenance et les recherches.
- Faible — `include/event_scripts.h:30,377` : `EventScript_TestSignpostMsg` est redéclaré dans deux blocs.
- Faible — `include/event_scripts.h:548,561` : `EventScript_CableBoxResults` est redéclaré dans deux blocs.
