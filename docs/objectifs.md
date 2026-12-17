---
layout: default
nav_order: 2
title: Objectifs du projet
---

# Objectifs du projet

## Contexte

Le projet est le fil rouge de l'**atelier Microcontrôleurs** du MakerSpace d'Amiens
(UniLaSalle). Les TD construisent la console elle-même : chaque module est d'abord
testé sur breadboard, puis tous sont réunis sur une carte conçue sous KiCad et
soudée, sur laquelle tourne un premier Pong. Le projet en binôme ajoute ensuite un
**Snake multijoueur** sur cette console.

## Problème et public cible

Faire une console de poche qui se tient à deux mains, avec un jeu jouable à deux :

- le **joueur 1** joue au Snake sur la console, au joystick ;
- le **joueur 2** n'a pas de manette : il rejoint la partie depuis son téléphone,
  sur une page web servie par la console. Il ne joue pas au même jeu que le premier
  (multijoueur asymétrique) : c'est **le Bluffeur**.

## Le jeu : un Snake contre un Bluffeur

Au démarrage, un menu permet de choisir le mode au joystick : **solo** ou **duo**.

**En solo**, c'est un Snake classique : la console pose les pommes, le serpent grandit
à chaque pomme, et la partie s'arrête sur un mur ou sur son propre corps. Le meilleur
score est gardé tant que la console reste allumée.

**En duo**, le joueur 2 devient le Bluffeur. Sur son téléphone, il voit la grille et
pose lui-même les pommes, en choisissant pour chacune si elle est **bonne** ou
**empoisonnée**. Sur la console, toutes les pommes ont la même couleur : le joueur 1
doit deviner.

| Règle | Valeur |
|---|---|
| Bonne pomme | +1 point, le serpent grandit d'une case |
| Pomme empoisonnée | -2 points (jamais sous 0), le serpent perd 2 cases et accélère pendant 5 s |
| Stock de poisons | 3 au maximum, +1 toutes les 15 s |
| Pommes en jeu | 3 au maximum en même temps |
| Distance à la tête | Pas de pomme à moins de 3 cases de la tête (sinon impossible à éviter) |
| Pas de pomme pendant 5 s | La console en pose une bonne, pour que le jeu ne bloque jamais |
| Le joueur 1 gagne | À 15 points |
| Le joueur 2 gagne | Si le serpent meurt : mur, corps, ou taille 0 |
| Téléphone déconnecté | Le jeu se met en pause, puis reprend quand la page se reconnecte |

Avant de choisir, on a comparé huit rôles (maître du jeu, saboteur, allié, parieur,
chasseur, architecte, banquier, bluffeur) avec les deux questions du lancement de
projet : **chaque joueur peut-il gagner ?** et **chacun a-t-il toujours quelque chose
à faire ?** Le Bluffeur répond oui aux deux : le joueur 1 joue au Snake en devinant
quelles pommes sont piégées, et le joueur 2 doit sans arrêt choisir où poser et quand
bluffer, avec un stock de poisons limité. C'est aussi un vrai jeu différent pour le
joueur 2 : un jeu de bluff, pas un deuxième Snake.

## Cahier des charges

**FP** : fonction principale (ce que la console doit faire) ·
**FC** : fonction contrainte (ce à quoi elle doit s'adapter) ·
flexibilité de **F0** (impératif) à **F3** (négociable).

### La carte de la console

| Fonction | Critère | Niveau attendu | Flexibilité |
|---|---|---|---|
| FC1 : rester compatible avec le code du TD2 | Brochage | Celui des TD, sans aucun changement | F0 |
| FC2 : rentrer dans le boîtier | Dimensions | 90 × 50 mm, 4 trous M3 dans les coins | F0 |
| FC3 : être fabricable | Règles de fabrication | Pistes et isolement ≥ 0,2 mm, CMS en 1206 minimum | F0 |
| FC4 : être alimentée par l'USB | Tension distribuée | 3,3 V par la XIAO, aucun module en 5 V | F0 |
| FP1 : afficher le jeu | Écran | Module TFT SPI 14 broches sur connecteur 1 × 14 | F0 |
| FP2 : être pilotée par le joueur 1 | Commandes | Joystick analogique + 2 boutons sous les pouces | F0 |
| FP3 : montrer qu'elle est alimentée | LED témoin | Allumée dès que l'USB est branché | F1 |
| FP4 : accepter un module en plus | Extension | Connecteur I2C 4 broches (3V3, SDA, SCL, GND) | F1 |

### Le jeu sur la console

| Fonction | Critère | Niveau attendu | Flexibilité |
|---|---|---|---|
| FP5 : déplacer le serpent (C1) | Grille, cadence, commandes | Case par case, à cadence régulière, au joystick dans les 4 directions | F0 |
| FP6 : interdire le demi-tour (C2) | Demi-tour | Impossible | F0 |
| FP7 : faire grandir le serpent (C3) | Nourriture | Sur une case libre ; le serpent grandit et le score augmente | F0 |
| FP8 : arrêter la partie (C4) | Collisions | Fin de partie sur un mur ou sur son propre corps | F0 |
| FP9 : gérer les écrans (C5) | Machine à états | Au moins un écran d'attente, la partie et un écran de fin | F0 |
| FC5 : ne pas scintiller (C6) | Affichage | On ne redessine que ce qui change | F0 |
| FC6 : ne jamais bloquer (C7) | Boucle principale | Aucun `delay()` : jeu, écran et réseau avancent ensemble | F0 |
| FC7 : tourner sur la carte (C8) | Démonstration | Sur la carte soudée, pas sur breadboard | F0 |

### Le joueur du navigateur

| Fonction | Critère | Niveau attendu | Flexibilité |
|---|---|---|---|
| FC8 : être autonome (N1) | Réseau | La console crée son point d'accès Wi-Fi et sert la page, sans Internet | F0 |
| FP10 : échanger en temps réel (N2) | Communication | WebSocket dans les deux sens | F0 |
| FP11 : donner un vrai rôle au joueur 2 (N3) | Gameplay | Rôle différent du joueur 1, qui change réellement la partie | F0 |
| FP12 : informer le joueur 2 (N4) | Page web | Au minimum la phase de jeu et le score | F0 |
| FC9 : rester l'arbitre (N5) | Robustesse | La console valide chaque demande et ignore les messages invalides | F0 |
| FC10 : survivre à une déconnexion (N6) | Robustesse | Déconnexion prévue par la machine à états, reconnexion automatique | F0 |
| FC11 : documenter le protocole (N7) | Documentation | Liste des messages écrite avant d'être codée | F0 |

La vérification de chaque critère est sur la page [Tests et résultats](tests.md).

## Les jalons du projet

Le projet avance par jalons, en suivant le découpage du sujet. Chaque jalon donne un
jeu qui marche : on ne passe au suivant qu'avec une version testée sur la carte.

| Jalon | Résultat attendu | Exigences | État |
|---|---|---|---|
| 1. Snake en solo | Le Snake se joue entièrement sur la console, sans réseau ; le rôle du joueur 2 est conçu sur papier | C1 à C8 | ✅ Terminé |
| 2. Squelette réseau | Point d'accès, page servie, WebSocket dans les deux sens, protocole écrit | N1, N2, N7 | 🔄 Protocole en premier jet |
| 3. Le joueur 2 | Le Bluffeur jouable de bout en bout | N3, N4, N5 | ⏳ |
| 4. Robustesse | Déconnexions prévues, messages invalides ignorés, parties enchaînées sans redémarrer | N6 | ⏳ |
| 5. Documentation et démo | Repo complet, démonstration répétée | Toutes | ⏳ |
