---
layout: default
nav_order: 7
title: Tests et résultats
---

# Tests et résultats

Cette page reprend les critères de la page [Objectifs du projet](objectifs.md) et montre
comment chacun est vérifié. Les tests sont faits dans l'ordre où la console se
construit : les modules seuls, puis la carte, puis le Pong, puis le Snake.

## Synthèse

| Partie | Ce qui est vérifié | État |
|---|---|---|
| Modules sur breadboard (TD2) | Bouton, joystick, buzzer, écran, puis les quatre ensemble | ✅ 8 tests sur 8 |
| Capteurs en plus | DHT11, capteur de son KY-037, laser KY-008 | ✅ 4 tests sur 4 |
| Conception de la carte (TD3) | ERC du schéma (validation 1), DRC du routage (validation 2) | ✅ Validé par l'encadrant |
| Carte soudée (TD4) | Alimentation, LED, boutons, joystick, écran | ✅ Toutes les étapes |
| Pong (TD5) | Cycle complet, collisions, score, vies, affichage | ✅ 7 critères sur 7 |
| Boîtier | Console montée et fonctionnelle boîtier fermé | ✅ |
| Snake solo (jalon 1) | Exigences C1 à C8 | ✅ 8 sur 8 |
| Joueur du navigateur | Exigences N1 à N7 | ⏳ Jalons 2 à 4 |

## Modules sur breadboard (TD2)

Chaque module est testé seul, avec son propre programme. Le détail (câblage, code,
vidéos) est dans le [journal de bord](journal/etudiant-1/2026-11-13.md).

| Test | Attendu | Mesuré | Validé |
|---|---|---|---|
| Port série / TelePlot | Courbes sin et cos affichées | ~200 valeurs/s sur COM3 à 115200 bauds | ✅ |
| Bouton : niveau à l'appui | LOW ou HIGH | LOW à l'appui, HIGH relâché | ✅ |
| Bouton : anti-rebond | 1 seul événement par appui | 1 ligne « Appui n°… » par appui | ✅ |
| Joystick : centre au repos | Proche de 2048 | x ≈ 1930, y ≈ 1950 | ✅ |
| Joystick : normalisation | 0 au repos, -1 et +1 aux butées | 0.00 / -1.00 / +1.00 | ✅ |
| Buzzer | Actif ou passif | Passif : il joue la gamme avec `tone()` | ✅ |
| Écran : affichage | « PONG », rectangle et disque | OK après `invertDisplay(false)` | ✅ |
| Test des 4 modules | Point qui suit le joystick, bip à l'appui | Pas de traînée, bip sans ralentissement | ✅ |
| DHT11 | Température et humidité cohérentes | 23,2 à 23,7 °C / 63 à 65 % | ✅ |
| KY-037 : volume | Pic quand il y a du bruit | ~150 en silence, jusqu'à ~960 | ✅ |
| KY-037 : sortie DO | Change d'état au-dessus du seuil | HIGH en silence, LOW sur un bruit | ✅ |
| KY-008 + bouton | Laser allumé tant que le bouton est appuyé | OK | ✅ |

## Conception de la carte (TD3)

| Vérification | Critère | Résultat |
|---|---|---|
| ERC du schéma | Aucune erreur, avertissements compris | ✅ Validation 1 obtenue |
| Brochage | Identique au TD2 | ✅ Aucune broche changée |
| DRC du routage | Aucune erreur, aucune connexion en attente | ✅ Validation 2 obtenue |
| Contraintes de fabrication | 90 × 50 mm, 4 trous M3, pistes et isolement ≥ 0,2 mm | ✅ Rev A et rev B |

Le détail des deux révisions est sur la page
[Carte principale](conception/electronique/carte-principale.md).

## Carte soudée (TD4)

**Méthode :** les tests de la page [Étape 2 : tester la carte](fabrication/etape-2.md),
dans l'ordre : hors tension au multimètre, mise sous tension, puis nos programmes du TD2
sur la carte (`blink`, puis `test_carte`). L'écran et le test global ont été validés
directement avec le Pong, qui utilise l'écran, le joystick et le bouton du stick
ensemble.

