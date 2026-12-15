---
layout: default
title: "Étape 2 : tester la carte"
parent: Fabrication et assemblage
nav_order: 2
---

# Étape 2 : tester la carte

On teste chaque fonction **avant** de commencer le jeu : un problème trouvé maintenant
coûte cinq minutes, le même découvert en plein projet peut coûter une séance.

## Test hors tension

Multimètre en mode **continuité**, carte **débranchée** :

| Mesure | Attendu | Pourquoi |
|---|---|---|
| Entre 3V3 et GND (broches 1 et 4 du connecteur I2C) | Pas de bip continu | Un bip continu = court-circuit à trouver avant de brancher l'USB. Un bip bref au premier contact est normal, les condensateurs se chargent |
| Entre chaque bouton et sa broche de la XIAO | Bip quand le bouton est appuyé, rien sinon | Vérifie la soudure des boutons |
| Entre chaque broche du connecteur de l'écran et sa broche de la XIAO | Bip | Vérifie le câblage de l'écran avant de le monter |

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 300px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-test-continuite.jpg' | relative_url }}" alt="Entre 3V3 et GND, le multimètre affiche « OPEn » : aucun court-circuit" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Entre 3V3 et GND, le multimètre affiche « OPEn » : aucun court-circuit</figcaption></figure>
</div>

## Première mise sous tension

USB-C branché, **sans l'écran** :

| Vérification | Attendu |
|---|---|
| LED témoin | Allumée (le courant est faible avec la résistance de 1 kΩ, moins de 1 mA, mais la LED bleue reste bien visible) |
| Tension entre 3V3 et GND (broches 1 et 4 du connecteur I2C) | 3,3 V (à 0,1 V près) |
| Tension de SDA et de SCL au repos (broches 2 et 3) | 3,3 V : les résistances de tirage font leur travail |
| Échauffement après une minute | Rien ne chauffe, la XIAO peut être tiède |

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-sous-tension.jpg' | relative_url }}" alt="Première mise sous tension : la LED bleue POWER et la LED de la XIAO s'allument" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Première mise sous tension : la LED bleue POWER et la LED de la XIAO s'allument</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/carte-test-tension.jpg' | relative_url }}" alt="Mesure de la tension sur le connecteur I2C, carte alimentée" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Mesure de la tension sur le connecteur I2C, carte alimentée</figcaption></figure>
</div>

## Tests avec les programmes du TD2

La carte suit le brochage du TD2 : nos programmes de test servent tels quels. Pour aller
plus vite, on a regroupé les trois premiers tests dans un seul programme,
`test_carte.cpp`, qui fait clignoter la LED de la XIAO et affiche au moniteur série l'état
des boutons et du joystick cinq fois par seconde.

📄 Code : [`src/test_carte.cpp`]({{ site.gh_edit_repository }}/blob/main/project/firmware/tests-modules/src/test_carte.cpp) (environnement PlatformIO `test_carte`)

Le moniteur série pendant le test, sur notre carte :

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 300px;max-width:360px;margin:0;"><video src="{{ '/assets/videos/13-test-carte-moniteur.mp4' | relative_url }}" controls muted playsinline style="width:100%;border-radius:4px;"></video><figcaption style="font-size:0.85em;opacity:0.8;">test_carte : les lignes défilent cinq fois par seconde, joystick au repos</figcaption></figure>
</div>

Format d'une ligne :

```text
SW1=HIGH SW2=HIGH | brut X=1900 Y=1913 SEL=0 | norm X=+0.00 Y=+0.00
>>> SW1 (D5) : appui n°1
```

### 8.1 Téléversement

La LED orange de la XIAO clignote toutes les 500 ms : la carte se programme bien une
fois soudée. Le programme `blink` seul fait la même chose.

### 8.2 Boutons

- SW1 (D5) et SW2 (D6) affichent **HIGH au repos** et **LOW quand on appuie** : ils
  relient leur broche à GND, et le tirage interne remonte la broche au repos.
- Chaque appui affiche **un seul** message « appui n°X », grâce à l'anti-rebond de 30 ms.
- SW2 passe par la résistance de 1 kΩ en série sur D6. Avec le tirage interne (environ
  45 kΩ), la broche descend quand même à moins de 0,1 V à l'appui : elle est bien lue à
  LOW.

### 8.3 Joystick

- **Valeurs brutes** : au repos, on lit **X entre 1880 et 1900 et Y entre 1870 et 1913**
  (le centre n'est pas pile 2048, comme sur la breadboard), 0 et 4095 aux butées, et
  `SEL=1` quand on enfonce le stick.
- **Valeurs normalisées** : 0.00 au repos, -1.00 et +1.00 aux butées. Il ne faut pas
  toucher au joystick pendant le démarrage, c'est le moment de la calibration.

## Bilan

| Test | Attendu | État |
|---|---|---|
| Continuité 3V3 / GND | Pas de court-circuit | ✅ |
| LED témoin | Allumée dès l'USB branché | ✅ |
| Tension 3V3 | 3,3 V ± 0,1 V | ✅ |
| SDA et SCL au repos | 3,3 V | ✅ |
| 8.1 Téléversement | LED orange qui clignote | ✅ |
| 8.2 SW1 (D5) | HIGH au repos, LOW appuyé, 1 appui = 1 message | ✅ |
| 8.2 SW2 (D6) | Pareil, à travers la résistance de 1 kΩ | ✅ |
| 8.3 Joystick brut | Au repos X ≈ 1880 à 1900, Y ≈ 1870 à 1913 ; 0 / 4095 aux butées ; bouton lu | ✅ |
| 8.3 Joystick normalisé | 0 au repos, -1 / +1 aux butées | ✅ |
| 8.4 Écran | Texte et formes affichés, bonnes couleurs | ✅ Validé avec le Pong |
| 8.5 Test global | Un objet suit le joystick, réaction au bouton | ✅ Validé avec le Pong |

## La suite

On a monté l'écran sur son connecteur (carte débranchée), puis on est passé directement
au Pong : il utilise l'écran, le joystick et le bouton du stick en même temps, donc il
valide les étapes 8.4 et 8.5 d'un coup. Le détail est sur les pages
[Firmware](../conception/firmware.md) et [Tests et résultats](../tests.md).

Il ne reste plus qu'à monter la console dans son boîtier :
[Étape 3 : monter le boîtier](etape-3.md).
