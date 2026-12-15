# `charmap.txt`

## 1. Carte d'identité
- **Fichiers :** `charmap.txt`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (hérite des mises à jour `pret` : codes de contrôle texte, apostrophe typographique `’`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Table de correspondance utilisée par `preproc` lors de la compilation pour convertir les chaînes littérales UTF-8 (`_("...")`), les symboles (`PKMN`, `LV`, flèches, emojis) et les codes de contrôle texte (`\n`, `\l`, `\p`, `{COLOR}`, `{PAUSE}`, etc.) en séquences d'octets du format texte GBA.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Passé en argument à `$(PREPROC)` dans [`Makefile`](Makefile.md) (`Makefile:477, 480, 504, 514`) et [`map_data_rules.mk`](map_data_rules.mk.md) (`map_data_rules.mk:23, 26`) pour chaque fichier `.c` et `.s`.
  - Pris en compte dans `cache_fingerprint` de [`build-linux.sh`](build-linux.sh.md), [`build-windows.sh`](build-windows.sh.md) et [`build-all.sh`](build-all.sh.md).

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
Rien à signaler.

## 6. Code bizarre / à revoir
Rien à signaler.
