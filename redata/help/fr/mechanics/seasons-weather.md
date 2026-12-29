---
title: Saisons et météo
order: 140
translation-of: 531e121ee4e1
---

# Saisons et météo <!-- #seasons-and-weather -->

> **wkbai.** Les saisons, la température et la météo sont propres à wkbai ; le jeu d'origine n'a rien de tel. Elles sont désactivées tant que l'onglet *Saisons et météo* du salon ne les active pas ([l'onglet météo](../ui/frontend/skirmish/weather.md)). Sans elles, une partie se joue exactement comme l'original. La campagne n'en a jamais. Les durées, les températures et le temps des saisons ci-dessous sont ceux du climat **Classique** ; le [climat](climate.md) d'une carte les modifie.

## L'année <!-- #the-year -->

- **Durée d'une saison :** réglée dans le salon (30 minutes par défaut). Avec le jour et la nuit activés aussi, une saison dure au moins un jour.
- **Saison de départ :** printemps, été, automne ou hiver.
- **Rigueur par saison :** doux, normal, rude, ou aléatoire (tirée au sort chaque année ; par défaut).
- **La température** suit la saison (en Classique : environ 12 °C au milieu du printemps, 24 °C en été, 11 °C en automne, −3 °C en hiver), varie au cours de la journée et subit l'influence du temps. La rigueur l'accentue : un hiver rude tourne en moyenne autour de −9 °C, la canicule d'un été rude atteint 40 °C. L'interface l'affiche en °C, °F ou K, selon votre choix.

## Le temps <!-- #weather -->

Chaque saison a son propre mélange (en Classique ; un [climat](climate.md) a le sien) : au printemps, ciel dégagé, nuages et pluie à parts égales, avec quelques orages et du brouillard ; en été, surtout du ciel dégagé, avec des orages, des canicules et des sécheresses ; en automne, des nuages, de la pluie et du brouillard, souvent de la forte pluie ; en hiver, surtout de la neige, avec des nuages, du brouillard et quelques blizzards. Les saisons rudes amènent plus souvent le gros temps (forte pluie, orages, blizzards, canicules, sécheresses et tempêtes), les saisons douces moins souvent.

- **Pluie ou neige :** cela dépend de la température : neige en dessous d'environ 0,5 °C, pluie au-dessus de 2,5 °C, neige fondue entre les deux. Avec un climat, le temps lui-même tourne avec la température, même au milieu d'une période : pluie au-dessus d'environ 2 °C, **Neige fondue** entre 0 et 2 °C, **Neige** à 0 °C et en dessous ; la forte pluie tourne de même à la neige fondue ou au blizzard, et les averses tombent sous forme de neige sous 0 °C. Ce qui tombe se maintient encore sur un demi-degré : la pluie n'hésite donc pas sans cesse entre neige fondue et pluie.
- **À quelle fréquence il change** (*Changements de temps* dans le salon) : fréquents (1 à 4 minutes), normal (3 à 10), rares (8 à 20), aléatoire (une part de la saison ; par défaut) ou personnalisé, avec vos propres durées et les types de temps autorisés. Une saison dont aucun type n'est autorisé reste dégagée. Un climat a son propre rythme : le subarctique maritime change toutes les minutes ou toutes les deux minutes, un désert garde longtemps le même temps ([à quelle vitesse le temps change](climate.md#how-fast-the-weather-changes)), et le temps passe par fronts : ciel dégagé, nuages, pluie, averses, puis de nouveau ciel dégagé ([le temps par fronts](climate.md#weather-in-fronts)).
- **Le sol** réagit : il se mouille sous la pluie et sèche au soleil et à la chaleur ; la neige tient sous 1 °C et fond au-dessus ; l'eau gèle sous 0 °C ; les arbres suivent les saisons, les feuillus nus en hiver et les sapins sous la neige ; les rivières et les lacs montent avec la pluie (jusqu'à 1,5 m sous une forte pluie) et baissent par la chaleur et la sécheresse.

