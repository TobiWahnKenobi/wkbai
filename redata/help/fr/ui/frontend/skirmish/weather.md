---
title: Onglet « Saisons et météo »
order: 30
translation-of: 80b6e5be6239
---

# Onglet « Saisons et météo » <!-- #seasons--weather-tab -->

Propre à wkbai : un jour qui passe, des saisons qui changent et une météo qui compte. Tout est désactivé au départ : tant que vous n'activez rien, une partie se joue comme dans l'original. La moitié gauche règle le jour et les saisons, la moitié droite la météo de chaque saison.

![L'onglet « Saisons et météo », les deux étant activés](shot:frontend-skirmish-weather)

## Jour et nuit <!-- #day-and-night -->

Activé : le soleil traverse le ciel et les ombres le suivent ; la nuit, il fait noir. La nuit, le champ de vision et le brouillard de guerre se resserrent, sauf près des bâtiments éclairés et des feux. Les réglages ci-dessous apparaissent quand cette option est activée.

## Jour (min) <!-- #day-min -->

La durée d'un jour complet avec sa nuit, en minutes de jeu : de 2 à 240, 20 au départ.

## Heure de départ <!-- #start-hour -->

L'heure à laquelle la partie commence, de 0 à 23 ; au départ, 8 heures du matin. L'horloge attend que la carte soit chargée sur l'écran de tous les joueurs : un long chargement ne coûte donc pas la matinée.

## Lune <!-- #moon -->

La phase de la lune, dont dépendent la clarté des nuits, la distance à laquelle les unités y voient ([la vue la nuit](../../../mechanics/day-night.md#night-sight)) et la netteté des ombres au clair de lune. **Naturelle** (au départ) commence avec la lune telle qu'elle était en l'an 1000, au premier jour de la saison de départ, et la laisse croître et décroître jour après jour ; les huit autres choix (de Nouvelle lune à Dernier croissant) gardent une même phase toute la partie. Un clic passe au suivant.

## Saisons et météo <!-- #seasons-and-weather -->

Activé : l'année passe par le printemps, l'été, l'automne et l'hiver, avec leurs températures et leur temps : pluie, tempêtes, brouillard, neige, canicules et sécheresses. La météo a des effets sur le jeu :

- À découvert, les unités souffrent du froid (marcher dans la neige est pire) et peuvent mourir de soif par forte chaleur. Elles sont à l'abri dans leurs villages et manoirs ou dans ceux de leurs alliés.
- Le brouillard, la pluie et la neige raccourcissent la vue de tous, de jour comme de nuit.
- Le sol détrempé ou enneigé ralentit les unités.
- La foudre frappe les unités et met le feu aux bâtiments. La pluie éteint les bâtiments en feu, et la neige sur un toit freine l'incendie.
- Les rivières montent au printemps et gèlent en hiver au-dessous de zéro ; les crues endommagent les bâtiments et noient les unités en eau profonde.

Voir [saisons et météo](help:mechanic/seasons-weather) pour les règles. Le vent a son propre onglet ([Vent et marées](wind.md)).

## Saison (min) <!-- #season-min -->

La durée de chaque saison, en minutes : 600 au plus, 30 au départ. Avec le jour et la nuit, une saison dure au moins un jour.

## Première saison <!-- #first-season -->

La saison dans laquelle la partie commence : **Printemps** (au départ), **Été**, **Automne** ou **Hiver**.

## Température <!-- #temperature -->

L'échelle dans laquelle les températures s'affichent pendant la partie : **Celsius** (au départ), **Fahrenheit** ou **Kelvin**.

## Changements <!-- #weather-changes -->

À quel rythme le temps change :

- **Fréquent :** un nouveau temps toutes les 1 à 4 minutes.
- **Normal :** toutes les 3 à 10 minutes.
- **Rare :** toutes les 8 à 20 minutes.
- **Aléatoire** (au départ) : chaque temps dure de 10 à 35 % d'une saison, entre 45 secondes et 10 minutes.
- **Personnalisé :** vous fixez la plus courte et la plus longue durée entre deux changements, **Min. (min)** et **Max. (min)**, de 1 à 120 minutes chacune (3 et 10 au départ). La plus courte ne peut pas dépasser la plus longue. Ce choix permet aussi de décider quels temps peuvent survenir (voir plus bas).

Avec un [climat](#climate) autre que Classique, c'est le climat qui donne le rythme ([à quelle vitesse le temps change](../../../mechanics/climate.md#how-fast-the-weather-changes)) et ce réglage le module : **Fréquent** rend chaque période 0,4 fois aussi longue, **Rare** deux fois plus longue, **Normal** et **Aléatoire** gardent le rythme du climat. **Personnalisé** garde ses propres minutes.

## Temps possibles <!-- #weather-that-may-come -->

Avec Personnalisé seulement : un interrupteur pour chacun des dix temps (Ciel dégagé, Nuageux, Pluie, Forte pluie, Orage, Brouillard, Neige, Blizzard, Canicule, Sécheresse). Les temps propres aux climats en dépendent : Averses de Pluie, Neige fondue de Neige, Tempête d'Orage. Les saisons décident toujours du moment : la neige en hiver seulement, les canicules en été seulement, et ainsi de suite. Une saison où aucun des temps choisis n'est possible reste dégagée, et l'onglet dit laquelle.

## Nuages <!-- #clouds -->

Sans les saisons : les nuages du ciel, qui restent tels que vous les avez choisis toute la partie. **Selon la couverture nuageuse** (au départ) montre des nuages de beau temps sur la part du ciel qu'indique **Nébulosité** ; les autres choix montrent le ciel d'un temps donné (Ciel dégagé, Nuageux, Pluie, etc.). Ce n'est que l'aspect du ciel ; la pluie, la neige et leurs effets ne viennent qu'avec les saisons.

## Nébulosité <!-- #cover -->

Quand Nuages est réglé sur Selon la couverture nuageuse : la part du ciel couverte, de 0 à 100 %, 45 % au départ.

## Climat <!-- #climate -->

Avec les saisons. Le climat que suivent les saisons : leur durée, leurs températures et leur temps ([le climat de la carte](../../../mechanics/climate.md)). Un clic passe au choix suivant.

- **Celui de la carte** (au départ) : le climat que la carte indique ou, pour une carte d'origine ou un dossier de carte de wkbai sans climat, celui que l'on déduit de sa latitude et de ses cases ; toute autre carte sans climat utilise Classique.
- **D'après la latitude et la carte :** déduit de la latitude et des cases de la carte, sur n'importe quelle carte.
- **Classique (celui du jeu) :** quatre saisons régulières et la météo décrite dans cette page.
- **Océanique tempéré**, **Continental**, **Méditerranéen**, **Steppe**, **Désert chaud**, **Oasis fluviale (crue annuelle)**, **Mousson (saison sèche, saison humide)**, **Forêt tropicale humide**, **Subarctique**, **Subarctique maritime :** ce climat-là, sur n'importe quelle carte.

## Latitude <!-- #latitude -->

Avec les saisons. À quelle distance de l'équateur, au nord ou au sud, se trouve la carte ; cela détermine la course du soleil, la longueur des jours et, si le climat est déduit, le climat. **Celle de la carte** (au départ) : la latitude propre à la carte ([Soleil et latitude](../../editor/latitude.md)). **−** et **+** en fixent une, de 75 S à 75 N, par pas de 1 degré, ou de 10 avec Maj ; au-dessous de 75 S, on revient à celle de la carte.

## La météo de chaque saison <!-- #each-seasons-weather -->

Avec les saisons, un bouton par saison : la rigueur de son temps.

- **Doux :** des saisons plus clémentes, peu de tempêtes.
- **Normal.**
- **Rude :** des hivers plus froids, des étés plus chauds, davantage de tempêtes, de crues et de sécheresses.
- **Aléatoire** (au départ) : tiré au sort chaque année.

Sous chaque saison, l'onglet énumère ce qu'elle apporte : l'hiver, neige, blizzards et gel ; le printemps, pluie, tempêtes et montée des rivières ; l'été, canicules, sécheresses et orages ; l'automne, pluie, fortes pluies et brouillard. Avec un climat, les saisons apportent à la place le temps de ce climat.

## Les Paysans dorment la nuit <!-- #peasants-sleep-at-night -->

Avec le jour et la nuit ; activé au départ. Le soir, les paysans rentrent dans leurs maisons, villages, manoirs et châteaux, et ils ressortent le matin. Un ennemi près d'un bâtiment réveille ceux qui y dorment, mais personne ne travaille avant l'aube ([les paysans la nuit](../../../mechanics/peasant-lodging.md#woken-by-the-enemy)).

## Fermiers au chaud l'hiver <!-- #farmers-winter-indoors -->

Avec les saisons ; activé au départ. Les fermiers passent l'hiver à l'intérieur, quand rien ne pousse.

## Courant des rivières <!-- #river-currents -->

Avec les saisons ; activé au départ. L'eau en mouvement emporte vers l'aval les unités qui s'y trouvent et, là où elle est profonde ou rapide, les blesse. Elles nagent jusqu'à la rive. La pluie et les crues accélèrent l'eau. Voir [eau, courants et nage](help:mechanic/river-currents).

## Types de brouillard <!-- #kinds-of-fog -->

À côté du réglage « Saisons et météo », avec les saisons activées ; désactivé au départ. Désactivé : il n'y a qu'un seul brouillard, celui de la météo, toujours aussi dense et le même sur toute la carte. Activé : ce brouillard va de la brume légère au brouillard épais, et trois autres s'y ajoutent, qui ne couvrent que certains endroits : le brouillard matinal dans les vallées, la brume de mer sur les côtes et les nuages sur les sommets des collines. Ils raccourcissent la vue là où ils se trouvent. Le brouillard matinal demande aussi que le jour et la nuit soient activés. Les trois viennent même quand « Brouillard » est désactivé sous [Temps possibles](#weather-that-may-come), qui ne concerne que le brouillard de la météo. En multijoueur, le choix de l'hôte vaut pour tous. Voir [les types de brouillard](../../../mechanics/seasons-weather.md#the-kinds-of-fog).

## Mode triche <!-- #cheat-mode -->

En escarmouche seulement, jamais en multijoueur ; désactivé au départ. Activé : **F9** ouvre pendant la partie un panneau qui permet de choisir à volonté l'heure du jour, la saison et la météo. Active aussi les autres [touches de triche](help:key/serverWindow).

> wkbai : rien de tout cela n'existe dans le jeu d'origine, où la lumière et le temps ne changent jamais. Si tout est désactivé ici, wkbai se joue comme l'original.
