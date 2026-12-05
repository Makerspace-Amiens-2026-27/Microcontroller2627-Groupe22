---
layout: home
nav_order: 1
title: Accueil
permalink: /
---

# Console Snake multijoueur
{: .fs-9 }

Une console de jeu portable façon Game Boy, construite autour d'une **XIAO ESP32S3** :
un écran couleur, un joystick et deux boutons sur une carte électronique qu'on a
conçue sous KiCad, puis soudée. Le but final : un **Snake à deux joueurs**, un sur la
console et l'autre sur son téléphone, relié en Wi-Fi.
{: .fs-6 .fw-300 }

[Repo GitHub]({{ site.gh_edit_repository }}){: .btn .btn-primary .fs-5 .mb-4 .mb-md-0 .mr-2 }
[La carte électronique](conception/electronique/carte-principale.md){: .btn .fs-5 .mb-4 .mb-md-0 .mr-2 }
[Journal de bord](journal/index.md){: .btn .fs-5 .mb-4 .mb-md-0 }

---

## Le projet en bref

| | |
|---|---|
| **Cadre** | Atelier Microcontrôleurs, MakerSpace d'Amiens (UniLaSalle) |
| **Équipe** | Groupe 22 : Maxence DUHAMEL et Romain DELLIEUX, en binôme |
| **Carte** | Seeed Studio XIAO ESP32S3 Plus (framework Arduino, VSCode + PlatformIO) |
| **Console** | Écran TFT 240 × 320 (ST7789, SPI), joystick analogique, 2 boutons, connecteur I2C |
| **Jeu final** | Snake sur la console, second joueur dans un navigateur en Wi-Fi et WebSocket |

## Où on en est

| Étape | Contenu | État |
|---|---|---|
| TD1 | Chaîne d'outils, premier programme, port série | ✅ Terminé |
| TD2 | Modules de la mallette sur breadboard : bouton, joystick, buzzer, écran | ✅ Terminé |
| TD3 | Conception de la carte sous KiCad : schéma (validation 1) et routage (validation 2) | ✅ Validé |
| TD4 | Soudure de la carte finale et tests (jusqu'au joystick, étape 8.3) | 🔄 En cours |
| TD4 | Test de l'écran sur la carte, puis le Pong | ⏳ À venir |
| Projet | Snake multijoueur (console + navigateur) | ⏳ À venir |

## Ce qu'on a déjà

- **Les modules testés un par un** sur breadboard, avec un programme par test, des
  vidéos et les résultats : voir le [journal de bord](journal/index.md).
- **La carte de la console**, conçue sous KiCad en deux révisions : une rev A sur deux
  couches, puis une rev B optimisée sur une seule couche, sans aucun via. Le schéma et
  les deux PCB sont consultables en direct sur la page
  [Carte principale](conception/electronique/carte-principale.md).
- **La carte finale soudée**, en cours de test avec nos programmes du TD2 :
  voir [Fabrication et assemblage](fabrication/index.md).
- **Le code de test**, rangé dans un seul projet PlatformIO :
  [Firmware](conception/firmware.md).

## Architecture de la console

```mermaid
flowchart LR
  USB["USB-C"] -->|"5 V"| X["XIAO ESP32S3"]
  J["Joystick"] -->|"ADC : D0, D1<br/>bouton : D2"| X
  B["SW1, SW2"] -->|"D5, D6"| X
  X -->|"SPI : D7 à D10"| E["Écran TFT"]
  X ---|"I2C : D3, D4"| I["Connecteur I2C"]
  X -->|"3V3"| L["LED témoin"]
  X <-.->|"Wi-Fi + WebSocket<br/>(projet Snake)"| N["Navigateur<br/>du joueur 2"]
```
