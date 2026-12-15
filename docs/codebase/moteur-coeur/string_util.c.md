# `string_util.c`

## 1. Carte d'identité
- **Fichiers :** `src/string_util.c`, `include/string_util.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (déplacé depuis `gflib/` lors de la réorganisation du dépôt)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Fournit l'ensemble des primitives de manipulation de chaînes encodées au format propriétaire GBA/Pokémon (terminées par `EOS = 0xFF`, avec codes de contrôle `EXT_CTRL_CODE_BEGIN` et placeholders `PLACEHOLDER_BEGIN`). Gère également les 4 buffers globaux partagés `gStringVar1` à `gStringVar4` utilisés partout dans le moteur (menus, dialogues, combats, scripts).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Bibliothèque utilitaire appelée à la demande par l'ensemble du moteur (`text.c`, `scrcmd.c`, `battle_message.c`, `menu.c`, interfaces, etc.).
- **Structures & état global :**
  - `gStringVar1[0x100]`, `gStringVar2[0x100]`, `gStringVar3[0x100]` (`EWRAM_DATA`, `src/string_util.c:6-8`) : buffers temporaires de 256 octets pour l'expansion de placeholders.
  - `gStringVar4[0x3E8]` (`EWRAM_DATA`, `src/string_util.c:9`) : buffer principal de 1000 octets pour les textes formatés.
  - `sUnknownStringVar[16]` (`EWRAM_DATA static`, `src/string_util.c:10`) : buffer vide utilisé par `PLACEHOLDER_ID_UNKNOWN`.
  - `sDigits` (`src/string_util.c:12`) et `sPowersOfTen` (`src/string_util.c:14-26`) : tables constantes pour la conversion numérique.
- **Fonctions clés :**
  - Copie / concaténation / longueur : `StringCopy`, `StringAppend`, `StringCopyN`, `StringAppendN`, `StringLength`, `StringFill`, `StringCopyPadded`, `StringFillWithTerminator`, `StringCopy_Nickname`, `StringGet_Nickname`, `StringCopy_PlayerName`.
  - Comparaison : `StringCompare`, `StringCompareN`, `StringCompareWithoutExtCtrlCodes` (ignore les séquences `EXT_CTRL_CODE_BEGIN`).
  - Conversion numérique : `ConvertIntToDecimalStringN`, `ConvertUIntToDecimalStringN`, `ConvertIntToHexStringN` (modes `STR_CONV_MODE_LEFT_ALIGN`, `RIGHT_ALIGN`, `LEADING_ZEROS`).
  - Placeholders & codes de contrôle : `StringExpandPlaceholders` (expansion récursive de `PLACEHOLDER_BEGIN`), `GetExpandedPlaceholder`, `StringBraille`, `GetExtCtrlCodeLength`, `StripExtCtrlCodes`, `WriteColorChangeControlCode`, `ConvertInternationalString`, `IsStringJapanese`, `IsStringNJapanese`.
- **Interactions avec le reste du dépôt :**
  - Dépend de `text.h` (codes de contrôle `EXT_CTRL_CODE_*`, `PLACEHOLDER_*`), `strings.h` (`gText_ExpandedPlaceholder_*`), `global.h` (`gSaveBlock2Ptr`, `EOS`).
  - Appelé par quasi-totalité des modules du jeu (overworld, combat, menus, texte).

## 4. Défauts, bugs & risques techniques
- **Accès hors bornes dans `ConvertIntToDecimalStringN` et `ConvertUIntToDecimalStringN` (`src/string_util.c:167`, `src/string_util.c:223`) :** `sPowersOfTen[n - 1]` est indexé sans vérifier que `1 <= n <= 10` (`ARRAY_COUNT(sPowersOfTen)`). Si `n == 0` ou `n > 10`, lecture hors limites.
- **Overflow signé (UB) dans `ConvertIntToHexStringN` (`src/string_util.c:282-283`) :** `largestPowerOfSixteen` est un `s32` multiplié par 16 dans une boucle `for (i = 1; i < n; i++)`. Pour `n >= 9`, comportement indéfini par dépassement d'entier signé.
- **Incohérence `EXT_CTRL_CODE_PLAY_SE` dans `StringExpandPlaceholders` (`src/string_util.c:367-371` vs `src/string_util.c:677`) :** `GetExtCtrlCodeLength` déclare `EXT_CTRL_CODE_PLAY_SE` sur 3 octets (comme `EXT_CTRL_CODE_PLAY_BGM`), mais `StringExpandPlaceholders` ne gère que `EXT_CTRL_CODE_PLAY_BGM` dans son `switch` et laisse `EXT_CTRL_CODE_PLAY_SE` tomber dans `default:` (2 octets copiés seulement), ce qui corrompt la suite de la chaîne si un texte contient ce code.
- **Boucle infinie potentielle dans `IsStringLengthAtLeast` (`src/string_util.c:154-158`) :** Le compteur `i` est un `u8` comparé à `s32 n`. Si `n > 255`, `i` boucle indéfiniment. De plus, la fonction ne s'arrête pas à `EOS` et retourne `TRUE` dès qu'un octet quelconque avant `n` est non nul et différent de `EOS`.
- **Lecture hors chaîne dans `StringCopyN_Multibyte` (`src/string_util.c:578-579`) :** Si `CHAR_EXTRA_SYMBOL` est immédiatement suivi de `EOS`, la fonction copie `EOS` et avance `src` au-delà du terminateur.

## 5. Oublis & parties incomplètes
- **Valeurs négatives non gérées dans `ConvertIntToDecimalStringN` et `ConvertIntToHexStringN` (`src/string_util.c:180`, `src/string_util.c:296`) :** Un `s32 value` négatif produit un `digit` hors `[0..9]` / `[0..0xF]` et affiche `CHAR_QUESTION_MARK` (`?`) au lieu d'un signe `-`.

## 6. Code bizarre / à revoir
- **Duplication entre `ConvertIntToDecimalStringN` et `ConvertUIntToDecimalStringN` (`src/string_util.c:163-273`) :** Les deux fonctions sont quasi identiques (seul le type de `value` et `temp` diffère).
- **Troncature `u8` dans `ConvertInternationalString` (`src/string_util.c:743-746`) :** `StringLength(s)` retourne un `u16` stocké dans `u8 i` avant décalage de 2 octets.
