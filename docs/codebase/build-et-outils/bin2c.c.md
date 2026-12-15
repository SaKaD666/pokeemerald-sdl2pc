# `bin2c.c`

## 1. Carte d'identité
- **Fichiers :** `tools/bin2c/bin2c.c`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (importé depuis `pokeruby` dans le commit `e649e3d24`, jamais modifié depuis)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Utilitaire CLI de build convertissant un fichier binaire brut en un tableau C (`const u8/u16/u32/s8/s16/s32 <VAR_NAME>[] = { ... };`) écrit sur `stdout`. Il est compilé par [`make_tools.mk`](make_tools.mk.md) (`TOOL_NAMES`), mais n'est actuellement invoqué par aucune règle active des Makefiles du dépôt (seul un commentaire dans `src/party_menu.c:204` le mentionne).

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Exécutable autonome compilé via `tools/bin2c/Makefile` (appelé depuis `make_tools.mk`). Prend `INPUT_FILE` et `VAR_NAME` en arguments obligatoires, suivis d'options (`-col`, `-pad`, `-size`, `-signed`, `-static`, `-decimal`).
- **Structures & état global :** Aucune structure ni variable globale. Allocation dynamique unique du buffer d'entrée via `malloc`.
- **Fonctions clés :**
  - `ReadWholeFile(char *path, int *size)` (`tools/bin2c/bin2c.c:46-70`) : ouvre le fichier en binaire (`rb`), détermine sa taille via `fseek`/`ftell`, alloue un buffer et lit tout le contenu.
  - `ExtractData(unsigned char *buffer, int offset, int size)` (`tools/bin2c/bin2c.c:72-89`) : lit un entier little-endian de 1, 2 ou 4 octets à `offset`.
  - `main(int argc, char **argv)` (`tools/bin2c/bin2c.c:91-201`) : parse les arguments, vérifie que `fileSize` est divisible par `size`, puis émet l'en-tête C et les éléments formatés sur `stdout`.
- **Interactions avec le reste du dépôt :** Compilé par [`make_tools.mk`](make_tools.mk.md). Aucune dépendance vers le moteur du jeu.

## 4. Défauts, bugs & risques techniques
- **Division par zéro sur `-col 0` :** `col = atoi(argv[i])` (`tools/bin2c/bin2c.c:115`) n'est pas validé (`col <= 0`). Si `-col 0` ou une chaîne non numérique est passé, `i % col` (`tools/bin2c/bin2c.c:179`) provoque une division par zéro (`SIGFPE`).
- **Comportement indéfini (shift sur `int` signé) :** dans `ExtractData` (`tools/bin2c/bin2c.c:82`), `(buffer[offset + 3] << 24)` décale un `unsigned char` promu en `int` signé 32 bits. Si l'octet de poids fort a le bit 7 à 1 (`>= 0x80`), le décalage dans le bit de signe est un comportement indéfini en C.
- **Option `-signed` cassée pour `-size 1` et `-size 2` :** `ExtractData` retourne un `int` sans extension de signe pour `size == 1` et `size == 2` (`tools/bin2c/bin2c.c:76-80`). Avec `-signed`, les valeurs négatives (ex. `0xFF`) sont affichées en positif (`255` au lieu de `-1`).
- **Gestion d'erreur `ftell` et fichiers vides :** `ReadWholeFile` (`tools/bin2c/bin2c.c:55-65`) ne vérifie pas si `ftell(fp) < 0` ni ne gère `*size == 0` (où `fread(buffer, 0, 1, fp)` retourne `0 != 1` et déclenche `FATAL_ERROR`).

## 5. Oublis & parties incomplètes
- Absence de `free(buffer)` avant la fin de `main` (mineur, le processus se termine immédiatement).
- Aucune validation que `VAR_NAME` (`tools/bin2c/bin2c.c:98`) est un identifiant C valide.

## 6. Code bizarre / à revoir
- `printf("%*uu, ", ...)` et `printf("%#*xu, ", ...)` (`tools/bin2c/bin2c.c:190, 194`) passent un `int` signé (`data`) à des spécificateurs `unsigned int` (`%u`, `%x`).
