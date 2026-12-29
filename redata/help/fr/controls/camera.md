---
title: Caméra
order: 20
translation-of: 4ba5dce521a4
---

# Caméra <!-- #camera -->

## Défilement <!-- #scrolling -->

- **Touches fléchées** ou **W A S D :** déplacent la caméra vers l'avant, l'arrière, la gauche et la droite, au-dessus du sol, dans la direction où elle regarde.
- **Maj** maintenue : trois fois plus vite (option [Accélération avec Maj](help:option/shiftScrollFactor)).
- **Le bord de la fenêtre :** si [Défiler au bord de la fenêtre](help:option/edgeScroll) est activé, la souris au bord fait défiler aussi.
- **Vitesse de déplacement** ([option](help:option/scrollSpeed)) règle la vitesse des deux.

## Rotation <!-- #turning -->

Maintenez le **bouton central** de la souris (ou **Pavé num. 0**) et bougez la souris :

- vers la gauche et la droite, la caméra tourne sur elle-même ;
- vers le haut et le bas, elle s'incline, de la vue en plein vers le bas à celle en plein vers le haut (pas avec la caméra fixe).

Sa vitesse est réglée par **Vitesse de rotation de la caméra** ([option](help:option/cameraRotationSpeed)).

## Hauteur et zoom <!-- #height-and-zoom -->

- **Molette :** monter et descendre, 2 mètres par cran.
- **Maj** maintenue en tournant la molette : trois fois plus par cran (la même [Accélération avec Maj](help:option/shiftScrollFactor) que pour le défilement).
- **Vitesse de la molette (zoom)** ([option](help:option/wheelSpeed)) règle la distance par cran, avec ou sans Maj.
- **Bouton latéral maintenu** et souris déplacée vers le haut ou le bas : monter et descendre en continu.

## La caméra fixe <!-- #the-fixed-camera -->

Avec **Caméra fixe** ([option](help:option/fixedCamera), désactivée au départ), la caméra se comporte comme la vue par défaut de l'original :

- la molette **zoome** (par pas plus grands avec Maj, et selon sa propre option de vitesse) entre près (12 m au-dessus du sol, regard incliné de 35° vers le bas) et loin (110 m, 62° vers le bas) ;
- elle garde sa hauteur au-dessus des collines et des vallées en défilant, sans à-coups ;
- le bouton central la fait seulement tourner, jamais s'incliner.

Sans cette option, la caméra est libre : n'importe quelle hauteur, n'importe quel angle.

## Aller d'un bond à un endroit <!-- #jumping -->

| Touche ou clic | La caméra va à |
|---|---|
| **Espace** | La sélection. Appuyez encore pour l'unité sélectionnée suivante (une formation compte pour une seule étape, à son centre). |
| **Clic sur la minicarte** | Ce point (en glissant, ou d'un coup avec [Déplacement direct de la caméra](help:option/cameraSnapping)) |
| Une **touche de groupe deux fois** (1 ... 0 en moins de 0,4 s) | Le milieu de ce groupe |
| Une [touche de sélection](selection.md#selection-keys) (V, I, B, ...) | L'unité ou le bâtiment qu'elle a choisi |
| **Origine** | Le lieu de la dernière alerte ; encore, celui de la précédente (jusqu'à quatre) |
| Une entrée de la **chronologie** (F7), du **journal de l'enregistrement** ou de la barre de lecture | Le lieu de cet événement |

Chaque bond conserve la hauteur et l'angle de la caméra et la place de façon que l'endroit soit au milieu de la vue.

## Limites <!-- #limits -->

- La caméra reste au-dessus de la carte jouable.
- Elle ne descend jamais à moins de **3 m** au-dessus du sol sous elle ([Hauteur minimale au-dessus du sol](help:option/minHeight)) et ne monte jamais à plus de **1000 m** ([Hauteur maximale de la caméra](help:option/maxHeight)).
- La distance à laquelle vous voyez se règle dans les options graphiques (distance d'affichage).
