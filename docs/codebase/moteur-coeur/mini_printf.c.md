# `mini_printf.c`

## 1. Carte d'identité
- **Fichiers :** `src/mini_printf.c`, `include/mini_printf.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Ajouté par le fork (provient de `pokeemerald` / `mludvig/mini-printf`, adapté pour AGB avec support de `%S` et ajout récent de `%b` dans le commit `efc151412`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémentation minimale de `vsnprintf` destinée au logging de debug (`AGBPrintf`, `MgbaPrintf` dans `src/libisagbprn.c`) lorsque `PRETTY_PRINT_HANDLER == PRETTY_PRINT_MINI_PRINTF` (défini dans `include/config.h`). Elle évite de dépendre de la `libc` sur GBA tout en ajoutant le spécificateur personnalisé `%S` pour décoder à la volée les chaînes encodées par `preproc` (table de caractères Pokémon).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé uniquement en build debug (`#ifndef NDEBUG`) par `AGBPrintf` (`src/libisagbprn.c:100`, `188`) et `MgbaPrintf` (`src/libisagbprn.c:234`). En `NDEBUG`, `include/mini_printf.h:43-44` remplace les fonctions par des macros vides.
- **Structures & état global :** Aucune variable globale. Utilise `struct mini_buff` (`src/mini_printf.c:44-48`) sur la pile pour suivre `buffer`, `pbuffer` et `buffer_len`.
- **Fonctions clés :**
  - `mini_vsnprintf` (`src/mini_printf.c:275-288`) : initialise `struct mini_buff` et délègue à `mini_vpprintf`.
  - `mini_vpprintf` (`src/mini_printf.c:290-417`) : parseur de format (`%d`, `%u`, `%x`, `%X`, `%b`, `%c`, `%s`, `%S`, padding `0`/` `, largeur).
  - `mini_pchar_decode` (`src/mini_printf.c:50-92`) et `_putsEncoded` (`src/mini_printf.c:119-166`) : convertissent les caractères encodés GBA (`CHAR_*` de `constants/characters.h`) en ASCII lisible (`\n`, `\l`, `\p`, `...`, lettres, chiffres, ponctuation).
  - `mini_itoa` / `mini_itoa_bin` (`src/mini_printf.c:175-242`) : conversion entier vers chaîne (bases 10/16 et binaire).
- **Interactions avec le reste du dépôt :** Appelé par `src/libisagbprn.c` ; dépend de `include/constants/characters.h` et `StringLength` (`include/string_util.h`).

## 4. Défauts, bugs & risques techniques
- **Dépassement de tampon sur la pile avec `%b` (`src/mini_printf.c:293`, `371`) :** `bf2` est alloué à 24 octets (`char bf2[24];`), mais `mini_itoa_bin` formate un `u32` en binaire (jusqu'à 32 bits + `'\0'` = 33 octets). Tout entier `>= (1 << 23)` passé à `%b` provoque un **stack buffer overflow**.
- **Dépassement de tampon dans `_putsEncoded` (`src/mini_printf.c:134-162`) :** La garde `if (b->pbuffer == b->buffer + b->buffer_len - 1) break;` ne vérifie qu'un octet d'avance, alors que `CHAR_NEWLINE`, `CHAR_PROMPT_SCROLL`, `CHAR_PROMPT_CLEAR` écrivent 2 octets et `CHAR_ELLIPSIS` écrit 3 octets (`...`). En fin de buffer, cela écrit hors limites puis place le `'\0'` final hors du tampon.
- **Comportement indéfini (UB) sur `INT32_MIN` (`src/mini_printf.c:188`) :** `value = -value;` dans `mini_itoa` est un débordement d'entier signé si `value == -2147483648`.
- **Modificateur `l` incohérent sur 64 bits (`src/mini_printf.c:338-341`, `359-362`) :** `%ld`/`%lu`/`%lx` lisent `va_arg(va, u32)` au lieu d'un type 64 bits (`long`) sur le portage PC.
- **Déréférencement `NULL` non protégé (`src/mini_printf.c:382-383`, `395-396`) :** `%s` et `%S` appellent `mini_strlen(ptr)` / `StringLength((u8*)ptr)` sans vérifier `ptr == NULL`.
- **Padding cassé sur `%S` (`src/mini_printf.c:397-400`) :** `mini_pad` ajoute des `' '` ou `'0'` ASCII dans `bf`, qui sont ensuite passés à `_putsEncoded` -> `mini_pchar_decode`, les transformant en `'?'`.

## 5. Oublis & parties incomplètes
- **Macros `NDEBUG` sans valeur de retour (`include/mini_printf.h:43-44`) :** `#define mini_vsnprintf(...)` est vide au lieu de `(0)`, ce qui casserait tout appelant utilisant la valeur de retour `s32` en build release.
- **Spécificateurs non gérés (`src/mini_printf.c:407-410`) :** `%p`, `%f`, etc. tombent dans `default:` et affichent littéralement la lettre du spécificateur.

## 6. Code bizarre / à revoir
- **Valeur de retour erronée de `mini_vpprintf` (`src/mini_printf.c:116`, `165`, `413`) :** `_putsAscii` et `_putsEncoded` retournent `b->pbuffer - p0` (longueur totale cumulée du buffer) au lieu du nombre d'octets ajoutés lors de l'appel. `mini_vpprintf` additionne ces longueurs cumulées dans `n = n + len;`, produisant une somme quadratique fausse (masquée dans `mini_vsnprintf` qui retourne `b.pbuffer - b.buffer`).