| Test | Attendu | Validé |
|---|---|---|
| Continuité 3V3 / GND | Pas de court-circuit | ✅ |
| LED témoin | Allumée dès l'USB branché | ✅ |
| Tension 3V3 | 3,3 V ± 0,1 V | ✅ |
| SDA et SCL au repos | 3,3 V | ✅ |
| 8.1 Téléversement | LED orange qui clignote | ✅ |
| 8.2 SW1 (D5) et SW2 (D6) | HIGH au repos, LOW appuyé, 1 appui = 1 message | ✅ |
| 8.3 Joystick | Au repos X ≈ 1880 à 1900, Y ≈ 1870 à 1913 ; 0 / 4095 aux butées ; 0 / -1 / +1 une fois normalisé | ✅ |
| 8.4 Écran | Texte et formes affichés, bonnes couleurs | ✅ Validé avec le Pong |
| 8.5 Test global | Un objet suit le joystick, réaction au bouton | ✅ Validé avec le Pong |

## Pong (TD5)

**Méthode :** les critères de validation du tuto
[Le Pong sur la console](https://doc.makerspace-amiens.fr/workshops/microcontroleur/tutorials/collisions-fsm-pong/),
vérifiés en jouant plusieurs parties sur la carte soudée, puis boîtier fermé. Le code
est décrit sur la page [Firmware](conception/firmware.md).

| Critère | Attendu | Résultat | Validé |
|---|---|---|---|
| Cycle complet | Titre → partie → Game Over → titre, sans reflasher | OK, plusieurs parties d'affilée | ✅ |
| Raquette | Suit le joystick, sans sortir de l'écran | OK après `JOYSTICK_X_DIRECTION = -1` (sens inversé au départ) | ✅ |
| Rebonds | La balle ne reste jamais collée à un mur ou à la raquette | OK | ✅ |
| Score | +1 à chaque renvoi | Jusqu'à 29 points en une partie | ✅ |
| Vies | 3 au départ, -1 par balle ratée, Game Over à 0 | OK, score final affiché | ✅ |
| Affichage | Pas de scintillement | OK | ✅ |
| Boucle de jeu | Aucun `delay()` dans `loop()` | Service attendu avec `millis()` | ✅ |

## Jeu et joueur du navigateur (projet Snake)

Ces exigences seront vérifiées une par une, jalon par jalon : C1 à C8 au jalon 1, N1,
N2 et N7 au jalon 2, N3 à N5 au jalon 3, N6 au jalon 4, puis toutes ensemble lors de la
démonstration finale.

### Le jeu sur la console (jalon 1)

**Méthode :** des parties jouées sur la carte soudée, en suivant le moniteur série
(changements de phase, virages, pommes, cause de la fin). Avant de téléverser, le code
a aussi été testé en simulation sur PC : un joueur automatique a enchaîné plusieurs
parties (jusqu'à 104 pommes), en vérifiant à chaque image que l'écran correspondait à la
grille.

| Exigence | Critère | Résultat | État |
|---|---|---|---|
| C1 | Serpent sur une grille, cadence régulière, 4 directions au joystick | Grille 20 × 24, une case toutes les 150 ms ; OK après l'inversion de l'axe Y | ✅ |
| C2 | Pas de demi-tour | Pousser à l'opposé ne fait rien, même avec deux virages rapides entre deux pas | ✅ |
| C3 | Nourriture sur une case libre, le serpent grandit, le score augmente | +1 point et +1 case par pomme, jamais de pomme sur le serpent | ✅ |
| C4 | Fin de partie sur un mur ou sur le corps | « Dans le mur » ou « Tu t'es mordu » | ✅ |
| C5 | Écran d'attente, partie, écran de fin (machine à états) | Menu → Partie → Fin → Menu, sans redémarrer | ✅ |
| C6 | Pas de scintillement | 2 ou 3 cases redessinées par pas, écran complet seulement aux changements de phase | ✅ |
| C7 | Aucun `delay()` dans la boucle principale | Boucle à 16 ms, serpent cadencé avec `millis()` | ✅ |
| C8 | Démonstration sur la carte soudée | Sur la console montée dans son boîtier | ✅ |
| Fluidité | Pas de lag, quelle que soit l'alimentation | D'abord du lag sur l'USB d'un PC (port série bloquant) ; fluide sur PC et sur secteur après correction | ✅ |

Le détail du problème de lag et de sa résolution est sur la page
[Firmware](conception/firmware.md#probleme-lag).

### Le joueur du navigateur (jalons 2 à 4)

| Exigence | Critère | État |
|---|---|---|
| N1 | Point d'accès Wi-Fi et page servis par la console | ⏳ |
| N2 | WebSocket dans les deux sens | ⏳ |
| N3 | Rôle différent du joueur 1, qui change la partie | ⏳ |
| N4 | Phase de jeu et score affichés sur la page | ⏳ |
| N5 | La console valide chaque demande, ignore les messages invalides | ⏳ |
| N6 | Déconnexion prévue, reconnexion automatique | ⏳ |
| N7 | Protocole documenté avant d'être codé | ⏳ |
