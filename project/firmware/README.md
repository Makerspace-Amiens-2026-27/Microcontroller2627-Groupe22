# Firmware

Le **firmware** est le code qui tourne sur la carte électronique.
Il se développe avec **VSCode** et l'extension **PlatformIO**
(voir [Installation de VSCode et PlatformIO](https://doc.makerspace-amiens.fr/docs/tutorials/software/vscode-platformio/installation-vscode/)).

- **Carte cible :** Seeed Studio XIAO ESP32S3 Plus (framework Arduino)
- **Bibliothèques :** listées dans `platformio.ini` (`lib_deps`), avec leur version
  - `adafruit/DHT sensor library` et `adafruit/Adafruit Unified Sensor` : capteur DHT11
  - `adafruit/Adafruit ST7735 and ST7789 Library` : écran TFT ST7789 (tests et Pong)

Le détail des tests (câblage, résultats, vidéos) est dans le journal de bord :
[TD microcontrôleur](../../docs/journal/etudiant-1/2026-11-13.md). Les tests de la carte
soudée sont sur la page [Fabrication et assemblage](../../docs/fabrication/etape-2.md),
et le Pong est expliqué sur la page [Firmware](../../docs/conception/firmware.md).

## Organisation

```text
firmware/
├── tests-modules/        programmes de test des TD
│   ├── platformio.ini    carte, bibliothèques, un environnement par programme
│   ├── include/
│   │   └── config.h      brochage de la console (toutes les broches)
│   └── src/              un fichier par programme de test
├── pong/                 Pong 1 joueur sur la carte soudée
│   ├── platformio.ini    environnement pong
│   ├── include/
│   │   └── config.h      brochage de la carte + réglages du jeu
│   └── src/
│       └── main.cpp      le jeu
└── snake/                Snake du projet, découpé en modules
    ├── platformio.ini    environnement snake
    ├── include/
    │   └── config.h      brochage, grille, vitesse, joystick
    └── src/
        ├── main.cpp         la boucle : entrées, jeu, affichage
        ├── input.h/.cpp     joystick et boutons
        ├── game.h/.cpp      grille, serpent, pommes, score, machine à états
        └── renderer.h/.cpp  tout l'affichage
```

Dans chaque projet, toutes les broches sont dans `include/config.h` : si le câblage
change, on ne modifie que ce fichier.

Le dossier `.pio/` (fichiers de compilation) est ignoré par git : ne le commitez pas.

## Les programmes

Chaque programme est dans son propre fichier de `src/` et a son propre environnement
dans `platformio.ini`. Un environnement ne compile qu'un seul fichier.

| Environnement | Fichier | Ce qu'il fait |
|---|---|---|
| `blink` | `src/blink.cpp` | Fait clignoter la LED orange de la XIAO (vérifie que la carte se programme) |
| `serie_teleplot` | `src/serie_teleplot.cpp` | Envoie un sinus et un cosinus sur le port série pour TelePlot |
| `bouton_niveau` | `src/bouton_niveau.cpp` | Affiche le niveau du bouton (HIGH relâché, LOW appuyé) |
| `bouton_antirebond` | `src/bouton_antirebond.cpp` | Compte les appuis, un seul événement par appui (anti-rebond 30 ms) |
| `joystick_brut` | `src/joystick_brut.cpp` | Affiche les valeurs brutes x, y (0 à 4095) et le bouton SW |
| `joystick_normalise` | `src/joystick_normalise.cpp` | Calibre le centre et donne x entre -1 et +1 avec une zone morte |
| `buzzer` | `src/buzzer.cpp` | Joue une gamme (buzzer passif) puis un bip HIGH (buzzer actif) |
| `ecran` | `src/ecran.cpp` | Affiche « PONG », un rectangle et un disque sur l'écran ST7789 |
| `test_global` | `src/test_global.cpp` | Test des 4 modules : le point suit le joystick, le bouton fait biper |
| `dht11` | `src/dht11.cpp` | Température et humidité du KY-015 (DHT11), format TelePlot |
| `son_ky037` | `src/son_ky037.cpp` | Volume crête à crête et sortie DO du capteur de son KY-037 |
| `laser_bouton` | `src/laser_bouton.cpp` | Laser KY-008 qui clignote puis s'allume tant que le bouton est appuyé |
| `test_carte` | `src/test_carte.cpp` | Test de la carte soudée (étapes 8.1 à 8.3) : LED, SW1, SW2, joystick brut et normalisé |

Si aucun environnement n'est choisi dans la barre du bas, c'est `test_carte` qui est
compilé (réglage `default_envs` du `platformio.ini`).

## Le Pong

`pong/src/main.cpp` : Pong à un joueur, d'après le tuto
[Le Pong sur la console](https://doc.makerspace-amiens.fr/workshops/microcontroleur/tutorials/collisions-fsm-pong/).

- **Commandes :** joystick gauche / droite pour la raquette, appui sur le stick (ou SW1)
  pour démarrer et pour revenir au titre.
- **Au démarrage :** ne pas toucher au joystick, c'est le moment de la calibration.
- **Moniteur série (115200) :** affiche les changements de phase (`Title -> Playing`,
  `Balle perdue, vies = 2`, `Playing -> GameOver (score 11)`…).
- **Réglages :** taille de la raquette et de la balle, vitesses, nombre de vies et pause
  du service sont dans `pong/include/config.h`.
- Si la raquette part du mauvais côté sur une autre carte, changer
  `JOYSTICK_X_DIRECTION` en haut de `main.cpp` (`-1.0f` sur la nôtre).

## Le Snake

`snake/` : le Snake du projet, expliqué sur la page
[Firmware](../../docs/conception/firmware.md). Jalon 1 : mode solo complet, sans réseau.

- **Commandes :** joystick pour diriger le serpent (et choisir le mode dans le menu),
  appui sur le stick ou SW1 pour lancer une partie et revenir au menu.
- **Au démarrage :** ne pas toucher au joystick, c'est le moment de la calibration.
- **Moniteur série (115200) :** les virages, les pommes mangées et la fin de partie,
  rien d'autre.
- **Réglages :** taille de la grille, vitesse du serpent, longueur de départ et sens des
  axes du joystick dans `snake/include/config.h`. Le mode duo s'activera avec
  `DUO_AVAILABLE` quand le réseau sera prêt (jalon 2).
- **Consommation et debug :** le processeur tourne à 160 MHz (`CPU_FREQ_MHZ`), le port
  série ne bloque jamais (`Serial.setTxTimeoutMs(0)`), et `DEBUG_SERIAL = false` coupe
  tous les messages. Sans ça, branchée sur un PC sans moniteur ouvert, la console
  laggait.

## Brochage

| Module | Broche XIAO |
|---|---|
| Bouton `S` | D5 |
| Joystick `VRx` / `VRy` / `SW` | D0 / D1 / D2 |
| Buzzer `S` | D3 (seulement sur breadboard) |
| Écran `SCK` / `MOSI` | D9 / D10 |
| Écran `DC` / `RESET` | D8 / D7 |
| Écran `CS` | GND |
| DHT11 `S`, ou KY-037 `AO` | D4 |
| KY-037 `DO`, ou laser `S` | D6 |
| Tous `VCC` / `GND` | 3V3 / GND (jamais 5V) |

## Compiler et téléverser

1. Dans VSCode, ouvrez le dossier `firmware/tests-modules/`, `firmware/pong/` ou
   `firmware/snake/` (`File > Open Folder`), pas la racine du repo : sinon PlatformIO
   ne détecte pas le projet.
2. Pour les tests, cliquez sur le nom de l'environnement (`env:...`) dans la barre du
   bas et choisissez le programme. Le Pong et le Snake n'ont qu'un environnement chacun
   (`pong`, `snake`).
3. Branchez la carte en USB.
4. Dans la barre du bas : **✓** pour compiler, **→** pour téléverser, **🔌** pour ouvrir
   le moniteur série (ou **Upload and Monitor** dans le menu PlatformIO).
5. Pour les programmes qui envoient des courbes (`serie_teleplot`, `dht11`,
   `son_ky037`), ouvrez TelePlot sur le port COM à 115200 bauds. Fermez TelePlot
   avant de téléverser, sinon le port est occupé.

Si le téléversement échoue : débrancher la carte, maintenir le bouton **B**, rebrancher,
relâcher **B**, relancer le téléversement, puis appuyer sur **R**.
