---
layout: default
title: "Étape 1 : souder la carte"
parent: Fabrication et assemblage
nav_order: 1
---

# Étape 1 : souder la carte

## Repérer les composants

La carte de l'encadrant n'a pas le même placement que la nôtre. On a donc retrouvé
l'emplacement de chaque composant CMS en croisant **son schéma et son PCB** : chaque
pastille porte le nom de son signal (3V3, GND, SDA…), ce qui lève tous les doutes.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 300px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-kit-avant-soudure.jpg' | relative_url }}" alt="La carte nue et le sachet de composants avant la soudure" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">La carte nue et le sachet de composants avant la soudure</figcaption></figure>
</div>

| Emplacement sur la carte | Repère | Valeur | Marquage | Rôle |
|---|---|---|---|---|
| En haut à gauche, contre la broche 1 du connecteur DISPLAY (2 composants) | C2 et C4 | 100 nF et 10 µF | aucun | Découplage de l'écran |
| À droite du marquage POWER, composant de gauche | D1 | LED bleue | – | Témoin d'alimentation |
| À droite du marquage POWER, composant de droite | R1 | 1 kΩ | `1001` | Résistance de la LED |
| En haut à droite, au-dessus du connecteur I2C | C3 | 100 nF | aucun | Découplage du connecteur I2C |
| À gauche du connecteur I2C, résistance du haut (SDA) | R3 | 4,7 kΩ | `4701` | Tirage de SDA |
| À gauche du connecteur I2C, résistance du bas (SCL) | R2 | 4,7 kΩ | `4701` | Tirage de SCL |
| Au-dessus du bouton BTN1 | R4 | 1 kΩ | `1001` | Résistance en série sur D6 |

Points d'attention :

- **Les condensateurs n'ont aucun marquage** : on les sort du sachet un par un pour ne
  pas mélanger le 10 µF et les 100 nF. Les deux du haut à gauche sont branchés pareil
  (entre 3V3 et GND), leur ordre n'a donc pas d'importance.
- **Les résistances** se reconnaissent à leur code à 4 chiffres (3 chiffres puis le
  nombre de zéros) : `1001` = 100 × 10¹ = 1 kΩ, `4701` = 470 × 10¹ = 4,7 kΩ.
- **La LED est polarisée** : sa cathode va sur la pastille marquée « 1 GND », côté du
  repère de cathode de la LED (marque verte ou coin coupé).

## Souder, du plus bas au plus haut

On soude d'abord les composants les plus plats, pour que la carte reste à plat sur la
table jusqu'au bout.

| Ordre | Composants | Pourquoi à ce moment-là |
|---|---|---|
| 1 | Résistances et condensateurs 1206 | Les plus plats, faciles d'accès sur une carte vide |
| 2 | LED | Plate aussi, mais polarisée |
| 3 | Boutons CMS | Plus hauts que les 1206 |
| 4 | Connecteur I2C | Traversant, encore bas |
| 5 | XIAO sur ses barrettes, USB-C vers le bord | Traversant, plus haut |
| 6 | Joystick (toutes les pattes) | Le plus haut et le plus encombrant |
| 7 | Connecteur de l'écran | En dernier, l'écran se monte par-dessus |

### Méthode pour un CMS

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-poste-soudure.jpg' | relative_url }}" alt="Le poste de soudure : station Weller, brucelles, et les composants sortis un par un" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Le poste de soudure : station Weller, brucelles, et les composants sortis un par un</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-soudure-cms.jpg' | relative_url }}" alt="Un CMS tenu à la brucelle pendant qu'on reprend la goutte de soudure (zone POWER)" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Un CMS tenu à la brucelle pendant qu'on reprend la goutte de soudure (zone POWER)</figcaption></figure>
</div>


1. **Étamer une seule pastille** avec une petite goutte de soudure.
2. **Poser le composant** à la brucelle, réchauffer la goutte et laisser le composant
   s'y enfoncer, bien à plat et centré.
3. **Souder l'autre côté**, puis reprendre le premier pour une soudure propre.

Une bonne soudure forme un **ménisque** lisse et brillant entre la pastille et le
composant. Une boule terne ou un composant dressé sur une seule pastille se reprend à la
tresse. Un peu de **flux** sur les pastilles avant de reprendre une soudure l'aide à bien
s'étaler.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-flux-led.jpg' | relative_url }}" alt="Flux déposé sur la LED avant de reprendre sa soudure" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Flux déposé sur la LED avant de reprendre sa soudure</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><video src="{{ '/assets/videos/11-soudure-cms.mp4' | relative_url }}" controls muted playsinline style="width:100%;border-radius:4px;"></video><figcaption style="font-size:0.85em;opacity:0.8;">Soudure d'un composant CMS</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><video src="{{ '/assets/videos/12-soudure-binome.mp4' | relative_url }}" controls muted playsinline style="width:100%;border-radius:4px;"></video><figcaption style="font-size:0.85em;opacity:0.8;">Soudure à deux mains : brucelle et fer</figcaption></figure>
</div>

### Méthode pour un traversant

On insère le composant par le dessus, on retourne la carte et on soude **une seule
patte**. On vérifie qu'il est bien perpendiculaire (on peut encore le redresser en
réchauffant cette patte), puis on soude les autres. Une bonne soudure traversante a la
forme d'un petit **cône** brillant. On coupe ensuite les pattes qui dépassent.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 300px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-soudure-traversants.jpg' | relative_url }}" alt="Soudure des barrettes de la XIAO et du joystick, par le dessous" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Soudure des barrettes de la XIAO et du joystick, par le dessous</figcaption></figure>
</div>

Pour la **XIAO**, on ne chauffe pas trop longtemps la même broche : on passe à la
suivante et on revient plus tard si besoin. Le **joystick** est soudé sur toutes ses
pattes, même celles de maintien, car elles encaissent la force du pouce.

## Inspecter

Avant toute mise sous tension, on a vérifié chaque soudure à la loupe, dessus puis
dessous :

- aucun **pont** de soudure entre deux pastilles ou deux broches voisines, surtout sur
  les barrettes de la XIAO ;
- aucune soudure **sèche** (terne, granuleuse) ;
- aucune patte oubliée ;
- aucun résidu ni bout de patte coupé qui traîne sur la carte.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-soudee-dessus.jpg' | relative_url }}" alt="La carte soudée, côté composants" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">La carte soudée, côté composants</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-soudee-dessous.jpg' | relative_url }}" alt="La carte soudée, côté soudures : un cône propre sur chaque broche" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">La carte soudée, côté soudures : un cône propre sur chaque broche</figcaption></figure>
</div>

La suite : [Étape 2 : tester la carte](etape-2.md).
