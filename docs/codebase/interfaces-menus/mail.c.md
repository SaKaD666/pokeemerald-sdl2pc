# `mail.c`

## 1. Carte d'identité
- **Fichiers :** `src/mail.c`, `include/mail.h`
- **Module :** Interfaces et menus
- **Modifié dans le fork :** Oui — la structure `MailRead` stocke désormais une copie de `struct Mail` au lieu d’un pointeur; adaptation du viewport via `SetFrameViewToGbaSize(TRUE/FALSE)` autour de l’écran wide; retrait du second window; cleanup VBlank ajouté avant retour callback; offset commentaires GBA retirés.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier affiche la lettre attachée à un objet Lettre : choisit le graphisme/palette selon le type de mail, décompresse le fond, convertit les mots Easy Chat en texte, affiche la signature internationale, crée éventuellement l’icône Pokémon pour Bead/Dream Mail et ferme l’écran sur A/B avant d’appeler le callback de retour.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `ReadMail` copie/alloue `sMailRead`, valide grossièrement le type de lettre, configure la layout et enregistre `exitCallback`, puis installe `CB2_InitMailRead`. `MailReadBuildGraphics` construit les BG/fenêtres/graphismes sur plusieurs états. `CB2_MailRead` anime l’icône et dispatch le callback d’état. `CB2_ExitMailReadFreeVars` libère palette/sprite/BG/windows et restaure le callback principal.
- **Structures & état global :** `sMailRead` contient texte Easy Chat, signature, copie `struct Mail`, dimensions, type/mail icon, sprite mon, fonctions parser, layout, deux buffers de tilemap 0x1000 chacun. Les tables `sMailGraphics` et `sMailLayouts_Wide/Tall` indexent par `ITEM_TO_MAIL(itemId)-FIRST_MAIL_INDEX`.
- **Fonctions clés :** `ReadMail` initialise; `MailReadBuildGraphics` charge/decompresse le fond et les palettes; `BufferMailText` convertit les lignes Easy Chat; `PrintMailText` place les lignes/signature; `VBlankCB_MailRead` traite OAM/palettes; `CB2_ExitMailReadFreeVars` détruit les ressources et invoque le callback parent.
- **Interactions avec le reste du dépôt :** appelé par `ItemUseOutOfBattle_Mail`, lecture courrier via Pokemon/party/storage/trade/record mixing; dépend de `easy_chat.c`, `pokemon_icon.c`, `mail_data.c`, `overworld.c`, `bg.c`, `window.c`, `menu.c`, `text.c`, `palette.c`, `gpu_regs.c`, `malloc.c`, `platform/framedraw.h`.

```mermaid
stateDiagram-v2
    [*] --> ReadMail
    ReadMail --> AllocateMailRead
    AllocateMailRead --> InitGraphics
    InitGraphics --> LoadPaletteAndTiles
    LoadPaletteAndTiles --> BufferEasyChat
    BufferEasyChat --> DrawText
    DrawText --> WaitAOrB
    WaitAOrB --> FadeOut
    FadeOut --> FreeResources
    FreeResources --> ExitCallback
```

## 4. Défauts, bugs & risques techniques
- **Allocation principale sans garde.** `ReadMail` alloue `sMailRead` avec `AllocZeroed` puis écrit immédiatement plusieurs champs à `src/mail.c:446-498`. Un échec d’allocation peut déréférencer NULL avant tout affichage.
- **Type de mail indexé sans borne.** `ITEM_TO_MAIL(mail->itemId)` est utilisé pour indexer `sMailGraphics`, les layouts Wide/Tall et les tables via `sMailRead->mailType` à `src/mail.c:456-473,551-574,649-651`. `IS_ITEM_MAIL` limite seulement ce cas, mais les structures peuvent recevoir un ID de mail hors plage; le fallback ne vérifie pas explicitement la borne avant indexer les layouts.
- **Texte Easy Chat peut dépasser le buffer de lignes.** `BufferMailText` additionne `numWords` selon `layout->numLines` puis lit `sMailRead->mail.words[numWords]` à `src/mail.c:646-652`. Le layout a jusqu’à 9 mots par lettre, mais le nombre/volume réel vient de `struct Mail` sans validation locale que toutes les lignes sont dans les limites de `words`/message.
- **Sprite monicône non vérifié.** `CreateMonIconNoPersonality` est stocké puis déréférencé plus tard à `src/mail.c:600-609,739-744`; l’ID peut être `MAX_SPRITES` après saturation et provoquer un accès hors `gSprites` au cleanup.
- **Callback de sortie potentiellement NULL.** `ReadMail` copie `exitCallback` sans garde à `src/mail.c:496-498`, puis `CB2_ExitMailReadFreeVars` appelle `SetMainCallback2(exitCallback)` à `src/mail.c:733-753`. Un appel externe avec callback NULL laisse un callback principal invalide.

## 5. Oublis & parties incomplètes
- **Champ graphique legacy inutilisé.** `struct MailGraphics.unused` conserve des valeurs 0x140–0x520 pour chaque lettre à `src/mail.c:50-53,135-228`, mais aucune lecture n’est faite dans le reste du fichier.
- **Layout Wide conservé mais branche internationale désactivée.** `international=TRUE` est forcé à `src/mail.c:452-453` et la branche `FALSE` « Never reached. JP only? » reste à `src/mail.c:465-471`; les layouts Wide sont donc conservés sans chemin actif identifié.
- **Parsers conservés sans lecture locale.** `parserSingle/parserMultiple` sont initialisés à `src/mail.c:454-455` mais `BufferMailText` appelle directement `ConvertEasyChatWordsToString`; les pointeurs ne servent pas au dispatch actuel.

## 6. Code bizarre / à revoir
- **Deux branches international/layout dupliquées.** Malgré `international=TRUE`, le switch conserve les layouts Wide/Tall et un commentaire « Never reached » à `src/mail.c:452-471`; cela complique la raison du choix layout.
- **Mélange état/copy de Mail.** `sMailRead` contient une copie par valeur de `struct Mail` en plus des buffers 8×64/nom/width/layout à `src/mail.c:57-77`; forkise le pointeur GBA historique en ownership implicite dans une grande allocation heap.
- **Valeurs graphiques commentées par des tailles.** Les champs `unused` portent des constantes 0x140–0x520 héritées sans nom ni usage à `src/mail.c:135-228`, rendant impossible de distinguer valeur historique, taille ou offset.
