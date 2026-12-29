---
title: Adversaires IA
order: 180
translation-of: 406ec47699eb
---

# Adversaires IA <!-- #ai-opponents -->

Les joueurs de l'ordinateur sont des **généraux IA** : des seigneurs qui ont chacun un nom, un portrait, une histoire et une personnalité. Vous les choisissez dans le salon, ou laissez le jeu les tirer au hasard ([le salon d'escarmouche](help:ui/frontend/skirmish)).

## Niveaux <!-- #tiers -->

Chaque général a un niveau, qui fixe surtout la taille que son armée et sa ville peuvent atteindre :

| Niveau | Limite de population |
|---|---|
| **Conscrit** | la moitié de celle du joueur humain |
| **Vétéran** | les trois quarts de celle du joueur humain |
| **Élite** | la limite entière |

## Personnalité <!-- #personality -->

La personnalité d'un général est un ensemble de valeurs, chacune de 0 à 100. L'[Éditeur de généraux IA](help:ui/frontend/generaleditor) permet de créer vos propres généraux à partir d'elles :

- **Guerre :** économie ou armée, raids ou sièges, voie préférée (païenne, Renaissance ou impériale), infanterie ou cavalerie, troupes lourdes ou légères, commandement, ferveur.
- **Diplomatie :** messages serviles, neutres ou arrogants, fréquence des messages et des offres, avidité, traîtrise, orgueil, amabilité, loquacité ([diplomatie](diplomacy.md)).

## Comment joue l'IA <!-- #how-the-ai-plays -->

L'IA de *Warrior Kings: Battles* est faite pour l'essentiel de scripts des données du jeu, l'IA « Kingmaker », que wkbai exécute telle quelle :

- elle trace des villes et des villages, met les paysans au travail et construit en suivant la voie qu'elle a choisie ;
- elle forme la meilleure unité possible pour chaque rôle et se rabat sur de moins chères quand il lui manque le bâtiment, la recherche ou les moyens ;
- elle rassemble des armées pour défendre, piller et assiéger, met des garnisons dans les tours et lève la milice quand on l'attaque ;
- elle use des pouvoirs des prêtres, des espions et de la diplomatie selon sa personnalité.

## Les choix d'IA de wkbai <!-- #wkbais-ai-choices -->

> **wkbai.** En plus des scripts d'origine, wkbai offre d'autres façons de jouer à un général IA :

