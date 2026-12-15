---
layout: default
title: Software
parent: Conception
nav_order: 4
---

# Software

{: .note }
> Le rôle du joueur 2 et un premier jet du protocole sont fixés (séance P1). La page
> web et le réseau seront codés aux jalons 2 et 3 du projet Snake.

## Rôle de l'application

Le software, c'est la **page web du joueur 2**. Il n'a pas de manette : il rejoint la
partie depuis son téléphone ou son ordinateur, dans un simple navigateur. Il ne joue pas
au même jeu que le joueur 1 : c'est **le Bluffeur** (règles complètes sur la page
[Objectifs du projet](../objectifs.md)).

Sur la page, il verra :

- la grille avec le serpent et les pommes, **et le type de chaque pomme** (lui seul le
  connaît) ;
- deux boutons pour choisir le type de la prochaine pomme : **bonne** ou
  **empoisonnée** ;
- son stock de poisons, le score du joueur 1 et la phase de jeu.

Pour poser une pomme, il choisit le type puis touche une case de la grille.

## Communication avec la console

```mermaid
flowchart LR
  T["Téléphone du joueur 2<br/>(navigateur)"] <-->|"Wi-Fi : point d'accès<br/>créé par la console"| X["Console<br/>XIAO ESP32S3"]
  X -->|"HTTP : envoie la page"| T
  T <-->|"WebSocket : messages<br/>dans les deux sens"| X
```

| Étape | Ce qui se passe |
|---|---|
| Connexion | La console crée son propre réseau Wi-Fi, sans Internet. Le joueur 2 s'y connecte avec son téléphone |
| Chargement | Il ouvre l'adresse de la console : elle lui envoie la page web (HTML, CSS, JavaScript) |
| Pendant la partie | Une connexion WebSocket reste ouverte : la page envoie les actions du joueur 2, la console renvoie l'état du jeu |
| Arbitrage | La console reste le seul arbitre : elle vérifie chaque demande et ignore les messages invalides |
| Déconnexion | Prévue dans la machine à états de la console ; la page se reconnecte toute seule |

## Le protocole (premier jet)

Écrit **avant** d'être codé, comme le demande l'exigence N7. Il sera finalisé au
jalon 2.

- **Adresses :** la console crée le Wi-Fi `Snake-G22` et prend l'adresse
  `192.168.4.1`. La page est servie en HTTP sur le port 80, les messages passent par un
  WebSocket sur le port 81.
- **Format :** des messages texte courts, `TYPE:valeurs`. Les coordonnées sont en
  cases : colonne de 0 à 19, ligne de 0 à 23.

| Message | Sens | Quand | Exemple |
|---|---|---|---|
| `STATE:<phase>` | Console → page | À chaque changement de phase (`MENU`, `WAIT`, `PLAYING`, `PAUSE`, `OVER`) | `STATE:PLAYING` |
| `SCORE:<n>` | Console → page | Quand le score change | `SCORE:7` |
| `STOCK:<n>` | Console → page | Quand le stock de poisons change | `STOCK:2` |
| `SNAKE:<c>,<l>;…` | Console → page | À chaque pas du serpent, tête en premier | `SNAKE:10,12;9,12;8,12` |
| `APPLES:<c>,<l>,<B/P>;…` | Console → page | Quand une pomme apparaît ou est mangée | `APPLES:3,5,B;14,2,P` |
| `RESULT:<J1/J2>` | Console → page | En fin de partie, en duo | `RESULT:J2` |
| `NOK:<raison>` | Console → page | Quand une pose est refusée | `NOK:TROP_PRES` |
| `POSE:<c>,<l>,<B/P>` | Page → console | Le joueur 2 pose une pomme bonne (B) ou empoisonnée (P) | `POSE:3,5,P` |

**La console est l'arbitre** (exigence N5). Avant d'appliquer un `POSE`, elle vérifie :

| Vérification | Si c'est faux |
|---|---|
| La partie est en cours | Ignoré |
| Colonne et ligne dans la grille | `NOK:HORS_GRILLE` |
| Case libre (ni serpent, ni pomme) | `NOK:OCCUPEE` |
| Au moins 3 cases entre la pomme et la tête | `NOK:TROP_PRES` |
| Moins de 3 pommes en jeu | `NOK:MAX` |
| Stock disponible, pour un poison | `NOK:STOCK` |

Un message mal formé ou inconnu est simplement ignoré, sans jamais planter la console.
À la connexion de la page, la console renvoie tout l'état (`STATE`, `SCORE`, `STOCK`,
`SNAKE`, `APPLES`) : la page se remet à jour toute seule après une reconnexion.

## Environnement

| | |
|---|---|
| **Langages** | HTML, CSS et JavaScript, sans framework |
| **Hébergement** | Directement dans la mémoire de la console, qui sert la page elle-même |
| **Côté console** | Point d'accès Wi-Fi, serveur web et WebSocket sur l'ESP32-S3 |
| **Pour lancer** | Se connecter au Wi-Fi de la console, puis ouvrir son adresse dans le navigateur |

[📁 Code du firmware]({{ site.gh_edit_repository }}/tree/main/project/firmware){: .btn }
