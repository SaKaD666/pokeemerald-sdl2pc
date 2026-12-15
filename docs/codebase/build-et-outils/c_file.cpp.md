# `tools/preproc/c_file.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/preproc/c_file.cpp`, `tools/preproc/c_file.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui — ajout de `INCGFX_U8`/`U16`/`U32` (`TryConvertIncgfx`, `m_graphicsRoot`), parsing des linemarkers `cpp` (`LogicalLocation`), suppression des `INCBIN_S8`/`S16`/`S32`, utilisation de `ReadFileToBuffer` (`io.cpp`).
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Prétraite les fichiers source C (`.c` ou `.i` depuis `stdin`) avant leur passage au compilateur C :
- Convertit les macros de chaînes Pokémon `_("...")` et `__("...")` (sans terminateur `0xFF`) en tableaux d'octets encodés selon `charmap.txt`.
- Développe les directives `INCBIN_U8` / `INCBIN_U16` / `INCBIN_U32` et `INCGFX_U8` / `INCGFX_U16` / `INCGFX_U32` en listes d'initialisation C `{...}` à partir de fichiers binaires.
- Suit les linemarkers `# <ligne> "<fichier>"` émis par `cpp` pour rapporter des erreurs/avertissements avec le bon fichier et numéro de ligne.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Instancié et exécuté par `PreprocCFile()` dans [`tools/preproc/preproc.cpp`](preproc.cpp.md) (`tools/preproc/preproc.cpp:135-139`).
- **Structures & état global :**
  - `CFile::LogicalLocation` (`tools/preproc/c_file.h:43-47`) : stocke `filename`, `lineNum` et `acceptLineMarker`.
  - `m_buffer` / `m_size` / `m_pos` : tampon du fichier source chargé en mémoire via `ReadFileToBuffer()`.
  - `m_graphicsRoot` : répertoire racine pour la résolution des chemins `INCGFX_*`.
- **Fonctions clés :**
  - `CFile::Preproc()` (`tools/preproc/c_file.cpp:69-178`) : boucle principale qui gère les linemarkers, ignore le contenu des littéraux C (`"..."` et `'...'`), et tente tour à tour `TryConvertString()`, `TryConvertIncbin()` et `TryConvertIncgfx()`.
  - `CFile::TryConvertString()` (`tools/preproc/c_file.cpp:224-298`) : reconnaît `_("...")` et `__("...")`, délègue l'encodage à `StringParser::ParseString()`, et émet `{ 0x.., ..., 0xFF }` (ou sans `0xFF` pour `__`).
  - `CFile::TryConvertIncbin()` (`tools/preproc/c_file.cpp:384-456`) : lit un ou plusieurs fichiers binaires et émet `{val1u,val2u,...}` selon la taille (1, 2 ou 4 octets, little-endian).
  - `CFile::TryConvertIncgfx()` (`tools/preproc/c_file.cpp:458-558`) : construit le chemin `m_graphicsRoot + source + arguments_as_path + extensions` (synchronisé avec `scaninc`) et émet les données binaires.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`tools/preproc/preproc.cpp`](preproc.cpp.md).
  - Utilise `StringParser` (`string_parser.cpp`), `ReadFileToBuffer` (`io.cpp`), `char_util.h` et `utf8.h`.

## 4. Défauts, bugs & risques techniques
- **Faible — Décalage signé UB dans `ExtractData` :** `tools/preproc/c_file.cpp:374-378`. Pour `size == 4`, `buffer[offset + 3] << 24` décale un `unsigned char` promu en `int` (32 bits signé) dans le bit de signe si l'octet vaut `>= 0x80` (comportement indéfini avant C++20), et retourne un `int` potentiellement négatif passé à `std::printf("%uu,", data)`.
- **Faible — Absence de vérification de frontière d'identifiant pour `INCBIN_*` et `INCGFX_*` :** `tools/preproc/c_file.cpp:384-399, 458-476`. Contrairement à `TryConvertString()` (`tools/preproc/c_file.cpp:230`), `TryConvertIncbin()` et `TryConvertIncgfx()` ne vérifient pas que le caractère précédent n'est pas un caractère d'identifiant (`FOO_INCBIN_U8(...)` serait reconnu).
- **Faible — Fichier vide rejeté dans `ReadWholeFile` :** `tools/preproc/c_file.cpp:357-358`. Si `size == 0`, `std::fread(buffer.get(), 0, 1, fp)` retourne `0 != 1`, déclenchant `RaiseError("Failed to read ...")`. De plus, `std::ftell(fp)` n'est pas vérifié contre `-1L`.

## 5. Oublis & parties incomplètes
- `tools/preproc/c_file.cpp:54-62` (`CFile::CFile(CFile&& other)`) : le constructeur de déplacement oublie de copier/déplacer `m_graphicsRoot` (laissé vide dans l'objet cible).

## 6. Code bizarre / à revoir
- `tools/preproc/c_file.cpp:524` (`TryConvertIncgfx`) : faute de frappe dans le message d'erreur `"exected ')' or ','"` au lieu de `"expected ')' or ','"`.
