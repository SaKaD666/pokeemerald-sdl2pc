# `tools/mid2agb/error.cpp`

## 1. Carte d'identité
- **Fichiers :** `tools/mid2agb/error.cpp`, `tools/mid2agb/error.h`
- **Module :** `build-et-outils`
- **Modifié dans le fork :** Non
- **Statut :** `Sain`

## 2. Rôle exact dans le jeu
Utilitaire de diagnostic d'erreur fatal pour l'outil `mid2agb`.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** Appelé à la demande lors d'une erreur d'ouverture de fichier, d'extension invalide ou de format MIDI corrompu.
- **Fonctions clés :**
  - `RaiseError(const char* format, ...)` (`[[noreturn]]`) : formate le message dans un tampon local de 1024 octets via `std::vsnprintf`, l'affiche sur `stderr` préfixé par `error: `, puis termine le processus avec `std::exit(1)`.
- **Interactions avec le reste du dépôt :**
  - Appelé par [`main.cpp`](mid2agb_main.cpp.md) et [`midi.cpp`](mid2agb_midi.cpp.md).

## 4. Défauts, bugs & risques techniques
- Aucun défaut critique identifié après lecture et vérification du contexte.

## 5. Oublis & parties incomplètes
- Rien à signaler.

## 6. Code bizarre / à revoir
- Rien à signaler.
