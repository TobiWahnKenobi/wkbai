---
title: Le climat de la carte
order: 141
translation-of: 479e6f8bd754
---

# Le climat de la carte <!-- #the-maps-climate -->

Quand les [saisons](seasons-weather.md) sont activées, une carte peut avoir un climat : la durée de chaque saison, sa température, le temps qu'elle amène et la montée des rivières. Le climat d'une carte dépend de l'endroit où elle se trouve (sa [latitude](../ui/editor/latitude.md)) et de ce qu'elle contient. Le réglage [Climat](../ui/frontend/skirmish/weather.md#climate) du salon peut en choisir un autre, ou **Classique** : les quatre saisons égales propres au jeu (environ 12, 24, 11 et −3 °C) et leur temps, tels que décrits dans [saisons et météo](seasons-weather.md).

## Les climats <!-- #the-climates -->

| Climat | L'année (printemps / été / automne / hiver) | °C en moyenne | Temps |
|---|---|---|---|
| **Océanique tempéré** (Grande-Bretagne) | égale | 9 / 16 / 10 / 4 | pluie et brouillard toute l'année, peu d'orages, peu de neige |
| **Continental** | 20 / 30 / 20 / 30 % | 9 / 20 / 8 / −8 | hivers froids, secs et enneigés ; orages d'été ; hautes eaux au dégel de printemps |
| **Méditerranéen** | 25 / 35 / 20 / 20 % | 15 / 26 / 18 / 10 | étés secs et chauds, avec canicules et sécheresses ; hivers humides et doux, presque sans neige |
| **Steppe** | 20 / 35 / 20 / 25 % | 10 / 24 / 9 / −6 | sec ; étés chauds, hivers froids et enneigés ; rivières basses |
| **Désert chaud** | 25 / 40 / 20 / 15 % | 24 / 34 / 26 / 16 | ciel dégagé, canicules et sécheresses ; orages rares et violents ; jusqu'à 48 °C |
| **Oasis fluviale** | comme le désert | comme le désert | comme le désert, avec en plus la [crue annuelle](#the-annual-flood) du fleuve |
| **Mousson** | une saison sèche (60 %) et une saison des pluies (40 %) | 27 / 28 | saison sèche dégagée et chaude ; saison des pluies avec forte pluie et orages jour après jour |
| **Forêt tropicale humide** | une saison plus sèche (35 %) et une saison des pluies (65 %) | 27 / 26 | pluie, orages et brouillard toute l'année |
| **Subarctique** | 15 / 15 / 15 / 55 % | 0 / 13 / 0 / −18 | un long hiver de neige et de blizzards ; un été court et doux |
| **Subarctique maritime** (Islande, îles Féroé, côte norvégienne) | 20 / 20 / 25 / 35 % | 2 / 10,5 / 5 / 0,5 | étés frais ; hivers autour de 0 °C, où alternent pluie, neige fondue et neige ; temps nuageux, humide et venteux toute l'année, avec plus de tempêtes que partout ailleurs ; le temps change toutes les minutes ou toutes les deux minutes |

**Montagnes :** sur une carte au relief marqué, tout climat sauf la mousson et la forêt tropicale devient aussi un climat de montagne : l'hiver est plus long, il fait 2 °C de moins, la neige et le brouillard sont plus fréquents, et la fonte des neiges gonfle davantage les rivières au printemps.

Plus la carte est haute au-dessus de la mer, plus elle est froide (0,65 °C par 100 m) ; plus elle a de mer, plus ses saisons sont douces, plus il y a de brouillard et plus le temps est venteux et changeant ; les forêts amènent un peu plus de pluie et de brouillard ; le sable et le désert moins de pluie. Le subarctique maritime tient déjà compte de la mer dans ses chiffres : elle ne le rend ni plus doux ni plus changeant.

**La mer au vent** compte aussi : l'air qui arrive sur une carte a traversé la terre ou la mer du côté d'où vient le [vent](seasons-weather.md#wind) dominant. Pour une carte, la part de mer retenue est la plus grande de ces deux valeurs : la part totale de pleine mer et 60 % de la mer de ce côté (plus une case est près de ce bord, plus elle compte). De la mer le long du bord au vent compte bien plus que la même mer du côté sous le vent.

**Un courant chaud** au large (comme le Gulf Stream), qu'une carte peut indiquer dans son `map.json` ([le format des cartes](../ui/editor/map-format.md)) : la carte compte comme une côte (au moins 25 % de mer) dans le calcul de son climat, ses saisons sont plus douces, comme avec plus de mer, et au-delà de 40° nord ou sud son printemps, son automne et son hiver sont plus chauds, de 1, 1,5 et 3 °C à partir de 60°.

## Averses, neige fondue et tempêtes <!-- #showers-sleet-and-gales -->

Tous les climats sauf Classique ont trois temps bien à eux :

- **Averses :** des averses entrecoupées d'éclaircies. Une partie de la pluie de chaque climat tombe en averses (30 à 50 %), le plus souvent après la pluie, quand le temps s'éclaircit.
- **Neige fondue :** pluie et neige mêlées, autour de 0 °C.
- **Tempête :** un coup de vent sans pluie, le plus fréquent en automne et en hiver dans les climats subarctique maritime et océanique, rare en été.

Leurs effets sur le jeu sont décrits dans [saisons et météo](seasons-weather.md#weather).

## À quelle vitesse le temps change <!-- #how-fast-the-weather-changes -->

Avec un climat, une période de temps dure autant qu'en Classique (10 à 35 % d'une saison, entre 45 secondes et 10 minutes), multiplié par le rythme du climat pour la saison, mais au moins 20 secondes et au plus 30 minutes. Une carte qui a beaucoup de mer change jusqu'à un quart plus vite. Le réglage [Changements](../ui/frontend/skirmish/weather.md#weather-changes) du salon s'y ajoute.

| Climat | Rythme (printemps / été / automne / hiver) | Vent (printemps / été / automne / hiver) | Fronts |
|---|---|---|---|
| **Océanique tempéré** | 0,5 / 0,6 / 0,5 / 0,45 | 1,2 / 1 / 1,25 / 1,4 | forts |
| **Continental** | 0,9 / 1 / 1 / 2,2 | 1 / 0,85 / 0,95 / 1 | moyens |
| **Méditerranéen** | 0,9 / 1,8 / 0,8 / 0,7 | 1 / 0,9 / 0,95 / 1,1 | moyens |
| **Steppe** | 1 / 1,6 / 1,2 / 2 | 1,2 / 1 / 1,1 / 1,2 | faibles |
| **Désert chaud** | 2,2 / 2,8 / 2,2 / 2 | 1 / 1 / 0,9 / 0,9 | faibles |
| **Oasis fluviale** | comme le désert | 0,8 | faibles |
| **Mousson** | saison sèche 1,6, saison des pluies 1,2 | saison sèche 0,8, saison des pluies 1,2 | faibles |
| **Forêt tropicale humide** | saison plus sèche 0,7, saison des pluies 0,6 | 0,6 | faibles |
| **Subarctique** | 0,8 / 0,8 / 0,8 / 1,6 | 1 / 0,9 / 1,1 / 1,1 | moyens |
| **Subarctique maritime** | 0,3 / 0,35 / 0,3 / 0,25 | 1,5 / 1,25 / 1,6 / 1,8 | les plus forts |

- **Un rythme** inférieur à 1 donne des périodes plus courtes : le temps change plus souvent ; au-dessus de 1, elles sont plus longues et plus stables (le soleil d'un désert, le gel d'un hiver continental).
- **Vent :** la force du vent donnée par le temps est multipliée par cette valeur ([vent](seasons-weather.md#wind)) ; la mer ajoute jusqu'à un quart.
- **Fronts :** à quel point le temps suit le passage de fronts (ci-dessous).

## Le temps par fronts <!-- #weather-in-fronts -->

Avec un climat, le temps à venir découle du temps présent. Les temps proches les uns des autres se suivent le plus souvent : les nuages précèdent et suivent presque tout, la pluie, la forte pluie et les averses s'enchaînent, une canicule cède la place à un orage ou à une sécheresse ; le brouillard tourne rarement à la tempête. Sur l'ensemble d'une saison, chaque temps revient tout de même aussi souvent que le climat le prévoit.

De plus, le temps passe par **fronts** : ciel dégagé, nuages qui arrivent, pluie, averses, puis de nouveau ciel dégagé, plus souvent que dans l'ordre inverse. Une canicule éclate en orage, puis le ciel se dégage. La force avec laquelle le temps suit cet ordre dépend du climat (tableau ci-dessus) : maximale dans le subarctique maritime et au bord de l'océan, faible dans les déserts et sous les tropiques. Au passage d'un front, le [vent](seasons-weather.md#wind) tourne et souffle en rafales. La pluie et la neige s'annoncent dans le ciel quelques minutes à l'avance ([avant la pluie](../options/graphics/sky-weather.md#clouds)).

## La saison sèche et la saison des pluies <!-- #the-dry-and-the-wet-season -->

La mousson et la forêt tropicale humide n'ont ni printemps ni hiver : leur année se partage entre une **saison sèche** et une **saison des pluies**, et la [ligne météo](../ui/hud/top-bar.md#weather-line) les nomme ainsi.

## Comment la carte fixe son climat <!-- #how-the-map-sets-its-climate -->

Le `map.json` d'une carte peut nommer son climat ([le format des cartes](../ui/editor/map-format.md)), ou laisser le jeu le calculer (**D'après la latitude et la carte**) :

- **La latitude** donne la base : forêt tropicale près de l'équateur, puis mousson, désert, méditerranéen (ou steppe à l'intérieur des terres), océanique (ou continental à l'intérieur des terres), et au-delà de 58° nord ou sud : océanique sur une côte sans neige jusqu'à 64°, subarctique maritime sur une côte plus au nord ou un peu enneigée, et subarctique à l'intérieur des terres ou sous beaucoup de neige.
- **Les cases** départagent : beaucoup de sable ou de désert donne un désert, beaucoup de neige un climat continental, une terre sèche loin de la mer une steppe, et une terre sèche où un fleuve arrive d'au-delà du bord de la carte une oasis fluviale. Dans le Grand Nord, une carte compte comme côte si elle a au moins 20 % de mer, en comptant la mer au vent (ci-dessus) ; un courant chaud suffit toujours.

La [section Climat de l'éditeur de cartes](../ui/editor/climate.md) montre ce que la carte indique et pourquoi.

## La crue annuelle <!-- #the-annual-flood -->

Dans une oasis fluviale, le fleuve monte chaque année depuis l'amont, jusqu'à 2,5 m entre la fin de l'été et l'automne, quel que soit le temps sur la carte, puis redescend. Il recouvre les terres basses de ses rives comme le fait une crue de pluie ([inondations](seasons-weather.md#floods)). Les terres agricoles qu'il a recouvertes rapportent **25 % de plus** pendant un an. Les généraux IA construisent hors des terres inondables.

## Fonte des neiges et forêts <!-- #snowmelt-and-forests -->

- **Fonte des neiges :** après un hiver enneigé, les rivières montent au printemps, d'autant plus haut qu'il a neigé (surtout dans les climats continental, subarctique et de montagne).
- **Les forêts retiennent la pluie :** sur une carte bien boisée, les crues montent moins haut et plus lentement, jusqu'à moitié moins.

## Les cartes d'origine <!-- #the-original-maps -->

Les cartes d'origine ont des latitudes propres à wkbai : les provinces de la campagne de 37° N (Samnos) à 52° N (Angland), d'après leur place sur la carte de campagne, les cartes multijoueurs de 35° N (Bataille d'Abbasid) à 62° N (Pic enneigé), d'après leur nom et leur aspect. Quand le réglage Climat du salon est sur **Celui de la carte**, elles jouent le climat calculé d'après cette latitude et leurs cases (la plupart sont océaniques tempérées ou méditerranéennes). Les dossiers de carte propres à wkbai sans climat dans leur `map.json` (issus de l'éditeur de cartes ou des outils de création) sont calculés de la même façon d'après leur latitude et leurs cases. Les autres cartes sans climat, et les parties sauvegardées avant l'arrivée des climats, gardent les saisons classiques.

> wkbai : le jeu d'origine n'a ni saisons ni climat. Choisissez **Classique** dans le salon pour retrouver les saisons telles qu'elles étaient avant l'arrivée des climats.
