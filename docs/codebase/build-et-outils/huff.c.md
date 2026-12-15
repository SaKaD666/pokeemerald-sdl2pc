# `tools/gbagfx/huff.c`

## 1. Carte d'identité
- **Fichiers :** `tools/gbagfx/huff.c`, `tools/gbagfx/huff.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non (historique `pret/pokeemerald` d'origine)
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Implémente la compression et la décompression Huffman 4 bits et 8 bits (en-tête BIOS GBA `0x24` / `0x28`) pour l'outil CLI `gbagfx`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé par `tools/gbagfx/main.c` via `HandleHuffCompressCommand` et `HandleHuffDecompressCommand`.
- **Structures & état global :** Aucun état global. Manipule `HuffNode_t` et `struct BitEncoding` (`tools/gbagfx/huff.h`).
- **Fonctions clés :**
  - `HuffCompress` (`huff.c:221`) : compte les fréquences (4 ou 8 bits), trie avec `msort`, construit l'arbre binaire, l'encode en largeur via `write_tree`, puis encode le flux de bits en mots 32 bits little-endian.
  - `HuffDecompress` (`huff.c:345`) : lit l'en-tête, parcourt l'arbre encodé bit par bit dans des fenêtres 32 bits, et écrit les mots décompressés dans `dest`.
  - `msort` / `msort_r` (`huff.c:15`, `88`) : tri fusion stable utilisé pour trier la table de fréquences.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`gbagfx_main.c`](gbagfx_main.c.md).
  - Utilise `FATAL_ERROR` (`tools/gbagfx/global.h`).

## 4. Défauts, bugs & risques techniques
- **Lecture hors bornes (`tools/gbagfx/huff.c:320`, `HuffCompress`) :** `read_32_le` lit toujours 4 octets ; si `srcSize` n'est pas un multiple de 4, les derniers octets lus dépassent `src`.
- **Dépassement de tampon si `destSize % 4 != 0` (`tools/gbagfx/huff.c:384`, `HuffDecompress`) :** `write_32_le` écrit toujours 4 octets dans `dest` (alloué à `destSize`).
- **Bornes d'entrée insuffisantes (`tools/gbagfx/huff.c:370-378`, `HuffDecompress`) :** `srcPos + 4 <= srcSize` et les bornes de `treePos` dans l'arbre ne sont pas vérifiées.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
- **Tri fusion maison (`tools/gbagfx/huff.c:15, 88`, `msort_r` / `msort`) :** Fonctions non `static` exposées sans être dans `huff.h`.
