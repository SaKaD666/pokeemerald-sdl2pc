# `berry_powder.c`

## 1. Carte d'identité
- **Fichiers :** `include/berry_powder.h`, `src/berry_powder.c`
- **Module :** Combat et Pokémon
- **Modifié dans le fork :** Oui — aucune modification fonctionnelle récente détectée dans les cinq derniers commits; modernisation cosmétique des palettes et marquages `UNUSED`, les implémentations principales restent pret.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier stocke, chiffre, décrypte, crédite, débite et affiche la poudre de baies obtenue au Berry Crush. Il fournit les helpers appelés par les scripts de Slateport et les routines de mini-jeu, ainsi qu’un petit menu vendeur.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** la valeur est remise à zéro dans `new_game.c`; elle suit les changements de clé de chiffrement dans `load_save.c`; `berry_crush.c` crédite le résultat du mini-jeu; les specials définis dans `data/specials.inc` servent les scripts du vendeur.
- **Structures & état global :** `gSaveBlock2Ptr->berryCrush.berryPowderAmount` contient un u32 XOR avec `gSaveBlock2Ptr->encryptionKey`; `sBerryPowderVendorWindowId` conserve l’identifiant de fenêtre menu.
- **Fonctions clés :** `SetBerryPowder` chiffre une valeur; `DecryptBerryPowder` applique le XOR; `GiveBerryPowder` crédite jusqu’à `MAX_BERRY_POWDER` et indique la saturation; `TakeBerryPowder` débite la valeur de `gSpecialVar_0x8004`; `Display/RemoveBerryPowderVendorMenu` dessine une fenêtre courte.
- **Interactions avec le reste du dépôt :** appelée par [`berry_crush.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/berry_crush.c:1123), [`item_use.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/item_use.c:660), [`load_save.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/load_save.c:334), [`new_game.c`](/home/sakad/Botis/pokeemerald-sdl2pc/src/new_game.c:217) et les specials [`data/specials.inc`](/home/sakad/Botis/pokeemerald-sdl2pc/data/specials.inc:480).

```mermaid
flowchart LR
    Result[berry_crush.c] --> Give[GiveBerryPowder]
    Script[script Slateport] --> Check[HasEnoughBerryPowder]
    Script --> Take[TakeBerryPowder]
    Give --> Save[(berryPowderAmount XOR key)]
    Take --> Save
    Save --> Get[GetBerryPowder]
    Get --> UI[Menu/ItemUse]
```

## 4. Défauts, bugs & risques techniques
- Moyenne — `src/berry_powder.c:162-175` — `DecryptBerryPowder(powder) + amountToAdd` est un addition u32 non vérifiée avant le contrôle `> 99999`. Si une sauvegarde corrompue décrypte à une valeur proche de `UINT32_MAX`, le cumul peut wrap et revenir sous le plafond sans correction réelle; en outre `SetBerryPowder` ne borne pas sa valeur passée par l’appelant.
- Faible — `src/berry_powder.c:188-195` — `TakeBerryPowder` lit `gSpecialVar_0x8004` sans borne locale; le garde vérifie déjà la suffisance, mais une éventuelle variation 32-bit reste dépendante de la commande script.

## 5. Oublis & parties incomplètes
- Faible — `src/berry_powder.c:18-113` — plusieurs tables `sBerryPowderBgTemplates`, `sUnknown` et `sBerryPowderWindowTemplates` sont explicitement `UNUSED`; aucun chemin actif vérifié ne les utilise, elles semblent être des artefacts de l’implémentation originale/menu abandonnée.
- Faible — `src/berry_powder.c:178-186` — `TakeBerryPowder_` est conservée comme `UNUSED` alors que sa variante publique utilise `gSpecialVar_0x8004`; aucune autre API de retrait par argument n’est exportée.

## 6. Code bizarre / à revoir
- Faible — `src/berry_powder.c:128-201` — toutes les opérations passent par des pointeurs vers le champ sauvegardé, puis par XOR avec la clé; la fonction publique `SetBerryPowder` accepte arbitrairement un pointeur externe, sans API typée ni garde sur son appartenance à `berryCrush`.
- Faible — `src/berry_powder.c:204-231` — les offsets UI (`26,17`, palette `13`, taille `7×4`, base tile `0x21C/0x21D`) sont codés en dur sans constantes locales.
