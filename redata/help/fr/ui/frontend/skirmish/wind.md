---
title: Onglet « Vent et marées »
order: 35
translation-of: b91387bd8501
---

# Vent et marées <!-- #wind--tides -->

Propre à wkbai : un vent qui souffle sur toute la carte, et le flux et le reflux de la mer, les mêmes pour tous les joueurs. La moitié gauche de l'onglet règle le vent et les marées ; la moitié droite énumère ce que le vent fait dans la partie.

![L'onglet Vent et marées, le vent étant activé](shot:frontend-skirmish-wind)

## Vent <!-- #wind -->

Activé au départ. Le vent a une direction et une force, qui changent toutes deux au fil de la partie. Les nuages, la pluie et la neige, la fumée et les flammes, les vagues de la mer, l'herbe, les bannières et les arbres bougent tous avec lui. Désactivé : tout a le même aspect qu'avant, avec une brise légère et régulière, et le vent ne change rien au jeu.

Les réglages ci-dessous apparaissent quand il est activé.

## Direction <!-- #from -->

D'où vient le vent. Un clic passe au choix suivant, en faisant le tour de la rose des vents.

- **Aléatoire (surtout d'ouest)** (au départ) : tirée au sort à chaque partie, quelque part du côté ouest de la rose des vents (du sud-sud-est au nord-nord-ouest), comme les vents d'ouest en Europe. Avec les saisons et un [climat](../../../mechanics/climate.md), chaque période de temps apporte à la place son propre vent, le plus souvent celui qui domine à la latitude de la carte (les alizés, les vents d'ouest ou les vents d'est polaires), parfois un vent de n'importe où ([vent](../../../mechanics/seasons-weather.md#wind)).
- **Nord**, **Nord-nord-est**, **Nord-est**, **Est-nord-est**, **Est** et ainsi de suite, les 16 directions de la rose jusqu'à **Nord-nord-ouest** : de ce côté pendant toute la partie. Le nord est en haut de la minicarte.

## Force <!-- #strength -->

La force du vent. Un clic passe au choix suivant.

- **Selon la météo** (au départ) : c'est le temps qu'il fait qui la fixe. Calme dans le brouillard, léger pendant une canicule, une brise par temps dégagé ou nuageux, plus vif sous la pluie, la neige fondue et les averses et pendant les sécheresses, fort sous les fortes pluies, tempétueux dans les orages, les blizzards et les tempêtes. Un climat le rend plus fort ou plus calme, et les fronts apportent des rafales. Quand le temps change, le vent se lève ou retombe en conséquence en 40 secondes environ, plus vite à l'arrivée d'une tempête. Sans les saisons, c'est le ciel choisi dans l'[onglet « Saisons et météo »](weather.md#clouds) qui la fixe.
- **Calme**, **Léger**, **Brise**, **Fort**, **Tempête :** à peu près cette force pendant toute la partie.

Dans tous les cas, il enfle et retombe un peu au fil du temps, et il a des rafales.

## Change de direction <!-- #changes-direction -->

Activé au départ. Le vent tourne lentement, jusqu'à 35 degrés de part et d'autre de sa direction, et plus vite dans les tempêtes. Désactivé : il garde sa direction toute la partie, sauf qu'avec un climat, le passage d'un front le détourne encore pendant quelques minutes.

## Effets sur le jeu <!-- #effects-on-the-game -->

Activé au départ. Désactivé : le vent n'est que visuel. Activé, voici ce qu'il fait :

- **Feux de forêt :** avec les [saisons](weather.md#seasons-and-weather), pendant une canicule ou une sécheresse, les feux se déclarent plus souvent dans la campagne quand il y a du vent. Ils se propagent plus vite et plus loin, surtout sous le vent, brûlent plus fort et moins longtemps, et gagnent plus souvent les bâtiments. Par vent fort, ils projettent des braises loin devant les flammes.
- **Refroidissement éolien :** avec les saisons, le vent rend le froid plus mordant : environ 1,5 degré de moins sous une petite brise, 5 dans une tempête. À découvert, les unités gèlent plus tôt, surtout dans un blizzard. Par forte chaleur, il les rafraîchit un peu.
- **Bateaux :** ils filent plus vite vent arrière et peinent vent debout ([navires](../../../mechanics/naval.md#sailing-and-the-wind)).

Le vent lève aussi les vagues de la mer : d'autant plus hautes et longues qu'il souffle fort et que l'étendue d'eau libre au vent est grande, basses sur un lac, absentes par temps calme, et courant dans le sens du vent. Le ressac se brise sur les rivages que frappent les vagues ; sur un rivage abrité du vent, l'eau ne fait que clapoter. Sans le vent, les vagues sont celles de l'original.

## Flux et reflux <!-- #ebb-and-tide -->

Activé au départ. La mer ouverte descend et monte deux fois par jour de jeu : le plus à la nouvelle et à la pleine lune (vive-eau), le moins aux demi-lunes (morte-eau). À marée basse, les unités traversent les estrans à gué ; l'eau qui remonte coupe la route à celles qui y sont encore ; les bateaux s'échouent. Les lacs et les rivières n'ont pas de marée, et la ligne d'eau de la carte est le plus haut niveau que la marée atteint. Cela fonctionne avec ou sans le vent. Voir [Flux et reflux](../../../mechanics/tides.md). Désactivé : la mer reste au niveau de la carte.

La façon dont les arbres et l'herbe bougent dans le vent est un réglage graphique qui ne concerne que vous : Options, Terrain et herbe, [Arbres dans le vent](help:option/windTrees) et [Herbe dans le vent](help:option/grassWind). L'[indicateur de vent](../../hud/top-bar.md#wind-gauge) montre le vent pendant la partie.

> wkbai : le jeu d'origine n'a ni vent ni marées. Sans l'un ni l'autre, la partie se joue comme avant. La campagne n'a aucun des deux.
