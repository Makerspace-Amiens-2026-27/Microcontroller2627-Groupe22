---
layout: default
nav_order: 5
title: Conception
has_children: true
---

# Conception

La console se découpe en deux parties : la **carte électronique**, qui réunit tous les
modules autour de la XIAO, et le **firmware**, le code qui tourne dessus.

## Architecture globale

```mermaid
flowchart LR
  USB["USB-C<br/>(alimentation + programmation)"] --> X["XIAO ESP32S3<br/>régulateur 3,3 V intégré"]
  J["Joystick<br/>2 axes + bouton"] -->|"ADC D0, D1 · D2"| X
  B["Boutons SW1, SW2"] -->|"D5, D6"| X
  X -->|"SPI D7 à D10"| E["Écran TFT ST7789<br/>240 × 320"]
  X ---|"I2C D3, D4"| I["Connecteur I2C<br/>(extension)"]
  X -->|"3V3"| L["LED témoin"]
  X <-.->|"Wi-Fi + WebSocket"| N["Navigateur du joueur 2<br/>(projet Snake)"]
```

| Bloc | Rôle |
|---|---|
| **XIAO ESP32S3** | Le cerveau : lit les commandes, fait tourner le jeu, pilote l'écran, et créera le point d'accès Wi-Fi |
| **USB-C** | Alimente la console en 5 V et sert à la programmer ; la XIAO en tire le 3,3 V pour toute la carte |
| **Joystick** | Deux potentiomètres lus par l'ADC (axes X et Y), plus un bouton quand on enfonce le stick |
| **SW1, SW2** | Deux boutons poussoirs reliés à GND, lus avec le tirage interne de la XIAO |
| **Écran TFT** | Affiche le jeu, piloté en SPI (le signal le plus rapide de la carte) |
| **Connecteur I2C** | Réservé pour ajouter un module plus tard (capteur, manette…) |
| **LED témoin** | S'allume dès que la carte est alimentée |
| **Navigateur** | Le joueur 2, connecté en Wi-Fi à la console (à faire pendant le projet Snake) |

## Les pages de conception

- [Électronique](electronique/index.md) : l'architecture électronique et la
  [carte principale](electronique/carte-principale.md) (schéma, rev A, rev B, nomenclature).
- [Firmware](firmware.md) : l'organisation du code, les programmes de test et le Pong.
- [Software](software.md) : la page web du joueur 2 et sa communication avec la console
  (projet Snake, à venir).
