# Fichiers du projet

Ce dossier contient toutes les **sources** du projet. Ce qui s'affiche sur le site
(images, vidéos) va dans `docs/assets/` ; les fichiers KiCad sont recopiés
automatiquement sur le site à chaque publication.

| Dossier | Contenu |
|---|---|
| [`ecad/`](ecad/) | Conception électronique : projets KiCad de la carte (rev A et rev B) |
| [`firmware/`](firmware/) | Code embarqué : programmes de test des modules et de la carte soudée, le Pong, puis le Snake (PlatformIO) |

**Noms de fichiers :** pas d'espaces ni d'accents (`support-moteur.step`, pas
`Support Moteur.step`), ils cassent les liens du site.
