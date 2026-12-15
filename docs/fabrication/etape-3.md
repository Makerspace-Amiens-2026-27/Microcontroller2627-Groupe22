---
layout: default
title: "Étape 3 : monter le boîtier"
parent: Fabrication et assemblage
nav_order: 3
---

# Étape 3 : monter la console dans son boîtier

Une fois la carte testée et l'écran validé avec le Pong, on l'a montée dans un boîtier
en deux parties : un **fond**, qui reçoit la carte, et un **capot**, percé pour l'écran,
le joystick et les deux boutons.

## Poser les inserts filetés

Le capot et le fond se vissent ensemble. Pour ne pas visser directement dans le
plastique, on pose des **inserts filetés en laiton** à chaud :

1. On place l'insert sur son trou, du bon côté.
2. On le pousse avec le fer à souder, monté sur un support vertical : le laiton chauffe
   et fait fondre le plastique autour de lui.
3. On descend doucement et bien droit, jusqu'à ce que l'insert affleure la surface.
4. On laisse refroidir sans toucher : le plastique se resolidifie dans les stries de
   l'insert et le bloque.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><video src="{{ '/assets/videos/14-boitier-inserts.mp4' | relative_url }}" controls muted playsinline style="width:100%;border-radius:4px;"></video><figcaption style="font-size:0.85em;opacity:0.8;">Pose d'un insert au fer, sur le support vertical</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/boitier-fond-inserts.jpg' | relative_url }}" alt="Le capot vu de l'intérieur, avec ses inserts posés" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">Le capot vu de l'intérieur, avec ses inserts posés</figcaption></figure>
</div>

{: .warning }
> L'insert et la panne sont brûlants : on ne touche l'insert qu'une fois refroidi, et on
> repose le fer sur son support dès qu'on a fini.

## Monter la carte

1. On met la carte dans le fond, l'USB-C face à son ouverture pour pouvoir brancher le
   câble une fois le boîtier fermé.
2. On vérifie que l'écran est bien enfoncé dans son connecteur.
3. On pose le capot : l'écran doit tomber pile dans sa fenêtre, le joystick et les
   boutons dans leurs trous.
4. On visse le capot dans les inserts, sans forcer.
5. On rebranche l'USB et on relance le Pong pour vérifier que tout marche encore,
   boîtier fermé.

<div style="display:flex;flex-wrap:wrap;gap:12px;margin:1rem 0;">
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/boitier-carte-montee.jpg' | relative_url }}" alt="La carte dans le fond du boîtier, écran monté, avant de fermer" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">La carte dans le fond du boîtier, écran monté, avant de fermer</figcaption></figure>
<figure style="flex:1 1 240px;max-width:360px;margin:0;"><img src="{{ '/assets/images/pong-ecran-titre.jpg' | relative_url }}" alt="La console fermée, sur l'écran titre du Pong" style="width:100%;border-radius:4px;"><figcaption style="font-size:0.85em;opacity:0.8;">La console fermée, sur l'écran titre du Pong</figcaption></figure>
</div>

## Bilan

| Vérification | Attendu | État |
|---|---|---|
| Inserts | Droits, affleurants, ne tournent pas quand on visse | ✅ |
| Écran | Centré dans sa fenêtre | ✅ |
| Joystick et boutons | Ne frottent pas contre le capot | ✅ |
| USB-C | Accessible boîtier fermé | ✅ |
| Fonctionnement | Le Pong marche boîtier fermé | ✅ |

La console est maintenant complète. Le code du Pong est décrit sur la page
[Firmware](../conception/firmware.md), et ses tests sur la page
[Tests et résultats](../tests.md).
