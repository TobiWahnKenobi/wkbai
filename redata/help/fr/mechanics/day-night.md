---
title: Le jour et la nuit
order: 130
translation-of: 9f27cdafb18e
---

# Le jour et la nuit <!-- #day-and-night -->

> **wkbai.** Le jour et la nuit sont propres à wkbai. Dans le jeu d'origine, il est toujours midi. Ils sont désactivés tant que l'onglet *Saisons et météo* du salon ne les active pas ([l'onglet météo](../ui/frontend/skirmish/weather.md)), et la campagne n'en a jamais.

![Un jour et une nuit : le champ de vision et la journée des paysans](../../img/mechanics/day-night.svg)

## L'horloge <!-- #the-clock -->

- **Durée du jour :** un jour et une nuit complets durent de 2 à 240 minutes de temps de jeu (20 par défaut).
- **Heure de départ :** de 0 à 23 (8 heures du matin par défaut). L'horloge est arrêtée jusqu'à ce que la carte soit entièrement chargée sur votre écran, quel que soit le temps qu'il faut : une nouvelle partie commence donc à son heure de départ, au jour 1 ; une pause demandée pendant le chargement est conservée. Une sauvegarde chargée reprend à l'heure où elle s'était arrêtée.
- **Le soleil** se lève à l'est et se couche à l'ouest, à la hauteur qu'il a à la latitude de la carte : la sienne propre ([soleil et latitude](../ui/editor/latitude.md)), celle du tableau de wkbai pour une carte d'origine ([les cartes d'origine](climate.md#the-original-maps)), sinon 47° nord ; le salon peut en fixer une autre ([Latitude](../ui/frontend/skirmish/weather.md#latitude)). Sans saisons, il suit la course de l'équinoxe (12 heures de jour). Avec les saisons, une journée d'été est plus longue (environ 16 heures sur 24) et une journée d'hiver plus courte (environ 8) : avec un jour de 20 minutes, cela fait environ 13 et 7 minutes de lumière.
- **Les ombres** suivent le soleil toute la journée. À la nuit tombée, des fenêtres éclairées luisent dans les maisons proches de la caméra.
- L'interface affiche l'heure ([la barre du haut](../ui/hud/top-bar.md)).

## La vision de nuit <!-- #night-sight -->

La nuit, les unités voient moins loin, sauf si l'endroit qu'elles regardent est éclairé. La règle est la même pour tous les joueurs, IA comprise.

- **Loin de toute lumière,** un champ de vision se réduit au crépuscule et s'élargit de nouveau à l'aube. De combien, cela dépend de [la lune](#the-moon) : jusqu'à **0,40** de sa valeur de jour par une nuit sans clair de lune, et jusqu'à **0,70** sous une pleine lune haute dans un ciel dégagé.
- **Les nuages** cachent la lune : avec une pleine lune, il est d'environ 0,55 par une nuit nuageuse, et moins sous un ciel couvert.
- **Le brouillard, la pluie et la neige** le réduisent encore, de nuit comme de jour ([voir par mauvais temps](seasons-weather.md#sight-in-bad-weather)), de même que le brouillard matinal, la brume de mer et les nuages sur les collines là où ils se trouvent, quand les [types de brouillard](seasons-weather.md#the-kinds-of-fog) sont activés dans le salon. Il ne descend jamais sous 0,3, ou sous 0,25 dans un brouillard avec les types de brouillard activés. Sans eux, une nuit de brouillard descend jusqu'à 0,3 sans lune, et à environ 0,35 avec une pleine lune.
- **La lumière :** une cible à moins de 20 m d'un bâtiment construit, ou à moins de 40 m d'un bâtiment en feu, est vue à pleine distance.
- **La portée de tir** ne diminue pas : la nuit, un archer tire aussi loin, mais seulement sur ce qu'il voit.
- Le brouillard de guerre à l'écran suit la même règle ([brouillard de guerre](fog-of-war.md)).

## La lune <!-- #the-moon -->

- **Naturelle** (par défaut) : la lune parcourt ses phases en un mois de 29,5 jours de jeu, à partir de la phase qu'elle avait le premier jour de la saison de départ.
- **Une phase fixe :** l'une des huit phases pendant toute la partie.
- **Sa lumière** éclaire le pays et étend [la vision de nuit](#night-sight) : plus son disque est éclairé et plus elle est haute, plus tout le monde voit loin. Une nouvelle lune, une lune pas encore levée ou déjà couchée et une lune derrière d'épais nuages n'apportent presque rien.

## Ce que la nuit change au jeu <!-- #what-night-does-to-play -->

- **Les paysans dorment** à l'intérieur la nuit si ce réglage est activé, et ne rapportent rien jusqu'à l'aube : voir [les paysans la nuit et en hiver](peasant-lodging.md).
- **Les raids** sont plus faciles : l'ennemi voit moins bien ce qui arrive, surtout par une nuit sans lune ou de brouillard, et les champs d'une ville endormie sont déserts.
- **L'IA** connaît la nuit : celle de wkbai peut retenir ses vagues jusqu'à l'obscurité ou les envoyer à ce moment-là.

![La même ville à midi et à minuit sous une pleine lune](shot:mech-night-town)
