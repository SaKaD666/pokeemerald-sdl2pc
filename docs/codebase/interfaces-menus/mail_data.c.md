# `mail_data.c`

## 1. Carte d'identité
- **Fichiers :** `src/mail_data.c`
- **Module :** `interfaces-menus`
- **Modifié dans le fork :** Inconnu / surtout origine pret — aucun changement SDL2 propre identifié dans les commits récents; les modifications visibles sont des corrections modernes/renommages historiques.
- **Statut :** `À revoir`

## 2. Rôle exact dans le jeu
Ce fichier implémente les opérations de données sur les lettres: effacement global, validation des objets mail, attribution d’une lettre à un Pokémon, copie d’un message externe, retrait de lettre, encodage/décodage des espèces (incluant Unown) et déplacement d’une lettre vers les slots de sauvegarde hors équipe.

## 3. Fonctionnement interne & contexte
- **Cycle de vie / déclenchement :** appelé depuis les menus sac/party, trade, daycare, events, Pokemon icon et [mail.c](./mail.c.md). `new_game.c` efface les mails au démarrage d’une partie. Les opérations sont synchrones et manipulent directement la save.
- **Structures & état global :** chaque `struct Mail` contient Easy Chat words, nom joueur, ID entraîneur, espèce encodée et objet. La sauvegarde possède `MAIL_COUNT = 16` mails répartis conceptuellement en 6 slots reliés à l’équipe + 10 slots libres; `MAIL_NONE = 0xFF` désigne l’absence.
- **Fonctions clés :** `ClearAllMail()`/`ClearMail()` réinitialisent les données; `GiveMailToMonByItemId()` cherche un slot libre, remplit nom/ID/espèce/objet et lie le Pokémon; `GiveMailToMon()` copie un `struct Mail` externe; `TakeMailFromMon()` retire la lettre; `TakeMailFromMonAndSave()` déplace une lettre équipe vers un slot persistant 6–15; `SpeciesToMailSpecies()`/`MailSpeciesToSpecies()` encodent les formes Unown.
- **Interactions avec le reste du dépôt :** consommation par [party_menu.c](./party_menu.c.md), [trade.c](./trade.c.md), [mail.c](./mail.c.md), daycare, mystery event, item menu/record mixing et icon Pokémon; dépend de la table Easy Chat, des espèces, des items mail et de `gSaveBlock1Ptr`.

```mermaid
flowchart LR
  A[Party/Trade/Daycare] --> B[GiveMailToMon]
  B --> C[Find slot ITEM_NONE]
  C --> D[Fill Mail + link to Pokemon]
  E[Remove/Save mail] --> F[TakeMailFromMon]
  E --> G[TakeMailFromMonAndSave]
  G --> H[Move to slot >= PARTY_SIZE]
```

## 4. Défauts, bugs & risques techniques
- **Moyenne — `src/mail_data.c:40-42,159-176` — `MonHasMail` / retrait sauvegardé :** `MonHasMail()` ne vérifie pas que l’ID mail lu est `< MAIL_COUNT`; `TakeMailFromMonAndSave()` utilise directement `GetMonData(mon, MON_DATA_MAIL)` comme index de `gSaveBlock1Ptr->mail` après cette validation seulement `!= MAIL_NONE`. Une donnée corrompue peut produire un accès hors de 16 mails.
- **Faible — `src/mail_data.c:45-80` — `GiveMailToMonByItemId` :** boucles sur `id < PARTY_SIZE` pour 6 slots actifs, sans utiliser `MAIL_COUNT`; le premier slot libre est donc seulement recherché dans les slots 0–5. Cette séparation semble intentionnelle mais aucun commentaire ne justifie pourquoi les slots 6–15 ne sont pas candidats lors d’une nouvelle lettre.
- **Faible — `src/mail_data.c:83-107` — Unown :** `SpeciesToMailSpecies()` encode toute forme via `GetUnownLetterByPersonality()` mais ne vérifie pas la plage de la forme avant `+ UNOWN_OFFSET`; `MailSpeciesToSpecies()` borne uniquement à `UNOWN_OFFSET + NUM_UNOWN_FORMS`, sans valider davantage les valeurs des buffers appelants.

## 5. Oublis & parties incomplètes
- `src/mail_data.c:129-132` contient `DummyMailFunc()` marquée `UNUSED` et aucun appel actif.
- Les commentaires historiques sont présents autour du cas sans espace, mais aucun résultat ou diagnostic distinct n’est exposé pour la distinction « mon sans mail »/« stockage plein ».

## 6. Code bizarre / à revoir
- **Faible — `src/mail_data.c:159-176` — copie de sauvegarde :** `memcpy()` copie un `struct Mail` entier en réécrivant ensuite seulement `itemId` puis met à jour les champs HeldItem/Mail du Pokémon; aucun nettoyage du contenu source au-delà de l’item n’est effectué.
- **Faible — `src/mail_data.c:6-7` — convention `UNOWN_OFFSET` :** `30000` est une constante magique nommée localement, mais aucun commentaire explique la plage réservée entre espèces normales et indices Unown lors du stockage.
- **Faible — `src/mail_data.c:8-205` — API dupliquée :** `GiveMailToMonByItemId()` crée puis `GiveMailToMon()` copie par-dessus, donnant deux chemins d’initialisation avec potentiellement des séquences différentes de données mail.
