# `battle_message.c`

## 1. Carte d'identité
- **Fichiers :** `src/battle_message.c`, `include/battle_message.h`
- **Module :** `combat-et-pokemon`
- **Modifié dans le fork :** Oui — ajout des types Gen modernes/Fairy, `sBattlerAbilities` passé à `u16`, `lastAbility` élargi à `u16`, viewport battle texte préparé directement pour SDL2 et offsets 16:9.
- **Statut :** `Critique`

## 2. Rôle exact dans le jeu
Centralise la construction des chaînes battle: sélection des textes d’introduction/send-out/retrait, expansion des placeholders entraîneur/monstre/move/item/ability/type, buffers numériques, affichage dans les fenêtres battle/Arena et vitesses PP/status. C’est la couche qui transforme les scripts/contrôleurs battle en chaînes lisibles pour `gDisplayedStringBattle`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé par les contrôleurs battle via `BufferStringBattle`, par les scripts via les commandes battle string, puis par `BattlePutTextOnWindow` pour remplir les fenêtres. Les données sont copiées depuis `gBattleBufferA` vers `gBattleTextBuff1/2/3` et `gBattleMsgDataPtr`.
- **Structures & état global :** `BattleMsgData`, trois `textBuffs[TEXT_BUFF_ARRAY_COUNT]`, `gBattleTextBuff1/2/3`, `gDisplayedStringBattle[512]`, `sBattlerAbilities[MAX_BATTLERS_COUNT]`, tables `gBattleStringsTable`, types/stat/grammar et `gBattleStruct`.
- **Fonctions clés :** `BufferStringBattle` choisit les chaînes contextuelles et restaure les données controller; `BattleStringExpandPlaceholders` résout les placeholders vers 512 octets; `ExpandBattleTextBuffPlaceholders` décode les buffers move/type/nick/species/ability/item; `BattlePutTextOnWindow` configure et imprime une fenêtre battle; `TryGetStatusString` associe les textes d’état.
- **Interactions avec le reste du dépôt :** appelé par tous les contrôleurs battle, `battle_script_commands.c`, `battle_interface.c`, `battle_arena.c`, evolution_scene, Contest et les modules resumant/affichage. Dépend de `battle.h`, `battle_controllers.h`, `battle_bg.h`, `battle_message.h`, `window.c`, `text.c`, `string_util.c`, `pokemon.c`, `item.c` et des données trainer/strings.

```mermaid
flowchart TD
  Controller[Controller battle/script] --> Buffer[BufferStringBattle]
  Buffer --> Table[gBattleStringsTable / chaîne spéciale]
  Table --> Expand[BattleStringExpandPlaceholders]
  Expand --> Buffers[text buffs 1-3]
  Buffers --> Resolve[nick/move/ability/item/type]
  Resolve --> Display[gDisplayedStringBattle 512]
  Display --> Window[BattlePutTextOnWindow]
  Window --> Printer[Text printer / window VRAM]
```

## 4. Défauts, bugs & risques techniques
- Critique — `src/battle_main.c:141-148` : `gDisplayedStringBattle[512]` est reconnu comme pouvant déborder sur le texte long de Juan, et `sFlickerArray[25]` suit l’array uniquement pour absorber cette corruption au lieu d’en corriger la taille. `BattleStringExpandPlaceholders` écrit sans borne destination dans `src/battle_message.c:2314-2810`, ce qui peut écraser des données valides si la constante 512 est dépassée.
- Critique — `include/battle_message.h:204-205,207-209` : `lastAbility` est passé à `u16`, mais `BattleMsgData::abilities` reste `u8 abilities[MAX_BATTLERS_COUNT]` alors que `src/battle_message.c:48` utilise `u16 sBattlerAbilities`; les abilities modernes >255 sont donc tronquées lors du transfert controller et les placeholders peuvent afficher une ID invalide.
- Haute — `src/battle_message.c:2302-2307` : plusieurs branches de placeholder ne posent pas `toCpy`, puis le code commun derefère `toCpy` avec `while (*toCpy != EOS)` sans vérification `toCpy != NULL`, comme déjà signalé dans la source. Un branchement B_TXT sans texte valide peut provoquer un dereference NULL.
- Moyenne — `src/battle_message.c:2238-2246` : `BufferStringBattle` vérifie `stringID >= BATTLESTRINGS_COUNT`, mais la branche table utilise ensuite `stringID - BATTLESTRINGS_TABLE_START` sans vérifier que `stringID` est au moins égal à cette borne; sous cette constante, l’index devient négatif lors d’un appel malformé.
- Moyenne — `src/battle_message.c:2768-2810` : `ExpandBattleTextBuffPlaceholders` utilise des tailles, offsets et index table sans validation complète des sous-structures: `hword`, move, type, species, ability, item et battler sont lus depuis des buffers controller potentiellement malformés.
- Moyenne — `src/battle_main.c:141` : les utilisateurs peuvent écrire dans `gDisplayedStringBattle` depuis plusieurs fichiers et `BattleStringExpandPlaceholders` n’a pas de paramètre de capacité; le plafond 512 n’est pas un contrat unique vérifié à l’appel.

## 5. Oublis & parties incomplètes
- Faible — `src/battle_message.c:54` : un `TODO` demande des noms moins vagues pour attacker/target/pkmn sans impact runtime immédiat.
- Faible — `src/battle_message.c:341,912,1296` : textes/entrées Battle Message marqués unused ou commentaires Unused; aucune implémentation active vérifiée pour ces branches.
- Faible — `src/battle_message.c:2881-2890` : un chargement de texte est explicitement unused dans `ChooseMoveUsedParticle`, confirmant une fonction historique résiduelle.

## 6. Code bizarre / à revoir
- Critique — `src/battle_main.c:141-148` : tampon sentinelle `sFlickerArray[25]` introduit pour absorber un débordement connu au lieu d’une vraie correction de capacité; dette technique directement liée à ce fichier.
- Haute — `src/battle_message.c:2314-2810` : l’expansion utilise des tables de décodage et des `gStringVar*`, avec des pointeurs locaux possiblement NULL, pas de compteur destination et aucun terminator de sécurité intermédiaire.
- Moyenne — `src/battle_message.c:1328-1346` : une table de particules type mesure 17 octets par entrée alors que le commentaire reconnaît que certaines chaînes dépassent `TEXT_BUFF_ARRAY_COUNT`; seule Electric est appelée dans l’exemple.