| Choix | Où | Ce qui joue |
|---|---|---|
| **Les scripts Kingmaker** (par défaut) | | les scripts d'origine, avec la couche de guerre de wkbai : l'IA défend son palais, ses villes et ses paysans, lance des vagues d'assaut à la mesure de la limite de population, riposte et se replie face à plus fort qu'elle |
| **Une IA Lua** | le bouton IA de l'onglet des joueurs, pour la position IA sélectionnée ([joueurs](help:ui/frontend/skirmish/players/luaai)) | un script Lua joue ce général (*Advanced*, fourni avec wkbai, ou celui d'un mod) ; la couche de guerre est alors désactivée pour lui |
| **Ministères** | le même bouton, pour la position IA sélectionnée ; possible aussi avec une IA Lua | le général devient un gouvernement de ministères dirigé par un stratège, par-dessus les scripts ([ci-dessous](#the-ministry-ai)) |

- **IA agressive** (paramètre du salon, activé par défaut) : l'IA Kingmaker construit d'abord ses casernes et ses écuries (avec l'[IA à ministères](#the-ministry-ai), une caserne, puis des fermes avant l'écurie), garde un minimum de paysans, concentre ses attaques sur l'ennemi le plus proche et répartit les fermiers entre ses colonies. Sans ce réglage, l'IA ne suit que les scripts d'origine et se montre bien plus passive.
- **Paysans gratuits pour l'IA** (paramètre du salon, activé par défaut) : chaque IA reçoit le prix d'un paysan, 50 de nourriture, toutes les 30 secondes pendant les 20 premières minutes. Désactivez-le pour une IA qui démarre dans les mêmes conditions que vous ([paramètres](help:ui/frontend/skirmish/settings/aiFreePeasants)).
- **Météo et nuit :** les IA de wkbai s'abritent du froid, font des réserves de nourriture pour l'hiver, combattent les incendies et attendent parfois la nuit pour attaquer ([saisons et météo](seasons-weather.md)).
- **En mer :** toutes les IA se servent de navires quand la carte met de l'eau entre elles et leurs ennemis ([ci-dessous](#the-ai-at-sea)).
- **Archers insaisissables :** un soldat de l'IA abandonne une poursuite où il ne gagne pas de terrain, et les armées de l'IA laissent de côté les ennemis que leurs soldats ne peuvent pas atteindre. Vous ne pouvez donc plus les faire tourner en rond ni les coincer au bord de l'eau. Les archers d'une IA qui tirent en reculant comptent toujours comme disponibles pour défendre sa base.
- **Les joueurs qui quittent** une partie multijoueur peuvent être remplacés par un général IA ([multijoueur](multiplayer.md)).

## L'IA à ministères <!-- #the-ministry-ai -->

> **wkbai.** Se choisit pour chaque position IA avec le bouton IA de l'onglet des joueurs ([joueurs](help:ui/frontend/skirmish/players/luaai)).

Le général devient un gouvernement de ministères (économie, travail, construction, recherche, guerre, renseignement, diplomatie et, en mer, amirauté) dirigé par un stratège, par-dessus les scripts Kingmaker. Les ministères n'agissent que d'après ce que les unités et les bâtiments du général ont vu eux-mêmes.

- **Ce qu'elle voit :** vos unités tant qu'elles sont dans le champ de vision d'une de ses unités ou d'un de ses bâtiments (ceux d'un allié ne comptent pas), et vos bâtiments une fois qu'elle les a vus. Une armée qu'elle n'a pas vue ne l'inquiète pas, ses pillards et ses archers ne s'en prennent pas aux unités qui leur sont cachées, et ses espions doivent d'abord avoir trouvé votre palais. Elle sait deux choses sans avoir à regarder : la position de départ de chaque joueur, telle que le salon la montre, et ce dont [l'IA en mer](#the-ai-at-sea) se sert pour choisir ses débarquements et ses cibles, qui est le même pour toutes les IA et ne dépend pas du champ de vision.
- **Ce dont elle se souvient :** elle se rappelle vos unités après les avoir perdues de vue, mais se fie de moins en moins à une observation à mesure qu'elle vieillit : celle d'une armée en marche s'efface en une minute ou deux, celle d'un bâtiment tient de nombreuses minutes. Elle tient compte de la direction que prenait une armée : celle qui marche vers ses bâtiments l'inquiète plus que celle qui s'en éloigne. Quand elle n'a plus d'image nette d'une armée proche de sa base, elle envoie un soldat rapide jeter un nouveau coup d'œil. Elle oublie une unité qu'elle a vue mourir, celle qui n'est plus là quand elle revoit l'endroit et toute unité qu'elle n'a pas vue depuis trois minutes. Elle n'emploie des miliciens comme guetteurs que si elle n'a personne d'autre et qu'un ennemi est proche.

- **Guerre :** son ministère de la guerre confie des missions à ses généraux : raser une ville, tuer des paysans, fixer l'ennemi. Elle ne s'attaque à un palais ennemi qu'avec au moins 20 soldats disponibles ; les armées plus petites rasent d'autres bâtiments et font des raids. Elle défend d'abord ses villes et ses paysans et lève la milice quand on l'attaque, mais seulement pour compléter ses soldats. Quand des ennemis marchent sur son palais, ses défenseurs commencent par s'y rassembler (à 80 m environ), rappellent les isolés et ne ripostent qu'une fois assez forts, au lieu d'accourir un par un. Elle compte les moines et les hordes parmi ses combattants, en défense comme en attaque. Elle forme des soldats avant d'ajouter des bâtiments et poste un éclaireur en sentinelle à l'entrée de ses terres. Une armée ennemie qui débarque n'importe où sur son île lui fait grossir sa garde, et rappeler ses missions si le débarquement est plus fort que ce qu'elle a chez elle. Son empressement à rappeler ses missions (menace sur sa base, armée en approche, débarquement) dépend de sa personnalité : un général militaire tient plus longtemps, un général économe rentre plus tôt. Dans une partie à deux, l'ouverture ne dépasse pas 60 paysans tant que la garde n'est pas en place, si bien que les soldats arrivent plus tôt ; à trois joueurs ou plus, cette limite ne joue pas. La distance de l'ennemi le plus proche au départ change aussi l'ouverture : entre 400 et 600 m, dans une partie à deux sans nuit, elle s'arrête à 25 paysans au lieu de 60 ; à moins de 400 m, elle construit dès la minute 2 une [taverne](../buildings/tavern-wood.md) (et la boutique qu'elle exige) pour avoir des [mercenaires](../units/mercenary.md), qui coûtent de l'or mais pas de nourriture. **Assaut précoce sur sa base :** quand six ennemis ou plus approchent à moins de 250 m de son palais et surpassent sa défense de moitié, tous ses paysans sauf cinq prennent les armes comme miliciens et se battent jusqu'à une minute après avoir vu le dernier d'entre eux ; tant que cinq de ses soldats ou plus sont disponibles, la couche de guerre les laisse combattre au lieu de les renvoyer au travail. Le danger passé, les miliciens sans ennemi à proximité redeviennent paysans et retournent aux champs. **Aux portes du palais :** quand l'ennemi y est plus fort que tous ses soldats réunis, les paysans qui travaillent tout près s'enfuient au lieu de continuer au milieu de l'ennemi. Après un raid qui a endommagé plusieurs bâtiments, jusqu'à cinq paysans à la fois les réparent.
- **Campagnes contre le palais :** vers la minute 25, une fois qu'elle sait où se dresse un palais ennemi, elle lève contre lui une armée de campagne d'au moins 30 soldats, davantage face à une garde solide. Son général reçoit une liste : les soldats qui manquent encore, un ou deux sapeurs et deux ou trois béliers, plus un mangonneau si le général aime les sièges. Il réserve à cette seule liste une part de ce qui rentre, que rien d'autre ne peut dépenser, et achète avec elle. Pendant que l'armée se rassemble, les sapeurs construisent les béliers (ou un trébuchet, si la recherche est faite) au point de ralliement, et l'armée se met en marche avec eux quand la liste est complète, ou après 8 minutes environ. En attendant, seuls des raids et des leurres sortent pour vous occuper, et ses espions attendent son départ pour allumer leurs incendies.
- **Caractère :** l'ampleur des préparatifs avant l'assaut et le recours à la ruse dépendent de la personnalité et de l'allégeance du général. Un bâtisseur prépare une campagne plus grosse et retient les petites attaques avant la première ; un général rusé envoie un leurre quand la campagne se met en marche.
- **Économie :** avec IA agressive activé, elle trace jusqu'à dix fermes après sa première caserne, avant de construire son écurie. Plus tard, elle en ajoute dès qu'elle a 250 de bois d'avance, et un de ses paysans oisifs rejoint une de ses fermes inoccupées dans un rayon de 200 m environ avant d'aller couper du bois. Une fois son manoir devenu donjon, elle construit un [moulin à vent](../buildings/windmill.md) près d'un dépôt où livrent beaucoup de fermes et une [scierie](../buildings/sawmill.md) près d'un dépôt où livrent beaucoup de bûcherons, du côté des travailleurs pour que leur chemin du retour passe devant, et d'abord une maison des guildes si le moulin l'exige. Elle met du bois de côté pour tout cela.
- **Toutes les unités de son allégeance :** une fois ses soldats de ligne en place, elle forme aussi des unités de soutien (prêtres, moines, druides, succubes), des engins, des monstres et des espions. Elle ne forme pas plus d'unités de soutien que son plan n'en demande : un joueur IA impérial garde 2 ou 3 moines par monastère, pas des dizaines. Ses sapeurs construisent des lance-fusées et des trébuchets. Ses unités se servent de leurs pouvoirs : Posséder, Profaner, les malédictions et les tempêtes, les invocations, Faire exploser. Les unités de soutien et les espions accompagnent ses attaques contre les palais et les villes, les engins en tête. Elle construit les bâtiments et mène les recherches qu'exigent ces unités plus tôt que dans son plan habituel : elle les aligne donc plus vite et, dans les parties à quatre, elle est plus forte. Ses unités de soutien restent derrière la ligne de combat et reculent quand un soldat approche, ses engins tirent d'abord sur les tours et les forts, et ses espions travaillent seuls : ils repèrent les casernes, puis mettent le feu aux bâtiments les moins gardés.
- **Le dernier niveau :** elle met de côté nourriture, bois et or pour le prochain bâtiment de son plan et pour les plus hautes recherches (Légion des morts-vivants, Invoquer Abaddon, Invoquer l'Archange, Croisade, Bombarde, Poudre à canon, Fusées de guerre), extrait plus d'or pendant qu'elle économise, et construit l'observatoire et l'arcanum qu'exige la Légion des morts-vivants. Dans les longues parties, elle sort donc plus tôt ses unités les plus fortes.
- **Raids :** ses pillards visent d'abord les moines ennemis, puisqu'ils soignent les blessés, puis les paysans. Ses archers reculent devant les soldats qui approchent trop avant de tirer de nouveau.
- **Hiver :** avec les saisons et des fermiers qui hivernent à l'intérieur, elle calcule tard en automne combien de fermiers il lui faut pour garder 1,5 fois la nourriture qu'elle consomme, et envoie les autres couper du bois jusqu'au printemps ([les paysans en hiver](peasant-lodging.md#winter)).
- **Ses colonies :** elle réserve l'or nécessaire au manoir d'une colonie ou à son château, et en extrait à cette fin ([l'IA en mer](#the-ai-at-sea)).
- **Attaques de nuit :** quand les paysans rentrent pour la nuit (les siens, donc aussi ceux de ses ennemis), elle n'envoie pas de raids contre eux, mais attaque plus tôt et avec une avance moindre.
- **Construction :** elle tient ses chantiers à environ 275 m d'un palais ennemi et ne trace pas de village sur des terres que ses paysans ne peuvent pas atteindre à pied.
- **Diplomatie :** elle a de la mémoire. Ce qu'elle perd à cause d'un joueur laisse une rancune (deux fois plus profonde si elle lui faisait confiance), et un tribut laisse de la gratitude ; les deux s'estompent en quelques minutes. Une rancune profonde mène à la guerre et attire ses attaques ; la confiance amène des offres de paix et des alliances, et elle accepte les offres d'un joueur en qui elle a assez confiance. Un général traître peut rompre une alliance avec quelqu'un dont il se méfie ([diplomatie](diplomacy.md)).

## L'IA en mer <!-- #the-ai-at-sea -->

> **wkbai.** L'IA d'origine ne se sert jamais de navires.

Toutes les IA (les scripts Kingmaker, l'IA agressive, une IA Lua et l'IA à ministères) lisent la carte. Là où l'eau les sépare de leurs ennemis et où la mer est le chemin le plus court, ou le seul, elles construisent un [port](../buildings/dock-wood.md), forment des [cogues](../units/cog.md) et des navires de guerre, font traverser leurs armées, les débarquent sur un rivage sûr, les regroupent et attaquent. Leurs navires de guerre combattent les navires ennemis, s'en prennent aux ports ennemis et tirent sur la côte.

- **Colonies :** une IA peut coloniser d'autres îles pour leurs ressources. Soit elle y construit son propre manoir, là où elle en a le droit et où l'île a de quoi le rembourser, soit elle ouvre une ligne de ravitaillement par mer : la charrette du village de l'île jusqu'à un port, une cogue jusqu'au port d'attache, une charrette jusqu'au manoir ([lignes de ravitaillement](../commands/set-up-oversea-supply-route.md)).
- **Colons en mer :** ils montent à bord d'une cogue arrêtée près d'eux, et la cogue serre la côte pour ceux qui attendent encore ; si elle ne le peut pas, ils marchent jusqu'au rivage près d'elle. Des navires de guerre escortent la cogue des colons et, après une perte de colons près d'une île, plus aucun n'y retourne sans deux navires de guerre.
- **Un château plus tôt :** quand une île mérite un manoir mais que l'IA n'a pas encore le droit d'en construire un, elle élève le bâtiment qui donne accès au donjon, puis celui qui donne accès au château, dans la mesure où les règles du jeu le permettent ; celui du château attend qu'il y ait assez d'or.
- **Les sauvegardes** gardent les navires, les traversées et les colonies de toutes les IA (et les missions en mer de l'IA à ministères) : une partie chargée les reprend.
- **Cartes d'îles :** « Trois îles » et « Quatre îles » n'acceptent toujours pas de généraux IA dans le salon, comme dans l'original.

![La liste des joueurs du salon avec trois généraux IA de niveaux différents](shot:mech-ai-lobby)
