---
layout: default
title: Électronique
parent: Conception
nav_order: 1
has_children: true
---

# Électronique

Toute l'électronique de la console tient sur **une seule carte**, la
[carte principale](carte-principale.md). Elle ne contient aucun composant actif en plus de la
XIAO : le reste, ce sont des connecteurs, des boutons, le joystick et quelques composants
passifs.

## Architecture électronique

| Fonction | Composants | Liaison avec la XIAO |
|---|---|---|
| Microcontrôleur | XIAO ESP32S3 sur barrettes | – |
| Affichage | Écran TFT SPI 14 broches sur connecteur 1 × 14 | SPI : D7 (RESET), D8 (DC), D9 (SCK), D10 (MOSI), CS à GND |
| Commande du joueur 1 | Joystick analogique SparkFun | ADC : D0 (X), D1 (Y), bouton sur D2 |
| Commande du joueur 2 | 2 boutons CMS | D5 (SW1), D6 (SW2), vers GND |
| Extension | Connecteur I2C 4 broches + 2 résistances de tirage | D3 (SDA), D4 (SCL) |
| Témoin | LED + résistance série | Sur le 3V3 |
| Découplage | Condensateurs près de la XIAO, de l'écran et du joystick | Entre 3V3 et GND |

## Alimentation

- La console est alimentée par l'**USB-C de la XIAO** (5 V). Le régulateur intégré à la
  XIAO fournit le **3,3 V** à toute la carte.
- **Aucun module n'est alimenté en 5 V** : les entrées de l'ESP32-S3 ne supportent pas
  plus de 3,3 V. C'est particulièrement important pour le joystick, dont les sorties
  arrivent directement sur l'ADC.
- La plus grosse consommation vient de l'ESP32-S3 lui-même, surtout quand le Wi-Fi émet
  (pointes de plusieurs centaines de mA), et du rétroéclairage de l'écran. C'est pour ça
  que les pistes 3V3 et GND sont deux fois plus larges que les pistes de signal (0,5 mm
  au lieu de 0,25 mm).

[📁 Fichiers KiCad]({{ site.gh_edit_repository }}/tree/main/project/ecad){: .btn }