Les [climats](climate.md#showers-sleet-and-gales) ont trois temps de plus, que la barre du haut appelle **Averses**, **Neige fondue** et **Tempête**. Classique ne les a jamais.

- **Averses** (entrecoupées d'éclaircies) : une averse arrive toutes les minutes ou toutes les deux minutes, avec entre elles du soleil et un ciel morcelé. Elle mouille le sol et éteint les feux tant qu'il pleut, et fait moins monter les rivières que la pluie (environ 0,3 m contre 0,5 m). Le vent est frais et souffle par à-coups (environ 8 m/s).
- **Neige fondue :** pluie et neige mêlées, autour de 0 °C. La moitié tombe en pluie et mouille le sol, l'autre en neige, qui tient sous 1 °C. Les unités ressentent davantage le froid, comme dans la neige et sur un sol mouillé. Elle fait monter les rivières autant que les averses ; le vent est une bise mordante (environ 7 m/s).
- **Tempête :** un coup de vent sans pluie, sous des nuages déchirés qui filent : environ 19 m/s, le vent le plus fort de tous (celui d'un blizzard est de 17). Ni pluie ni éclairs, mais un [refroidissement dû au vent](#wind) mordant ; les bateaux filent devant elle et la mer est grosse. Elle compte comme gros temps : les saisons rudes l'amènent plus souvent.

## Effets sur le jeu <!-- #effects-on-play -->

- **Marche pénible.** Un sol mouillé ou enneigé ralentit tout le monde, à pied comme à cheval, jusqu'à 0,55 de la vitesse dans la neige profonde. Les bateaux ne sont pas ralentis.
- **Froid.** En dessous d'environ 2 °C (ressenti plus froid dans un blizzard, dans la neige, sur un sol mouillé ou dans le [vent](#wind)), les unités se refroidissent, plus vite en marchant. Une fois transies, elles perdent des points de vie : lentement à −8 °C, plus vite s'il fait plus froid (environ deux minutes jusqu'à la mort à −12 °C).
- **Chaleur.** Au-dessus de 30 °C (33 °C pendant une sécheresse), les unités souffrent de la même façon et perdent des points de vie au-dessus d'environ 34 °C.
- **L'abri** contre le froid et la chaleur : à moins de 45 m d'un manoir, d'un donjon, d'un château, d'un palais ou d'un village terminé, à vous ou à un allié, ou à l'intérieur d'un bâtiment. Les charrettes, les engins de siège, les bateaux et les élémentaires ne sentent pas le temps.
- **Le champ de vision** se réduit dans le brouillard, la pluie et la neige, de jour comme de nuit ([ci-dessous](#sight-in-bad-weather)).

### Voir par mauvais temps <!-- #sight-in-bad-weather -->

Le mauvais temps réduit les champs de vision de tous les joueurs, ceux de l'IA compris, et avec eux la partie éclairée du brouillard de guerre. De jour, une fois le temps pleinement installé, une unité voit à peu près cette part de sa distance habituelle :

| Temps | Vision de jour |
|---|---|
| Ciel dégagé, nuages, canicule, sécheresse, tempête | entière |
| Pluie, averse | 0,9 |
| Orage, neige fondue | 0,8 |
| Forte pluie, neige | 0,75 |
| Brouillard | 0,6 (de 0,85 à 0,25 avec les [types de brouillard](#the-kinds-of-fog)) |
| Blizzard | 0,5 |

- **La nuit,** l'obscurité s'y ajoute, jusqu'à 0,3 au minimum, ou 0,25 dans un brouillard avec les [types de brouillard](#the-kinds-of-fog) activés ([vision de nuit](day-night.md#night-sight)).
- **Près des bâtiments et des feux,** rien n'est perdu : ce qui se trouve à moins de 20 m d'un bâtiment terminé, ou à moins de 40 m d'un bâtiment en feu, est vu à pleine distance.
- **La portée de tir** ne change pas, mais un archer ne tire que sur ce qu'il voit.

### Le brouillard <!-- #fog -->

- **La vision** tombe à environ 0,6 de jour (tableau ci-dessus). C'est son effet principal : une armée peut s'approcher bien davantage avant d'être vue.
- **Le vent** retombe presque, à environ 1 m/s, quand le salon le laisse suivre le temps : les bateaux n'en tirent ni grande aide ni grande gêne, et il ne refroidit presque pas.
- **Les feux de forêt** s'étendent à peu près moitié moins vite dans l'air humide, et plus lentement encore sans vent. Le brouillard ne les éteint pas.
- **Température :** environ 1 °C de moins dans les saisons classiques, et moins d'écart entre le jour et la nuit.
- **Il ne ralentit,** ne blesse et ne gèle personne. (Le brouillard glacial de l'évêque, si : [Déchaîner le Fimbulvetr](../commands/inflict-fimblewinter.md).)
- **Sa formation :** il s'épaissit et se dissipe en une demi-minute environ, et sa densité est toujours la même (sauf si les [types de brouillard](#the-kinds-of-fog) sont activés dans le salon). Il est le plus épais dans les creux et s'éclaircit avec la hauteur. Il est surtout fréquent en automne et en hiver et, avec un climat, au bord de la mer, en forêt et en montagne.

### Les types de brouillard <!-- #the-kinds-of-fog -->

Le réglage [Types de brouillard](../ui/frontend/skirmish/weather.md#kinds-of-fog) du salon, désactivé au départ, fait varier le temps de brouillard et ajoute trois brouillards qui ne couvrent que certains endroits :

- **Le temps de brouillard** donne chaque fois un brouillard différent : de la brume, qui laisse de jour environ 0,85 du champ de vision d'une unité, au brouillard dense, qui n'en laisse que 0,25. Celui d'automne est le plus dense, celui d'été le plus léger, et un climat a le sien. Il vient moins souvent que sans ce réglage, puisque les autres brouillards s'y ajoutent.
- **La brume du matin** s'installe dans les vallées, dans les creux et près de l'eau après une nuit calme, dégagée ou nuageuse. Elle se forme à partir de trois heures environ avant le lever du soleil, est la plus épaisse à son lever et a disparu trois heures après environ. C'est en automne qu'elle est la plus fréquente. Il lui faut le jour et la nuit activés.
- **La brume de mer** arrive sur la côte avec un vent léger venu du large, jusqu'à 350 m environ dans les terres, surtout au printemps et en été. Le soleil de midi l'éclaircit et la repousse vers le rivage ; un vent fort ou la pluie y met fin.
- **Les nuages sur les collines** coiffent les sommets d'une carte qui en a de hauts, par temps de pluie, de neige ou d'humidité. Plus la pluie est forte, plus ils descendent.

**La vision** est plus courte pour une unité prise dans un tel brouillard, et vers tout ce qui s'y trouve : de jour, elle tombe à 0,6 ou 0,65 dans un brouillard de force moyenne, à 0,4 dans un brouillard fort et à 0,25 dans le plus épais ; c'est aussi le minimum quand la nuit, la pluie et la neige s'y ajoutent. C'est le plus épais des deux qui compte : le brouillard autour de l'unité qui regarde ou celui autour de l'unité regardée. Un banc qui se trouve seulement entre elles ne change rien. Un éclaireur sur une colline dégagée voit donc loin en terrain découvert, mais pas au fond d'une vallée embrumée ; une armée dans le brouillard est vue tard et voit elle-même peu. Ce qui se trouve près des bâtiments terminés et des feux est vu à pleine distance, comme la nuit. La vision de l'IA est réduite de la même façon.

Ces trois brouillards ne changent rien d'autre que la vision : le vent, la température et les feux de forêt dépendent du temps qu'il fait. La [ligne météo](../ui/hud/top-bar.md#weather-line) les nomme, par exemple « Ciel dégagé, brouillard matinal », quand ils se trouvent quelque part sur la carte, et pas seulement là où vous regardez.

Le [brouillard de distance](../options/graphics/view-fog.md) et la [brume météorologique](../options/graphics/shadows-light.md#weather-haze-air-fog) des options graphiques sont seulement dessinés : ils ne changent rien à ce que voit une unité.

### Les champs en hiver <!-- #fields-in-winter -->

- **Les champs sont en jachère.** Les fermiers travaillent, mais ne rapportent rien de tout l'hiver.
- **Le ravitaillement** par fermier est réduit : à la moitié pendant un hiver doux, à un quart pendant un hiver normal, à rien pendant un hiver rude ([ravitaillement](population-and-food.md#the-food-support)). Votre armée puise alors dans vos réserves.
- **Les fermiers peuvent hiverner à l'intérieur** et donnent alors un petit bonus au bois et à l'or ([les paysans la nuit et en hiver](peasant-lodging.md#winter)).

### Les orages <!-- #thunderstorms -->

La foudre tombe toutes les 5 à 20 secondes (moins souvent par saison douce, plus souvent par saison rude). Elle s'abat n'importe où sur la carte, au-dessus de la pleine mer un tiers plus souvent que sur terre. Ce qui se trouve assez près l'attire : un arbre, une maison ou une tour, un pan de mur ou une unité, d'autant plus loin qu'il est haut ; une tour l'attire donc de plus loin qu'un homme, et un bois plus qu'un arbre isolé ; sinon, elle frappe le sol ou la mer. Un bâtiment frappé perd 6 % de sa solidité et prend feu ; une unité frappée perd 400 points de vie, et celles qui sont à moins de 12 m sont blessées ; un arbre frappé est carbonisé et met le feu au sol à son pied, un feu qui s'étend comme n'importe quel autre ([feux de forêt](#wildfires)) ; sous la pluie de l'orage, il s'éteint plus tôt et s'étend peu. Cette pluie combat ensuite l'incendie ([ci-dessous](#rain-and-snow-on-burning-buildings)).

Chaque impact se voit comme un éclair en zigzag qui descend de la base du nuage d'orage jusqu'au point touché. La plupart se ramifient, avec quelques branches plus fines qui s'étirent vers le bas et dans l'air ; un sur quatre descend en un seul trait. Un éclair scintille d'une à trois décharges dans le même canal. Sa lueur d'un blanc bleuté éclaire le pays, les bâtiments, la brume, la pluie et l'eau, bien plus la nuit que le jour, et le nuage s'illumine de l'intérieur, jusque dans sa tour. Entre les impacts, les nuages d'orage alentour s'illuminent de l'intérieur sans éclair visible, toutes les 3 à 11 secondes ; environ un tiers de ces lueurs est suivi d'un grondement lointain. Elles ne sont là que pour l'œil et l'oreille et ne frappent rien. Le tonnerre suit à la vitesse du son ([Ambiance](../options/ambience.md#thunder)).

### Les inondations <!-- #floods -->

Une forte pluie fait monter les rivières et les lacs. Les terres basses près de l'eau (à moins de 50 m et à moins de 4 m au-dessus) peuvent être inondées :
- les bâtiments pris dans la crue perdent lentement de la solidité, d'autant plus que l'eau est profonde (jusqu'à 2 m) ;
- les unités dans plus de 1 m d'eau de crue se noient et perdent 5 % de leurs points de vie par seconde.

Avec le [courant des rivières](water-and-currents.md) activé, la crue emporte aussi les unités et les blesse dans une eau moins profonde.

Sur les cartes livrées avec le jeu, les villes sont au-dessus des crues ; celles-ci comptent surtout sur les rivages et sur les cartes personnalisées. Un [climat](climate.md#snowmelt-and-forests) y ajoute la fonte des neiges au printemps, la crue annuelle de l'oasis fluviale et des forêts qui atténuent les crues.

### La glace <!-- #ice -->

Par fort gel, les rivières et les lacs gèlent. Une fois la glace épaisse, les unités terrestres peuvent traverser à pied une eau de n'importe quelle profondeur, et les bateaux sont pris. Au dégel, quiconque se trouve encore au-dessus d'une eau profonde passe au travers et se noie vite.

### Briser la glace <!-- #breaking-the-ice -->

> **wkbai.** Activé par défaut dans une escarmouche avec les saisons ; le salon n'a pas de réglage pour cela.

Les tirs d'artillerie qui tombent sur la glace, ou qui touchent une unité debout dessus, y percent un trou. Son rayon, du milieu au bord : 5,5 m pour le boulet d'un [trébuchet](../units/trebuchet.md) (environ 11 m de large), 4 m pour celui d'une [bombarde](../units/bombard.md), 3,5 m pour celui d'un [mangonneau](../units/mangonel.md) (de même que pour celui d'une caraque), 2,5 m pour la fusée d'un [lance-fusées](../units/rocket-launcher.md). Les flèches, les balles, les javelots et les boules de feu ne brisent rien, pas plus qu'un tir qui touche à plus de 4 m au-dessus de la glace (une unité sur une tour).

- **La chute :** toute unité au-dessus d'une eau profonde dans le trou (plus de 1,5 m) y tombe et perd aussitôt un dixième de sa santé, puis 6 % par seconde tant qu'elle reste dans l'eau glacée (les morts-vivants 12 %). Les machines de guerre perdent 25 % par seconde et coulent. Dans l'eau peu profonde d'un trou, les unités pataugent simplement.
- **S'en sortir à la nage :** une unité qui sait nager gagne, à la moitié de sa vitesse, la glace ou la rive la plus proche où elle peut se tenir. Celles qui ne savent pas nager se noient sur place, et les créatures géantes ne peuvent pas en sortir. Les membres d'une formation sont blessés mais restent avec elle. L'Archange et Abaddon marchent sur le fond sans dommage.
- **Noyées :** une unité qui meurt dans le trou compte comme tuée par le tireur, si leurs joueurs sont ennemis, et comme noyée dans les statistiques.
- **Les trous sur la carte :** les marcheurs les contournent, et un bateau dans un trou peut se déplacer librement.
- **Le regel :** tant qu'il gèle, un trou se referme par les bords, d'autant plus vite que le gel est fort : celui d'une bombarde en une minute et demie environ à -10 °C, en 13 minutes environ à -1 °C. Au-dessus de 0 °C, il reste ouvert ; quand la glace fond, ses trous disparaissent avec elle. Un tir dans un trou en train de regeler brise de nouveau la jeune glace.
- **L'aspect** est celui d'une glace brisée : le bord suit les plaques de glace, celles qui l'entourent sont enfoncées et inclinées avec des fissures ouvertes entre elles, et des glaçons dérivent dans l'eau sombre ([qualité de la glace](../options/graphics/sky-weather.md#ice-quality)). Une fois le trou refermé, sa jeune glace reste un moment plus sombre et plus mince. Les sauvegardes gardent les trous.

### Les feux de forêt <!-- #wildfires -->

Pendant une canicule ou une sécheresse, des feux peuvent prendre sur une terre sèche, à partir de bâtiments en feu et de la chute de flèches enflammées, de feu grégeois et de tirs de trébuchets incendiaires. Le feu gagne l'herbe, les champs et le sol des forêts, pas la roche, le sable, la neige, les routes ni l'eau. Les unités à moins de 4,5 m des flammes perdent 4 % de leurs points de vie par seconde ; les bâtiments voisins peuvent prendre feu. Les arbres brûlés restent carbonisés ; leur bois est toujours là. Par tous les temps, un arbre frappé par la [foudre](#thunderstorms) déclenche lui aussi un feu et brûle aussitôt.

Le feu ne saute d'arbre en arbre que vers ceux qui n'ont pas encore brûlé, pendant la première minute environ de l'embrasement d'un arbre, et pas sous la pluie. Des arbres pris ensemble s'embrasent l'un après l'autre, en 6 secondes environ. Le sol sous un arbre en feu reste dangereux pendant 80 secondes environ, moins sous la pluie, même quand l'herbe autour est déjà consumée. Un bois brûlé ne brûle pas une seconde fois : il arrête donc le feu suivant comme un coupe-feu. Jusqu'à 100 parcelles de sol brûlent en même temps. Les flammes sont basses sur l'herbe rase et hautes sous les arbres. Elles laissent le sol noirci ; la trace s'efface en 15 minutes environ, et la neige la cache.

Dans le [vent](#wind), les feux de forêt sont pires : ils se déclarent plus souvent, s'étendent plus vite et plus loin, surtout sous le vent, brûlent plus fort et moins longtemps, et mettent plus souvent le feu aux bâtiments. Par vent fort, ils projettent des braises devant eux.

### Pluie et neige sur les bâtiments en feu <!-- #rain-and-snow-on-burning-buildings -->

- **La pluie éteint les bâtiments en feu.** Sous la pluie, l'incendie s'éteint de lui-même : un bâtiment entièrement en flammes est éteint après 2,5 minutes de pluie environ, ou une minute environ de forte pluie. La pluie d'un orage se situe entre les deux. Les flammes diminuent à mesure que le feu meurt.
- **La neige sur un toit freine un incendie.** Un bâtiment au toit entièrement enneigé brûle au plus moitié moins fort et prend moins souvent feu au contact de ses voisins (pour une maison, environ 1 fois sur 20 au lieu de 1 sur 5). Le feu fait fondre la neige de son propre toit, et la neige qui tombe le recouvre de nouveau.

## Le vent <!-- #wind -->

Avec le réglage [Vent](../ui/frontend/skirmish/wind.md) du salon activé (il l'est au départ), un vent souffle sur la carte, le même pour tous les joueurs. Il fonctionne avec ou sans les saisons, mais la plupart de ses effets en ont besoin.

- **Sa direction** se règle dans le salon, ou est tirée au hasard, le plus souvent de l'ouest. Elle varie lentement, jusqu'à 35 degrés de part et d'autre, plus vite pendant les orages et les tempêtes, sauf si le salon la garde fixe.
- **Sa force** suit le temps, ou est fixée dans le salon. Environ : brouillard 1 m/s, canicule 3, ciel dégagé 3,5, neige 5, nuages 5,5, pluie 7, neige fondue 7, sécheresse 7,5, averses 8, forte pluie 10, orage 14, blizzard 17, tempête 19. Elle monte et descend lentement autour de cette valeur, et le vent souffle par rafales.
- **Avec un climat** ([le climat de la carte](climate.md)), le vent dominant vient d'où le veut la latitude : du nord-est jusqu'à 25° N (les alizés), de l'ouest-sud-ouest entre 35° et 63° N (les vents d'ouest) et de l'est-nord-est au-delà de 73° N (les vents d'est polaires), en tournant progressivement entre ces zones. Au sud de l'équateur : du sud-est, de l'ouest-nord-ouest et de l'est-sud-est. La saison des pluies de la mousson souffle du sud-ouest (du nord-ouest au sud de l'équateur). Avec la direction aléatoire du salon, chaque période de temps amène son propre vent : le plus souvent le vent dominant, de temps à autre un vent de n'importe où et, dans certains climats, un second favori (les vents d'est de la Grande-Bretagne et de l'Islande). La pluie vient surtout avec le vent dominant ; les périodes dégagées, brumeuses et chaudes viennent plus souvent d'ailleurs. Un vent se maintient souvent pendant la période suivante tant que le temps reste humide ou sec. Un vent venu du côté opposé apporte son air : le vent d'est d'un hiver océanique est de quelques degrés plus froid que son vent d'ouest. Une direction choisie dans le salon est conservée, mais le passage d'un front la fait tout de même tourner un moment (ci-dessous).
- **Plus ou moins venteux :** avec un climat et une force qui suit le temps, le climat renforce ou calme le vent : de 0,6 fois dans la forêt tropicale à 1,8 fois dans un hiver subarctique maritime, et jusqu'à un quart de plus au bord de la mer ([le tableau](climate.md#how-fast-the-weather-changes)).
- **Les fronts** le font tourner ([le temps par fronts](climate.md#weather-in-fronts)). Quand la pluie se dissipe derrière un front froid, le vent tourne de 30 à 60 degrés (dans le sens des aiguilles d'une montre au nord, dans l'autre au sud) et souffle jusqu'à moitié plus fort en bourrasques. Quand la pluie arrive à l'avant d'un front chaud, il tourne de 20 à 40 degrés dans l'autre sens et fraîchit un peu, plus régulièrement. Un orage le fait tourner jusqu'à 30 degrés d'un côté ou de l'autre avec de violentes rafales ; une tempête le fait tourner de 15 à 35 degrés dans le premier sens. Il revient à sa direction en quatre minutes environ, et les rafales retombent en deux environ.
- **Les feux de forêt** s'étendent avec lui (ci-dessus).
- **Refroidissement dû au vent :** le vent rend le froid plus mordant, d'environ 1,5 °C à 5 m/s, 3 °C à 11 m/s et presque 5 °C à 17 m/s. Les unités à découvert gèlent plus tôt, surtout dans un blizzard. Par forte chaleur, il les rafraîchit un peu. Les généraux IA le ressentent de même.
- **Les bateaux** vont plus vite vent arrière et plus lentement contre le vent, même sans les saisons ([navires](naval.md#sailing-and-the-wind)).
- **L'aspect :** les nuages, la pluie et la neige, la fumée et les flammes, les vagues de la mer, les bannières, les arbres et l'herbe bougent tous avec lui. Les vagues grandissent avec la force du vent et l'étendue d'eau libre d'où il vient (celles d'un lac restent petites), s'allongent par vent fort et courent dans le sens où il souffle ; elles se forment en quelques secondes, et la mer d'une tempête se calme lentement. Le ressac se brise sur les rivages qu'elles atteignent. L'[indicateur de vent](../ui/hud/top-bar.md#wind-gauge) le montre.

Avec **Effets sur le jeu** désactivé dans le salon, le vent est seulement visible. Les marées se trouvent dans le même onglet : [Flux et reflux](tides.md).


### Les morts-vivants <!-- #the-undead -->

La légion des morts-vivants et la horde hurlante ne sentent ni le froid ni la chaleur, mais la boue les freine bien plus que les vivants (jusqu'à un quart de leur vitesse), et l'eau les noie deux fois plus vite.

![Une ville par un hiver rude : de la neige sur les toits, des champs en jachère, la rivière gelée](shot:mech-weather-winter)

![La pluie sur une rivière en crue, la barre du haut avec la température et la météo](shot:mech-weather-flood)

> **wkbai.** Les généraux IA connaissent le temps : ils s'abritent du froid, gardent de la nourriture pour l'hiver, envoient des paysans éteindre les incendies dus à la foudre, et retirent leurs unités des inondations et de la glace qui fond.
