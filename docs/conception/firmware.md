---
layout: default
title: Firmware
parent: Conception
nav_order: 3
---

# Firmware

Le firmware est le code qui tourne sur la XIAO. Il se compose des **programmes de
test** des TD (un programme par module, puis un test de la carte soudée), du **Pong**,
le premier jeu complet sur la console, puis du **Snake**, le jeu du projet, qui reprend
la même base que le Pong mais découpée en modules.

## Environnement

| | |
|---|---|
| **Carte cible** | Seeed Studio XIAO ESP32S3 Plus (`board = seeed_xiao_esp32s3`) |
| **Framework** | Arduino (Arduino-ESP32) |
| **Outils** | VSCode + PlatformIO, extension TelePlot pour tracer des courbes |
| **Liaison série** | USB natif de l'ESP32-S3, 115200 bauds, aucun driver à installer |

| Bibliothèque | Rôle |
|---|---|
| `adafruit/Adafruit ST7735 and ST7789 Library` | Pilote de l'écran TFT ST7789 (avec Adafruit GFX pour le texte et les formes) |
| `adafruit/DHT sensor library` + `Adafruit Unified Sensor` | Capteur de température et d'humidité DHT11 (test de capteur en plus) |

## Organisation du code

Le firmware est rangé en **trois projets PlatformIO** dans `project/firmware/` :

```text
firmware/
├── tests-modules/        programmes de test des TD
│   ├── platformio.ini    un environnement par programme
│   ├── include/config.h  brochage de la console
│   └── src/              un fichier par programme
├── pong/                 le Pong sur la carte soudée
│   ├── platformio.ini
│   ├── include/config.h  brochage + réglages du jeu
│   └── src/main.cpp
└── snake/                le Snake du projet, en modules
    ├── platformio.ini
    ├── include/config.h  brochage, grille, vitesse, joystick
    └── src/              main, input, game, renderer (.h + .cpp)
```

Dans `tests-modules`, chaque environnement ne compile qu'un seul fichier de `src/`, ce
qui évite d'avoir plusieurs `setup()` et `loop()` en même temps. Dans les trois projets,
toutes les broches sont dans `include/config.h` : si le câblage change, on ne modifie
que ce fichier.

| Environnement | Ce qu'il teste |
|---|---|
| `blink` | La LED orange de la XIAO clignote : la carte se programme bien |
| `serie_teleplot` | Port série : un sinus et un cosinus tracés dans TelePlot |
| `bouton_niveau`, `bouton_antirebond` | Le bouton : niveau lu, puis un seul événement par appui |
| `joystick_brut`, `joystick_normalise` | Le joystick : valeurs 0 à 4095, puis -1 à +1 avec calibration et zone morte |
| `buzzer` | Le buzzer de la mallette (breadboard seulement) |
| `ecran` | L'écran : texte, rectangle et disque |
| `test_global` | Les quatre modules ensemble, avec la boucle de jeu |
| `dht11`, `son_ky037`, `laser_bouton` | Capteurs en plus : température, son, laser |
| `test_carte` | La carte soudée : LED, SW1, SW2 et joystick (étapes 8.1 à 8.3) |

Le Pong est dans son propre projet, `project/firmware/pong/` (environnement `pong`).

## Le Pong

