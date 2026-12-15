# `make_tools.mk`

## 1. Carte d'identité
- **Fichiers :** `make_tools.mk`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Oui (nettoyage des restes du build GBA, notamment `aif2pcm` / `ramscrgen`)
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Orchestre la compilation et le nettoyage des outils natifs situés dans `tools/` (`bin2c`, `gbagfx`, `jsonproc`, `mapjson`, `mid2agb`, `preproc`, `rsfont`, `scaninc`, `wav2agb`) nécessaires à la génération des assets et au prétraitement des sources.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :**
  - Inclus par [`Makefile`](Makefile.md) (`Makefile:316`) pour exposer `TOOLS_DIR` et les cibles `tools` / `clean-tools`.
  - Également invoqué en sous-make par [`Makefile`](Makefile.md) (`Makefile:358`) lors de la phase de parsing si `SETUP_PREREQS=1`.
- **Variables & cibles :**
  - `TOOL_NAMES` (`make_tools.mk:8`) : liste les 9 sous-dossiers d'outils.
  - `tools: $(BUILD_TOOLDIRS)` (`make_tools.mk:17-20`) : lance `$(MAKE) -C $@` pour chaque outil.
  - `clean-tools` (`make_tools.mk:22-23`) : exécute `$(MAKE) clean -C $(tooldir)` sur chaque dossier.

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- **Cible fantôme `check-tools` (`make_tools.mk:14`) :** `check-tools` est ajouté à `RULES_NO_SCAN` et `.PHONY`, mais aucune règle `check-tools:` n'est définie.

## 6. Code bizarre / à revoir
- **`clean-tools` ignore les erreurs (`make_tools.mk:23`) :** La boucle `$(foreach ...;$(MAKE) clean -C $(tooldir);)` utilise `;`, ce qui masque un éventuel échec de nettoyage d'un outil.
