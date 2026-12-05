---
layout: default
title: Firmware
parent: Conception
nav_order: 3
---

# Firmware

Le firmware est le code qui tourne sur la XIAO. Pour l'instant, il se compose des
**programmes de test** des TD : un programme par module, puis un test de la carte
soudée. Ils serviront de base au Pong, puis au Snake.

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

Tous les programmes sont dans **un seul projet PlatformIO**, `project/firmware/tests-modules/` :
un fichier par programme dans `src/`, et un environnement par programme dans
`platformio.ini`. Chaque environnement ne compile qu'un seul fichier, ce qui évite
d'avoir plusieurs `setup()` et `loop()` en même temps.

```text
tests-modules/
├── platformio.ini    carte, bibliothèques, un environnement par programme
├── include/
│   └── config.h      brochage de la console (toutes les broches au même endroit)
└── src/              un fichier par programme
```

Toutes les broches sont dans `include/config.h` : si le câblage change, on ne modifie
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

1. Ouvrir le dossier `project/firmware/tests-modules/` dans VSCode.
2. Choisir l'environnement dans la barre du bas (`env:...`).
3. Téléverser avec **→**, puis ouvrir le moniteur série avec l'icône de prise.

Si la carte n'est plus reconnue : maintenir **BOOT**, brancher l'USB, relâcher BOOT,
puis téléverser à nouveau.

## La suite

Le firmware du Snake sera découpé en modules (`input`, `game`, `renderer`, `network`),
avec une machine à états pour les écrans (attente, partie, fin) et un protocole
WebSocket documenté pour le joueur du navigateur.

[📁 Code du firmware]({{ site.gh_edit_repository }}/tree/main/project/firmware){: .btn }
