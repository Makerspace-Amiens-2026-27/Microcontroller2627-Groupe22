---
layout: default
title: Firmware
parent: Conception
nav_order: 3
---

# Firmware

Le firmware est le code qui tourne sur la XIAO. Pour l'instant, il se compose des
**programmes de test** des TD (un programme par module, puis un test de la carte
soudée) et du **Pong**, le premier jeu complet sur la console. Le Snake reprendra la
même structure que le Pong.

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

Le firmware est rangé en **deux projets PlatformIO** dans `project/firmware/` :

```text
firmware/
├── tests-modules/        programmes de test des TD
│   ├── platformio.ini    un environnement par programme
│   ├── include/config.h  brochage de la console
│   └── src/              un fichier par programme
└── pong/                 le Pong sur la carte soudée
    ├── platformio.ini
    ├── include/config.h  brochage + réglages du jeu
    └── src/main.cpp
```

Dans `tests-modules`, chaque environnement ne compile qu'un seul fichier de `src/`, ce
qui évite d'avoir plusieurs `setup()` et `loop()` en même temps. Dans les deux projets,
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

## Compiler et téléverser

1. Ouvrir le dossier du projet dans VSCode : `project/firmware/tests-modules/` ou
   `project/firmware/pong/`.
2. Pour les tests, choisir l'environnement dans la barre du bas (`env:...`).
3. Téléverser avec **→**, puis ouvrir le moniteur série avec l'icône de prise. Pour le
   Pong, ne pas toucher au joystick au démarrage : c'est le moment de la calibration.

Si la carte n'est plus reconnue : maintenir **BOOT**, brancher l'USB, relâcher BOOT,
puis téléverser à nouveau.

## La suite

Le Snake reprendra la base du Pong : boucle à 16 ms, machine à états pour les écrans
(attente, partie, fin) et affichage de ce qui change seulement. Il sera découpé en
modules (`input`, `game`, `renderer`, `network`), avec un protocole WebSocket documenté
pour le joueur du navigateur.

[📁 Code du firmware]({{ site.gh_edit_repository }}/tree/main/project/firmware){: .btn }
