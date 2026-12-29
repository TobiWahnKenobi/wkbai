---
title: Climat
order: 86
translation-of: 1c3dbbbc16d1
---

# Climat <!-- #climate -->

La section **Climat** règle le [climat](../../mechanics/climate.md) de la carte : la durée, la température et la météo des saisons, et la montée des rivières, dans les parties où les saisons sont activées. Elle s'affiche dans tous les modes de l'[éditeur de cartes](index.md), sous [Soleil et latitude](latitude.md) ; cliquez sur son titre pour l'ouvrir. On peut choisir un autre climat pour une partie dans le salon ([Climat](../frontend/skirmish/weather.md#climate)).

## Classe <!-- #class -->

- **D'après la latitude et la carte :** le jeu déduit le climat de la latitude et des cases de la carte chaque fois qu'elle est jouée ; il suit donc vos modifications.
- **Classique (les saisons du jeu) :** quatre saisons égales d'environ 12, 24, 11 et −3 °C et la météo du jeu, comme dans le jeu d'origine. La carte enregistrée reste Classique.
- **Un des dix climats** (d'Océanique tempéré à Subarctique, et Subarctique maritime) : ce climat, quoi que dise la carte.

**D'après la carte** nomme le climat que donnent la latitude et les cases, et dit pourquoi : par exemple « D'après la carte : Méditerranéen (38,0 N : 31 % de mer, 4 % de forêt, 6 % de désert, 0 % de neige, relief de 45 m) », avec « , montagne » après le climat sur une carte au relief élevé et « un fleuve venu d'ailleurs » quand il en arrive un par le bord.

## Mesurer à nouveau <!-- #measure-again -->

Mesure à nouveau les cases de la carte (la mer, l'eau, la forêt, le sable et la neige, la hauteur et les pentes, un fleuve venant du bord) après vos modifications, et met à jour ce que dit la carte.

## L'année <!-- #the-year -->

Une barre représente l'année : la part de chaque saison et sa température moyenne. La mousson et la forêt tropicale humide montrent une saison sèche et une saison des pluies.

## Le graphique <!-- #the-chart -->

L'année sous forme de graphique : en **orange** la température moyenne, en **bleu** l'humidité de chaque saison, et en **cyan** la [crue annuelle](../../mechanics/climate.md#the-annual-flood) si le climat en a une. Les lignes marquent les solstices d'été et d'hiver.

## Crues, fonte des neiges et forêt <!-- #floods-snowmelt-and-forest -->

Sous le graphique, ce que le climat fait à l'eau :

- **La crue annuelle** (oasis fluviale) : de combien le fleuve monte chaque année depuis l'amont, et le fait que les terres agricoles inondées produisent 25 % de plus pendant un an.
- **La fonte des neiges :** l'ampleur des hautes eaux qu'un hiver neigeux provoque au printemps.
- **La forêt** retient la pluie : de combien les crues sont moins hautes et plus lentes.

## Enregistrement <!-- #saving -->

[L'enregistrement](saving.md#save-map) écrit le climat dans le `map.json` de la carte, sous `environment.climate` ([le format de carte de wkbai](map-format.md)) : Classique devient `classic`, **D'après la latitude et la carte** devient `auto`. Un dossier de carte sans cette clé se joue aussi comme `auto`.

Pour une carte d'origine, l'éditeur prend la latitude dans la table de wkbai ([les cartes d'origine](../../mechanics/climate.md#the-original-maps)).

> wkbai : le jeu d'origine n'a pas de climat.
