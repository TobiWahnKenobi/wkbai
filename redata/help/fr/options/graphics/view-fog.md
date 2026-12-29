---
title: Vue et brouillard
order: 10
translation-of: be9c88d402b3
---

# Vue et brouillard <!-- #view-and-fog -->

Jusqu'où vous voyez, la brume au loin et la largeur de la vue de la caméra. Les distances sont en unités du jeu (une case de la carte mesure 5 unités).

La [qualité graphique](quality.md) règle la distance d'affichage et le brouillard ; vous pouvez ensuite les changer ici sans perdre le niveau.

![Graphismes > Vue et brouillard](shot:options-view)

## Distance d'affichage : toute la carte <!-- #view-distance-whole-map -->

Activé : tout ce qui se trouve sur la carte est dessiné, si loin que ce soit. Désactivé (par défaut) : c'est la distance d'affichage ci-dessous qui compte.

- **Coût :** avec la caméra très haut au-dessus d'une grande carte, il y a bien plus à dessiner. En général peu de chose sur les ordinateurs d'aujourd'hui.

## Distance d'affichage <!-- #view-distance -->

Jusqu'à quelle distance de la caméra le paysage et tout ce qui s'y trouve sont dessinés : de 100 à 50 000, 350 par défaut (comme dans l'original). Le brouillard de distance s'étend avec elle, si bien que le bord lointain s'estompe au lieu de s'arrêter net. Grisé quand « Distance d'affichage : toute la carte » est activé.

- **Coût :** plus elle va loin, plus il y a à dessiner ; ne se remarque que lorsque la caméra est très haut.

## Sans brouillard <!-- #fog-off -->

Activé : aucun brouillard de distance ; le paysage reste net jusqu'à la distance d'affichage, et la pluie, la neige et la brume ne rapprochent pas la vue non plus ([Brume météorologique](shadows-light.md#weather-haze-air-fog)). Désactivé par défaut et avec toutes les qualités ; même sans ce réglage, Ultra n'a pas de brouillard de distance sur la carte, seulement la brume du temps qu'il fait.

## Distances de brouillard perso <!-- #own-fog-distances -->

Activé : le brouillard se sert des deux distances ci-dessous au lieu de suivre la distance d'affichage. Désactivé par défaut. Grisé quand « Sans brouillard » est activé.

## Brouillard : début <!-- #fog-near -->

Avec « Distances de brouillard perso » : où le brouillard commence, de 1 à 50 000. Par défaut 166.

## Brouillard : fin (opaque) <!-- #fog-far-opaque -->

Avec « Distances de brouillard perso » : où le brouillard a tout caché, de 1 à 50 000. Par défaut 332. Restez en deçà de la distance d'affichage, sinon le paysage s'arrête avant le brouillard.

## Début du brouillard (part de la fin) <!-- #fog-start-of-fog-end -->

Sans « Distances de brouillard perso » : où le brouillard commence, en part de la distance où il finit : de 0 à 0,99, 0,5 par défaut (à mi-chemin). Des valeurs plus petites donnent une brume longue et douce ; des valeurs plus grandes, une courte bande vers la fin. Dans une partie où [le jour et la nuit ou les saisons](../../ui/frontend/skirmish/weather.md) sont activés dans le salon, la [brume météorologique](shadows-light.md#weather-haze-air-fog) prend la place de ce brouillard : le brouillard de distance n'est alors qu'une courte bande avant la fin de la vue, et ce réglage est sans effet et grisé.

## Couleur de brouillard perso <!-- #own-fog-colour -->

Activé : le brouillard a la couleur réglée ci-dessous au lieu de celle de la carte. Désactivé par défaut.

## Couleur du brouillard : rouge <!-- #fog-colour-red -->

Avec « Couleur de brouillard perso » : la part de rouge dans la couleur du brouillard, de 0 à 1. Par défaut 0,62.

## Couleur du brouillard : vert <!-- #fog-colour-green -->

Avec « Couleur de brouillard perso » : la part de vert, de 0 à 1. Par défaut 0,77.

## Couleur du brouillard : bleu <!-- #fog-colour-blue -->

Avec « Couleur de brouillard perso » : la part de bleu, de 0 à 1. Par défaut 0,90. Un échantillon après ce curseur montre la couleur que donnent les trois ensemble.

## Brouillard de bordure <!-- #map-edge-fog -->

Activé (par défaut) : les terres hors de la zone jouable s'estompent dans le brouillard avant la fin du maillage de la carte, si bien que vous ne voyez jamais le vide à son bord. Avec [Étendre la carte](terrain-grass.md#extend-map) activé, le pays dessiné s'étend plus loin au-delà de la carte.

## Début du brouillard de bordure <!-- #edge-fog-starts -->

Avec « Brouillard de bordure » : où le brouillard commence, mesuré à travers la bande qui va du bord de la zone jouable (0) à la fin du maillage de la carte (1). De -1 à 0,95, -0,25 par défaut : un peu à l'intérieur de la zone jouable.

## Brouillard de bordure opaque à <!-- #edge-fog-opaque-at -->

Avec « Brouillard de bordure » : où il cache tout, sur la même échelle, de 0 à 0,95. Par défaut 0,5, à mi-chemin vers l'extérieur.

## Angle de vue <!-- #field-of-view -->

La largeur de vue de la caméra, mesurée de haut en bas, en degrés : de 20 à 100, 52 par défaut. Les petites valeurs font l'effet d'un téléobjectif, les grandes montrent davantage de ce qui vous entoure.

> wkbai : l'original a une distance d'affichage et un brouillard fixes. Tous ces paramètres sont propres à wkbai ; les valeurs par défaut et la qualité Original donnent ceux de l'original.
