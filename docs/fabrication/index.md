---
layout: default
title: Fabrication et assemblage
nav_order: 6
has_children: true
---

# Fabrication et assemblage

Une fois notre routage validé, l'encadrant nous a remis la **carte finale**, déjà
fabriquée, avec un sachet de composants. Fabriquer un PCB chez un fournisseur prend une
à trois semaines, plus que l'intervalle entre deux TD : la carte fournie suit le même
cahier des charges que la nôtre (même brochage), mais avec **son propre placement**.

Cette section explique comment on l'a soudée, testée, puis montée dans son boîtier.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 300px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-soudee-dessus.jpg' | relative_url }}" alt="La carte finale soudée" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">La carte finale soudée</figcaption></figure>
</div>

## Matériel

| Élément | Détail |
|---|---|
| Carte nue | Carte finale de l'encadrant (« Makerspace - Microcontroller », V1.0.0) |
| Microcontrôleur | XIAO ESP32S3 Plus avec ses barrettes |
| Modules | Écran TFT 14 broches, joystick SparkFun, 2 boutons poussoirs CMS |
| Composants CMS 1206 | 2 × 1 kΩ, 2 × 4,7 kΩ, 2 × 100 nF, 1 × 10 µF, 1 LED bleue |
| Connecteurs | Connecteur I2C 4 broches, connecteur femelle 1 × 14 pour l'écran |

## Outils

- Station de soudage Weller WT 1010 (on a soudé autour de 400 °C)
- Fil de soudure, flux, tresse à dessouder
- Flux en seringue, brucelles, loupe, pince coupante
- Multimètre (continuité et tension continue)
- PC avec VSCode et PlatformIO pour les tests

{: .warning }
> La panne du fer dépasse 300 °C : on le repose toujours sur son support. On soude dans
> une pièce aérée, et on porte des lunettes pour couper les pattes des composants
> traversants.

## Les étapes

| Étape | Contenu | État |
|---|---|---|
| [Étape 1 : souder la carte](etape-1.md) | Ordre de soudure, emplacement de chaque composant, inspection | ✅ |
| [Étape 2 : tester la carte](etape-2.md) | Tests hors tension, mise sous tension, LED, boutons, joystick, puis écran avec le Pong | ✅ |
| [Étape 3 : monter le boîtier](etape-3.md) | Inserts filetés posés à chaud, carte dans le fond, capot vissé | ✅ |

## Fichiers

- [Projets KiCad de notre carte]({{ site.gh_edit_repository }}/tree/main/project/ecad)
  (rev A et rev B, voir la page [Carte principale](../conception/electronique/carte-principale.md))
- [Programmes de test]({{ site.gh_edit_repository }}/tree/main/project/firmware/tests-modules)
