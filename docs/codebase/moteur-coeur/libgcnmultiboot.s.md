# `libgcnmultiboot.s`

## 1. Carte d'identité
- **Fichiers :** `src/libgcnmultiboot.s`, `include/libgcnmultiboot.h`
- **Module :** `moteur-coeur`
- **Modifié dans le fork :** Oui (commit `dc44548e4` synchronise l'assembleur : ajoute des équates pour les offsets/états/clés, des noms de labels et des commentaires. Le fichier actuel est identique à `origin/main`.)
- **Statut :** `Incomplet`

## 2. Rôle exact dans le jeu
Implémente le protocole GameCube MultiBoot par JOY Bus : négociation de connexion avec une GameCube, réception d'une image en EWRAM, déchiffrement/validation puis transfert de contrôle à l'image. Il s'agit du protocole GameCube de l'écran de copyright, distinct du transfert GBA MultiBoot.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** `src/intro.c:1249-1258` initialise le protocole et appelle `GameCubeMultiBoot_Main()` pendant l'écran copyright. `SerialCB_CopyrightScreen()` délègue au handler série (`src/intro.c:1212-1214`). Une fois l'intro prête, l'état `gcmb_field_2` décide si l'image transférée est exécutée ou si le protocole est quitté (`src/intro.c:1267-1279`).
- **Structures & état global :** Les équates `GCMB_STRUCT_*` fixent les offsets du `struct GcmbStruct` défini dans `include/libgcnmultiboot.h`. Les deux compteurs, la progression, les clés, la taille et les pointeurs d'image occupent les offsets `0x00` à `0x27`; le pointeur du handler série est à `0x28`. Le buffer d'image est situé à `EWRAM_START` (`0x02000000`, `constants/gba_constants.inc:16`).
- **Fonctions clés :** `GameCubeMultiBoot_Hash` met à jour checksum/hash; `GameCubeMultiBoot_Main` vérifie le logo Nintendo, déchiffre les mots reçus et finalise les clés; `GameCubeMultiBoot_Init` réinitialise l'état et configure JOY Bus/interruptions; `GameCubeMultiBoot_HandleSerialInterrupt` pilote la machine à états de la négociation et de la réception; `GameCubeMultiBoot_ExecuteProgram` désactive les interruptions et saute à `EWRAM_START + 0xC0` si l'état est prêt; `GameCubeMultiBoot_Quit` acquitte/désactive l'interruption série et quitte JOY Bus.
- **Interactions avec le reste du dépôt :** `src/intro.c` et `include/libgcnmultiboot.h` sont les seuls appelants/déclarations C. Les offsets matériels utilisés sont définis dans `constants/gba_constants.inc` (JOY Bus `0x134`, `0x140`, `0x150`, `0x154`, `0x158`; IME/IE/IF via `OFFSET_REG_*`). En mode portable, `Makefile:380-389` exclut `C_ASM_OBJS`; `src/stub.c:16-21` fournit alors les symboles vides. Voir aussi la fiche [libgcnmultiboot.h](libgcnmultiboot.h.md) et [main.c](main.c.md) pour le callback série et la boucle SDL2.
- **Flux de la machine d'état :**

```mermaid
flowchart TD
    A[Initialisation JOY Bus] --> B[Handshake : code jeu et clés]
    B --> C[Réception de l'image en EWRAM]
    C --> D[Vérification du logo Nintendo]
    D -->|valide| E[Déchiffrement et validation de la clé de démarrage]
    D -->|invalide| A
    E -->|valide| F[État prêt]
    E -->|invalide| A
    F --> G[Saut à EWRAM + 0xC0]
```

## 4. Défauts, bugs & risques techniques
Aucun défaut critique identifié après lecture et vérification des offsets et registres utilisés.

## 5. Oublis & parties incomplètes
- **Faible — Pas d'implémentation portable :** `Makefile:380-389` exclut cette unité assembleur pour `PORTABLE=1`, et `src/stub.c:16-21` remplace ses entrées publiques par des fonctions vides. De plus, la boucle SDL2 ne déclenche pas les callbacks série (`src/main.c:348-351, 411-418`). Le protocole est donc inopérant sur PC/SDL2; ce n'est pas un défaut de l'implémentation GBA elle-même.

## 6. Code bizarre / à revoir
- **Faible — Drapeau Carry implicite (`GameCubeMultiBoot_Main`, ligne 94) :** `bcs GameCubeMultiBoot_Init` dépend du Carry produit par des `cmp` en amont (notamment lignes 67 et 75), sans test explicite à cet endroit. Les instructions intermédiaires préservent les drapeaux et ce flux est volontaire, mais cette dépendance rend les chemins d'initialisation/reset délicats à modifier.