Un Pong à un joueur, en suivant le tuto
[Le Pong sur la console](https://doc.makerspace-amiens.fr/workshops/microcontroleur/tutorials/collisions-fsm-pong/) :
la raquette en bas suit le joystick, la balle rebondit sur les murs et sur la raquette,
chaque renvoi rapporte un point, et chaque balle ratée coûte une vie sur trois.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 200px;max-width:300px;margin:0;"><img src="{{ '/assets/images/pong-en-jeu.jpg' | relative_url }}" alt="Une partie de Pong sur la console" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">En pleine partie : score 29, 2 vies</figcaption></figure>
<figure style="flex:1 1 200px;max-width:300px;margin:0;"><img src="{{ '/assets/images/pong-ecran-titre.jpg' | relative_url }}" alt="L'écran titre du Pong" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">L'écran titre</figcaption></figure>
<figure style="flex:1 1 200px;max-width:300px;margin:0;"><img src="{{ '/assets/images/pong-game-over.jpg' | relative_url }}" alt="L'écran de fin du Pong" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">L'écran de fin, avec le score</figcaption></figure>
</div>

### La machine à états

Le jeu a trois phases. On passe de l'une à l'autre sur un **appui** (et pas tant que le
bouton reste enfoncé), avec le bouton du stick ou SW1 :

```mermaid
stateDiagram-v2
  [*] --> Title
  Title --> Playing : appui
  Playing --> Playing : balle perdue, il reste des vies (nouveau service)
  Playing --> GameOver : plus de vie
  GameOver --> Title : appui
```

### Les données du jeu

Toutes les données sont regroupées dans trois structures : `Paddle` (position de la
raquette), `Ball` (position et vitesse de la balle) et `Game` (phase, raquette, balle,
score, vies, heure du service). Les positions sont celles du **coin en haut à gauche**
de chaque rectangle.

| Réglage (`config.h`) | Valeur | Rôle |
|---|---|---|
| `SCREEN_WIDTH` × `SCREEN_HEIGHT` | 240 × 320 | Écran en portrait |
| `SCORE_BAR_HEIGHT` | 24 px | Bandeau score / vies en haut |
| `PADDLE_WIDTH` × `PADDLE_HEIGHT` | 40 × 6 px | Raquette, à 10 px du bas |
| `PADDLE_MAX_SPEED` | 5 px par image | Vitesse de la raquette, joystick à fond |
| `BALL_SIZE` | 6 px | Côté de la balle |
| `BALL_SPEED` | 3 px par image | Vitesse verticale de la balle |
| `SERVE_DELAY_MS` | 1000 ms | Pause avant chaque service |
| `START_LIVES` | 3 | Vies au début de la partie |

### Une image du jeu

Toutes les 16 ms, `loop()` fait trois choses, toujours dans le même ordre :

1. **Lire les entrées** : appui sur le stick ou SW1, inclinaison du joystick entre -1 et +1.
2. **Calculer** (`gameUpdate`) : la raquette avance proportionnellement à l'inclinaison,
   la balle avance, puis on teste les collisions.
3. **Dessiner** (`rendererDraw`) : seulement ce qui a changé.

### Les collisions

- **Murs** : quand la balle dépasse un mur, on la **replace contre le mur** et on force
  le sens de sa vitesse (vers l'intérieur). Si on inversait juste la vitesse, une balle
  un peu enfoncée dans le mur pourrait s'inverser à chaque image et rester collée.
- **Raquette** : on teste si les deux rectangles se chevauchent, **seulement quand la
  balle descend**. Au rebond, on la pose juste au-dessus de la raquette.
- **Effet tunnel** : la balle avance de 3 px par image et la raquette fait 6 px de haut,
  donc la balle ne peut pas la traverser entre deux images. Un `static_assert` dans
  `config.h` refuse de compiler si on règle une balle plus rapide que ça.
- **Balle perdue** : quand elle sort par le bas, on enlève une vie, puis on la remet au
  centre et on attend 1 s avec `millis()` avant de la relancer (pas de `delay()`).

### L'affichage sans scintillement

- L'écran complet n'est dessiné qu'**une fois par changement de phase** (titre, début de
  partie, fin).
- Pendant la partie, on efface l'ancienne raquette et l'ancienne balle, puis on dessine
  les nouvelles, seulement si elles ont bougé.
- Le bandeau score / vies n'est réécrit que quand un chiffre change, avec un texte sur
  fond noir qui écrase l'ancien sans effacer la zone.

{: .note }
> Sur notre carte, le joystick est monté dans l'autre sens par rapport à l'écran : sans
> correction, la raquette partait à gauche quand on poussait à droite. On a réglé ça
> avec une seule constante, `JOYSTICK_X_DIRECTION = -1.0f`, en haut de `main.cpp`.

## Le Snake

{: .note }
> **Jalon 1 terminé :** le Snake se joue entièrement sur la console, en solo, sans
> réseau. La conception a été faite sur papier avant le code (séance P1). Les règles du
> mode duo sont sur la page [Objectifs du projet](../objectifs.md), le protocole avec le
> téléphone sur la page [Software](software.md).

### Ce que fait le jalon 1

| Écran | Ce qu'on y fait |
|---|---|
| **Menu** | « SNAKE », le choix du mode et le record. SOLO est sélectionné ; DUO est grisé (« bientôt ») jusqu'au jalon 2. Appui sur le stick ou SW1 pour lancer |
| **Partie** | Le serpent (tête vert clair, corps vert foncé) part vers la droite. Une pomme rouge apparaît sur une case libre ; chaque pomme donne +1 point et une case de plus. Le bandeau affiche le score et le record |
| **Fin** | « PERDU, dans le mur » ou « tu t'es mordu » (ou « BRAVO » si la grille est pleine), avec le score, le record et « Nouveau record ! ». Un appui ramène au menu |

Un quadrillage gris très foncé aide à se repérer sans gêner la lecture. Il est dessiné
une seule fois par partie, sur la marge d'un pixel que laisse chaque case.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 200px;max-width:260px;margin:0;"><img src="{{ '/assets/images/snake-menu.jpg' | relative_url }}" alt="Le menu : SOLO, et DUO grisé jusqu'au jalon 2" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Le menu : SOLO, et DUO grisé jusqu'au jalon 2</figcaption></figure>
<figure style="flex:1 1 200px;max-width:260px;margin:0;"><img src="{{ '/assets/images/snake-partie-1.jpg' | relative_url }}" alt="En partie : score et record dans le bandeau" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">En partie : score et record dans le bandeau</figcaption></figure>
<figure style="flex:1 1 200px;max-width:260px;margin:0;"><img src="{{ '/assets/images/snake-partie-2.jpg' | relative_url }}" alt="Le serpent tourne au joystick, la pomme est en rouge" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Le serpent tourne au joystick, la pomme est en rouge</figcaption></figure>
<figure style="flex:1 1 200px;max-width:260px;margin:0;"><img src="{{ '/assets/images/snake-partie-3.jpg' | relative_url }}" alt="Le quadrillage léger pour se repérer" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Le quadrillage léger pour se repérer</figcaption></figure>
</div>

### La grille

L'écran (240 × 320 en portrait) est découpé en cases de **12 px**, sous le bandeau de
score de 24 px : ça donne une grille de **20 colonnes × 24 lignes**, soit 480 cases. Le
jeu ne raisonne qu'en cases (colonne, ligne) ; on ne passe en pixels qu'au moment de
dessiner : `x = colonne × 12` et `y = 24 + ligne × 12`.

### Les données

| Donnée | Comment | Pourquoi |
|---|---|---|
| Corps du serpent | Tableau circulaire de 480 positions, avec l'indice de la tête et la longueur | Avancer = écrire une nouvelle tête et oublier la queue, sans décaler tout le tableau |
| Occupation de la grille | Un tableau 20 × 24 : case vide, serpent, bonne pomme ou pomme empoisonnée | Savoir tout de suite si une case est prise : collisions, case libre pour une pomme, validation des poses du joueur 2 |
| Direction | Direction actuelle + prochaine direction demandée | Le joystick est lu toutes les 16 ms, mais le serpent ne tourne qu'au pas suivant |
| Partie | Phase, mode (solo ou duo), score, stock de poisons, minuteurs | Tout l'état du jeu au même endroit, comme `Game` dans le Pong |

Le serpent commence avec **4 cases** au centre de la grille, vers la droite.

### Le rythme

La boucle de jeu reste celle du Pong : une image toutes les **16 ms**, sans `delay()`.
Le serpent, lui, a son **propre minuteur** avec `millis()` : il avance d'une case toutes
les **150 ms** (100 ms pendant les 5 s qui suivent une pomme empoisonnée). Entre deux
pas, la boucle continue de lire le joystick, de répondre au réseau et de gérer les
minuteurs du jeu.

### Les commandes

- On garde l'axe du joystick **le plus incliné**, au-delà de 0,5 : une diagonale
  devient la direction dominante.
- La direction demandée est mémorisée et appliquée **au pas suivant**.
- Un demi-tour (droite → gauche directement) est ignoré : le serpent continue tout
  droit (exigence C2).

### L'affichage

À chaque pas, on ne redessine que **deux cases** : la nouvelle tête, et l'ancienne
queue qu'on efface. Quand le serpent grandit, la queue reste en place ; après une pomme
empoisonnée, on efface les 2 cases perdues. L'écran complet n'est redessiné qu'aux
changements de phase, comme dans le Pong (exigence C6).

### La machine à états

```mermaid
stateDiagram-v2
  [*] --> Menu
  Menu --> Partie : appui, mode solo
  Menu --> AttenteJ2 : appui, mode duo
  AttenteJ2 --> Partie : téléphone connecté + appui
  Partie --> Pause : téléphone déconnecté (duo)
  Pause --> Partie : téléphone reconnecté
  Partie --> Fin : serpent mort, ou 15 points en duo
  Fin --> Menu : appui
```

Au jalon 1, seules les phases **Menu**, **Partie** et **Fin** sont codées (mode solo).
L'attente du joueur 2 et la pause arriveront avec le réseau. L'écran d'attente du mode
duo affichera le nom du Wi-Fi de la console et l'adresse à ouvrir sur le téléphone.

### Les modules

| Fichiers | Rôle |
|---|---|
| `include/config.h` | Broches, grille (20 × 24 cases de 12 px), vitesse du serpent, réglages du joystick |
| `src/input.h`, `input.cpp` | Joystick (calibration, axe le plus incliné) et boutons (anti-rebond de 30 ms) |
| `src/game.h`, `game.cpp` | Grille, serpent, pommes, score, record et machine à états. Ne sait rien de l'écran ni du réseau : il calcule, le reste affiche |
| `src/renderer.h`, `renderer.cpp` | Écran complet aux changements de phase, sinon seulement les cases qui ont changé |
| `src/main.cpp` | La boucle seule : lire les entrées, mettre à jour le jeu, dessiner, toutes les 16 ms |
| `network` (à venir) | Point d'accès Wi-Fi, page web, WebSocket et validation des messages (jalon 2) |

Chaque `.h` ne montre que ce dont les autres modules ont besoin ; tout le reste est
`static` dans son `.cpp`. Par exemple, le corps du serpent et la grille ne sont
modifiables que par `game.cpp`.

### Les points délicats

- **Le demi-tour** est testé au moment du pas, contre la direction **réellement prise**
  au pas d'avant, et pas au moment où on pousse le joystick. Sinon, deux virages rapides
  entre deux pas (bas puis gauche, en allant à droite) feraient faire un demi-tour au
  serpent.
- **La queue libère sa case avant le test du corps** : la tête a le droit d'entrer dans
  la case que la queue quitte au même moment. Quand le serpent mange, la queue reste en
  place : c'est comme ça qu'il grandit.
- **La pomme sur une case libre** : on tire un numéro au hasard parmi les cases libres,
  puis on va chercher la case qui porte ce numéro. Ça marche même quand la grille est
  presque pleine, sans boucle d'essais au hasard.
- **Les axes du joystick** : sur la carte de l'encadrant, le joystick est tourné par
  rapport à l'écran, donc les deux axes sont inversés. On règle ça avec
  `JOYSTICK_X_DIRECTION` et `JOYSTICK_Y_DIRECTION` (à `-1.0f`) dans `config.h`.

### Problème résolu : le jeu lagge sur l'USB d'un PC
{: #probleme-lag }

**Le symptôme.** Branchée sur le port USB-A d'un ordinateur, la console laggait
énormément : le serpent se figeait, surtout dans les virages. Branchée sur un chargeur
secteur, le même programme marchait parfaitement.

**Les pistes.** L'encadrant a d'abord pensé à un problème de consommation : un code
trop gourmand, et un port USB de PC qui ne fournirait pas assez de courant. On a gardé
cette piste, mais un détail ne collait pas : le lag arrivait **pile au moment des
virages et des pommes**, c'est-à-dire quand le programme écrit un message au moniteur
série. Avec un problème de courant, le lag n'aurait aucune raison d'arriver à ces
moments-là.

**La cause.** Sur la XIAO ESP32S3, `Serial` passe par l'USB natif de la puce. Quand la
carte est branchée sur un PC, elle voit un ordinateur en face. Si aucun moniteur série
n'est ouvert pour lire les messages, le tampon d'envoi se remplit, et chaque
`Serial.printf()` **attend jusqu'à 100 ms** que le PC le vide. Le jeu est bloqué
pendant ce temps : c'est le lag. Sur un chargeur, il n'y a pas d'ordinateur en face,
la carte le voit et n'attend pas : d'où le jeu fluide. C'est un problème connu des
ESP32-S3 avec l'USB natif.

**La solution.** On a corrigé les deux pistes :

| Correction | Comment | Effet |
|---|---|---|
| Port série non bloquant | `Serial.setTxTimeoutMs(0)` avant `Serial.begin()` | Si personne ne lit, le message est jeté tout de suite au lieu d'attendre : la boucle ne se bloque plus |
| Moins de messages | Seulement les virages, les pommes et la fin de partie, sans coordonnées ; `DEBUG_SERIAL` dans `config.h` pour tout couper | Moins de choses à envoyer à chaque image |
| Moins de consommation | `setCpuFrequencyMhz(160)` au lieu des 240 MHz par défaut | Le processeur consomme moins ; 160 MHz reste largement assez pour le jeu et pour le Wi-Fi du jalon 2 |

**Résultat.** Le jeu est fluide sur l'USB du PC comme sur secteur, avec ou sans
moniteur série ouvert. La leçon pour la suite : dans un jeu, **rien ne doit pouvoir
bloquer la boucle**, même pas un message de debug (exigence C7).

## Les principes qu'on applique partout

```mermaid
flowchart LR
  A["Lire<br/>joystick, boutons"] --> B["Calculer<br/>position, collisions"]
  B --> C["Afficher<br/>seulement ce qui change"]
  C -->|"toutes les 16 ms<br/>avec millis()"| A
```

- **Une boucle de jeu à 16 ms avec `millis()`** (environ 60 images par seconde) et
  **aucun `delay()`** dans `loop()` : le programme ne se bloque jamais, donc les
  commandes restent réactives. C'est la base du Pong et du Snake.
- **Anti-rebond logiciel de 30 ms** sur les boutons : un seul événement par appui.
- **Joystick calibré au démarrage** (moyenne de 16 lectures), avec une zone morte de
  300 autour du centre pour ignorer le bruit de l'ADC, puis ramené entre -1 et +1.
- **Affichage sans scintillement** : on efface l'ancien objet et on dessine le nouveau,
  au lieu de repeindre tout l'écran à chaque image.
- **`delay(1500)` après `Serial.begin()`** : avec l'USB natif, le port disparaît à chaque
  redémarrage, et sans ce délai on perd les premiers messages.
- **Un port série qui ne bloque jamais** (`Serial.setTxTimeoutMs(0)`) et peu de
  messages : sinon, branchée sur un PC sans moniteur ouvert, la console attend à chaque
  message et le jeu lagge (voir le problème résolu dans la partie Snake).

## Compiler et téléverser

1. Ouvrir le dossier du projet dans VSCode : `project/firmware/tests-modules/`,
   `project/firmware/pong/` ou `project/firmware/snake/`.
2. Pour les tests, choisir l'environnement dans la barre du bas (`env:...`).
3. Téléverser avec **→**, puis ouvrir le moniteur série avec l'icône de prise. Pour le
   Pong et le Snake, ne pas toucher au joystick au démarrage : c'est le moment de la
   calibration.

Si la carte n'est plus reconnue : maintenir **BOOT**, brancher l'USB, relâcher BOOT,
puis téléverser à nouveau.

[📁 Code du firmware]({{ site.gh_edit_repository }}/tree/main/project/firmware){: .btn }
