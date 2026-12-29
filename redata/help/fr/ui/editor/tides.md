---
title: Marées
order: 87
translation-of: 78214bfd01bc
---

# Marées <!-- #tides -->

La section **Marées** règle de combien la mer ouverte descend à marée basse sur votre carte, dans les parties où l'option [Flux et reflux](../frontend/skirmish/wind.md#ebb-and-tide) du salon est activée. Elle s'affiche dans tous les modes de l'[éditeur de cartes](index.md), sous [Climat](climate.md) ; cliquez sur son titre pour l'ouvrir.

Le niveau de l'eau sur la carte est la pleine mer de vive-eau : la marée ne fait que l'abaisser à partir de là, de tout le marnage en vive-eau et de 37 % de celui-ci en morte-eau ([Flux et reflux](../../mechanics/tides.md)). Les lacs et les rivières n'ont pas de marée.

## Le marnage <!-- #the-range -->

- **Marnage automatique** (activé au départ) : le jeu déduit le marnage de la carte : 1,5 m sur une côte ouverte, moins dans une mer presque fermée par les terres, plus sur les hauts-fonds et dans les baies (3 m au plus).
- **Marnage de vive-eau en côte ouverte :** quand le marnage automatique est désactivé, le marnage d'une côte ouverte en vive-eau, de 0 à 3 m. Les hauts-fonds et les baies en ont toujours davantage.

## Heure de la pleine mer <!-- #time-of-high-water -->

Le moment de la journée où viennent les pleines mers, en fraction de demi-journée (de 0 à 0,99). Les deux pleines mers du jour se décalent d'autant.

## Le marnage propre à chaque région <!-- #each-regions-own-range -->

Quand la carte a plus d'une région de mer ([régions de mer](water.md#sea-regions-wind)), chacune a une ligne avec sa lettre (de A à H) et son nom : cochez **marnage propre** pour lui donner le sien avec le curseur voisin. Si la case n'est pas cochée, elle prend celui de la carte.

## Aperçu de pleine et de basse mer <!-- #preview-high-and-low-water -->

- **Aperçu de pleine mer** et **Aperçu de basse mer** activent les marées dans l'éditeur, en vive-eau, et règlent l'heure sur cette pleine ou basse mer : vous voyez ainsi où l'estran se découvre et quelles eaux les bateaux perdent.
- **Sans marées** ramène la mer au niveau de la carte.

## Le rapport <!-- #the-report -->

Sous les boutons, pour chaque région de mer : son marnage de vive-eau et de morte-eau (et « (enclavée) » pour une mer fermée par les terres), et l'effet d'une basse mer de vive-eau sur la carte : combien de cases d'estran elle découvre (trop profondes pour être traversées à pleine mer, guéables à basse mer), combien de fond marin elle laisse à sec et où les bateaux n'ont plus assez d'eau. Pour une carte sans mer ouverte, il dit qu'il n'y a pas de marées.

## Enregistrement <!-- #saving -->

[L'enregistrement](saving.md#save-map) écrit les marées dans le `map.json` de la carte, sous `environment.tides` ([le format de carte de wkbai](map-format.md)), dès que vous les avez modifiées.

> wkbai : le jeu d'origine n'a pas de marées.
