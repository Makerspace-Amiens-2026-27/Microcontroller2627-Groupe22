---
layout: default
title: Software
parent: Conception
nav_order: 4
---

# Software

{: .note }
> Cette partie sera développée pendant le **projet Snake multijoueur**. Pour l'instant,
> elle présente ce qui est prévu.

## Rôle de l'application

Le software, c'est la **page web du joueur 2**. Il n'a pas de manette : il rejoint la
partie depuis son téléphone ou son ordinateur, dans un simple navigateur. Il ne joue pas
au même jeu que le joueur 1 (multijoueur asymétrique) : son rôle reste à définir, mais il
doit changer réellement la partie.

La page affichera au minimum la phase de jeu (attente, partie, fin) et le score.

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

Le format des messages (le protocole) sera écrit ici **avant** d'être codé, comme le
demande le cahier des charges (exigence N7).

## Environnement

| | |
|---|---|
| **Langages** | HTML, CSS et JavaScript, sans framework |
| **Hébergement** | Directement dans la mémoire de la console, qui sert la page elle-même |
| **Côté console** | Point d'accès Wi-Fi, serveur web et WebSocket sur l'ESP32-S3 |
| **Pour lancer** | Se connecter au Wi-Fi de la console, puis ouvrir son adresse dans le navigateur |

[📁 Code du firmware]({{ site.gh_edit_repository }}/tree/main/project/firmware){: .btn }
