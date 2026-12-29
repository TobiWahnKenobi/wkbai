---
title: Le format de carte de wkbai
order: 95
translation-of: 86a650713c5f
---

# Le format de carte de wkbai <!-- #wkbais-map-format -->

wkbai conserve les cartes qu'il crée dans un format à lui : un **dossier de carte**, `<name>.wkbai`, qui réunit la carte, son niveau et son eau. L'[éditeur de cartes](index.md) enregistre dans un tel dossier, et wkbai joue aussi bien les cartes du jeu d'origine que les dossiers de carte. Cette page s'adresse aux créateurs de cartes ; pour jouer une carte, il vous suffit de la trouver en [escarmouche](../frontend/skirmish/settings.md#the-map-list).

## Pourquoi un dossier <!-- #why-a-folder -->

- **Une seule chose à partager.** La carte, son niveau et le tracé de ses eaux voyagent ensemble.
- **Vos retouches à la main restent séparées.** Le dossier garde ce qu'un créateur a modifié à la main dans des couches à part, au-dessus de ce dont la carte a été tirée. Quand la carte est reconstruite à partir de sa source (par un outil, ou après une importation), vos coups de pinceau sur le relief, vos cases peintes et vos objets déplacés restent.
- **Plus d'anciennes limites.** Autant de lacs que l'on veut, des hauteurs plus fines, une vitesse pour chaque rivière et des falaises qui coupent tout droit en travers de la diagonale de la grille ([plus bas](#cliffs-across-the-diagonal)).

Le jeu d'origine ne sait pas lire les dossiers de carte. Pour jouer une carte dans l'original, utilisez [Exporter pour l'original](saving.md#export-for-the-original).

## Le contenu d'un dossier de carte <!-- #whats-in-a-map-folder -->

| Fichier | Contenu |
|---|---|
| `map.json` | Les réglages de la carte : sa taille, sa bordure, son échelle de hauteur, son ciel, son soleil et son brouillard, ses textures, le matériau de son sol, ses joueurs, éventuellement son propre jour, ses saisons et sa météo (plus bas), et éventuellement le plan d'où vient son relief ([le terrain d'après un plan](#the-land-from-a-plan)) |
| `heights.png` | Les hauteurs, dans une image en niveaux de gris de 16 bits, avec un point pour chaque coin d'une case de 5 m ; le nord en haut |
| `heights.hand.png` | Ce que les pinceaux de l'éditeur ont ajouté aux hauteurs |
| `layers\source.png` | Une carte de hauteurs ou un terrain réel dont les hauteurs sont tirées (facultatif, voir [cartes de hauteurs et terrain réel](#heightmaps-and-real-land)) |
| `tiles.hand.json` | Les cases peintes à la main |
| `water.json` | Les lacs (en nombre illimité) et le [tracé des eaux](water.md) : surface, régions de mer, cours d'eau et leurs vitesses, cascades |
| `level.txt` | Le niveau : joueurs, objets, zones, alias, et quels objets viennent des règles de la carte ou ont été placés à la main |
| `minimap.png` | L'image de la minicarte (facultatif) |
| `build\` | Créé par wkbai, jamais modifié à la main (voir [le dossier build](#the-build-folder)) |

Ces fichiers sont du simple JSON, du texte et des images PNG : un créateur de cartes peut donc aussi les modifier avec d'autres outils.

## Où wkbai les trouve <!-- #where-wkbai-finds-them -->

- `saved\Maps` dans votre [propre dossier](../../files.md#your-own-folder), où l'éditeur enregistre ;
- le dossier `Maps` d'un [mod](../../mechanics/mods.md) activé ;
- `saved\Maps` dans le dossier du jeu.

Le salon d'escarmouche et l'éditeur de cartes énumèrent chaque dossier une seule fois. Un dossier nommé « 2 Player Green Vale » figure parmi les cartes d'escarmouche sous « Green Vale (2) », et le filtre des joueurs le trouve ; sous tout autre nom, il se trouve à la fin de la liste, quand le filtre est sur Toutes, avec une place de joueur pour chacun de ses départs. Un niveau du même nom qu'un dossier n'est pas énuméré une seconde fois.

## Le jour et la météo propres à la carte <!-- #the-maps-own-day-and-weather -->

Le `map.json` d'une carte peut contenir un bloc `environment` : si la carte a le jour et la nuit et combien dure un jour, l'heure et la lune de départ, si elle a des saisons, leur durée, laquelle vient en premier et leur rigueur, la fréquence des changements de temps et les temps possibles ; la `latitude` de la carte (en degrés, de -75 à 75, négative au sud ; 47 si elle manque), qui fixe la course du soleil et la durée du jour ([Soleil et latitude](latitude.md)) ; le `fog` (dans une partie où l'option [Types de brouillard](../frontend/skirmish/weather.md#kinds-of-fog) du salon est activée : `strength` pour le temps de brouillard, `morning`, `sea` et `hills`, chacun maintenu à cette intensité de 0 à 1 pendant toute la partie ; en leur absence, la météo décide ; la carte ne peut pas activer elle-même les types de brouillard) ; le `climate` (la clé d'un climat : `oceanic`, `continental`, `mediterranean`, `steppe`, `desert`, `river oasis`, `monsoon`, `rainforest`, `subarctic`, `maritime subarctic` (ou `maritime` ou `subpolar oceanic`), ou `classic` ; `auto` le déduit de la latitude et des cases, et un dossier de carte sans `climate` fait de même ; [Climat](climate.md)) ; `warmCurrent` (`true` pour un courant marin chaud au large de la carte, comme le Gulf Stream : des saisons plus clémentes, surtout les hivers au-delà de 40° nord ou sud, et un climat maritime plus loin vers le nord ; [le climat de la carte](../../mechanics/climate.md#how-the-map-sets-its-climate)) ; et les `tides` : le marnage de vive-eau d'une côte ouverte en mètres, l'heure de la pleine mer et un marnage par région de mer ([Marées](tides.md)). Une nouvelle partie lancée sur la carte depuis le salon commence avec ces valeurs, à la place des réglages de l'[onglet Saisons et météo](../frontend/skirmish/weather.md) laissés à leur valeur par défaut. Un réglage modifié dans le salon reste tel qu'il y a été choisi.

## Le terrain d'après un plan <!-- #the-land-from-a-plan -->

Au lieu de peindre chaque colline à la main, un créateur de cartes (ou un assistant IA) peut décrire le terrain dans `map.json` et laisser wkbai en tirer les hauteurs :

- **`terrain` :** le terrain en général : sa hauteur de base, le niveau de la mer et la largeur de ses plages, la rugosité du sol (bruit), et l'usure que l'eau et le temps lui ont fait subir (érosion).
- **`features` :** une liste de formes, chacune à une position en mètres, comme pour les objets : **hill** (colline), **range** (une crête le long d'une ligne, avec des cols qui la traversent), **plateau** (avec des rampes d'accès), **valley** (vallée), **basin** (bassin), **coast** (côte), **island** (île), **river** (rivière, avec des gués), **pass** (col), **terraces** (terrasses) et **flat** (un site plat, par exemple pour une base). Chacune peut avoir un nom et une note sur son rôle (« la base du joueur 1 », « le gué »).

`wkbai --author terrain "<folder>"` transforme le plan en `heights.png` : d'abord les formes, puis la rugosité et l'usure, enfin les cols, les rampes et les lits de rivières, taillés en dernier pour rester praticables. Le même plan et la même graine donnent toujours le même terrain. Là où se trouve la mer, l'eau du dossier reçoit un lac. La commande répond par des chiffres sur le terrain : ses hauteurs, la raideur de ses pentes, la part où les unités peuvent marcher (la plupart tiennent sur des pentes allant jusqu'à 45 degrés) et, pour chaque forme, si le résultat est conforme à la demande : un plateau assez plat pour bâtir, un col ou une rampe pas trop raide, une rivière qui ne remonte jamais. `wkbai --author terrain-stats "<folder>"` donne les mêmes chiffres pour le terrain tel qu'il est maintenant.

**Des rivières avec de l'eau :** une rivière du plan qui porte `"water": true` (et, si vous le souhaitez, une `"speed"` en mètres par seconde) reçoit aussi son eau : une seule surface inclinée qui descend son cours, avec des rapides, des cascatelles et des chutes là où le terrain tombe ([cascades](../../options/graphics/water.md#waterfalls)). `grade` lisse son lit en une pente régulière sur ce nombre de mètres ; `"trough": false` supprime la large vallée qu'elle creuse d'abord, pour les rivières d'un terrain réel qui a déjà ses vallées. L'eau ne dépasse jamais ses berges, et les lacs du terrain gardent leurs rives. Là où le terrain voisin est plat et plus bas que l'eau, il reçoit une berge naturelle basse (au plus un demi-mètre au-dessus de l'eau), pour que l'eau s'arrête le long de la courbe de la rivière et non en escalier sur la grille des cases. Là où la berge devrait s'élever de plus de 0,75 m, le terrain est laissé tel quel ; le rapport de construction (`terrain.generated.riverBanks`) compte ces endroits et en nomme un sur 50 (`leftLowAt`).

**Vos retouches à la main restent.** Le plan n'écrit jamais que `heights.png`. Ce que vous avez modifié avec les [pinceaux de relief](terrain.md) se trouve dans `heights.hand.png`, qui n'est jamais touché et s'ajoute par-dessus comme auparavant.

## Le sol d'après des règles <!-- #the-ground-from-rules -->

Les textures du sol peuvent aussi venir de règles, dans `ground` de `map.json` : un préréglage (tempéré, nordique ou sec), le matériau là où aucune règle ne s'applique, et une liste de règles dont la première qui s'applique l'emporte. Une règle nomme un matériau (comme l'herbe, la roche, le sable ou la neige) et dit quand il convient : selon la hauteur, la hauteur au-dessus de la mer, la pente, la courbure du terrain, son humidité, la proximité d'une rivière ou de la mer, un masque peint, etc. `wkbai --author materials "<folder>"` peint les cases d'après elles : la commande choisit un matériau pour chaque point, puis pour chaque case une image dont les côtés s'accordent à ceux de ses voisines, selon les règles de bords de la base de textures, si bien qu'un sol passe à l'autre sans couture. Les cases que vous avez peintes à la main restent. Elle répond en donnant la part de chaque matériau et les endroits où des cases ne s'accordaient pas, avec `--png` aussi sous forme de carte vue d'en haut. `wkbai --author material-presets` énumère les matériaux et les préréglages.

Un matériau est un mélange de sols, comme sur les cartes d'origine : de grandes taches aux bords déchiquetés et de plus petites, semées au milieu. `patchScale` fixe la taille des plus grandes taches, et le poids de chaque sol fixe sa part. L'herbe, par exemple, est surtout du GRASS1, avec du GRASS3 et un peu de GRASS4. La plupart des autres matériaux intégrés ont un second sol en petites taches : plage (SAND2, SAND3), terre agricole (GRASS2, GRASS1), pré (GRASS3, GRASS2), herbe sèche et herbe stérile (GRASS3), versant (ROCK1), herbe rocailleuse (GRASS1), éboulis (GRASS5) et boue (GRASS1). Là où trois de ces sols se rejoignent, des [transitions générées](#generated-transitions) les relient.

## Transitions générées <!-- #generated-transitions -->

Pour bien des paires de sols, comme de l'herbe à la roche ou du sable au versant, les textures du jeu n'ont pas de transition, et elles n'en ont aucune pour trois sols qui se rejoignent dans une même case. Là où les règles du sol en demandent une, wkbai la crée :

- **Créées sur votre machine :** elles sont mélangées à partir des images du jeu (celles du pack HD quand il est activé) la première fois qu'une partie charge ses textures de sol, ce qui prend un moment, une seule fois (plusieurs à la fois, sur tous les cœurs de votre processeur sauf un). Pendant ce temps, l'écran de chargement affiche « Création des transitions du sol (une seule fois) » avec un compteur et une barre à part, et la fenêtre continue de répondre ; le salon d'escarmouche ne les crée plus à son ouverture (il attend l'écran de chargement de la partie). Quand un dossier de carte est [construit](#the-build-folder), sa fenêtre « Préparation de la carte » (dans le salon d'escarmouche et l'éditeur de cartes) les crée aussi et leur consacre la plus grande partie de sa barre. Elles sont conservées dans `saved\Maps\Map_Textures\Generated`, dans votre dossier utilisateur. Elles sont recréées au chargement suivant quand une image dont elles viennent change, par exemple quand vous activez ou désactivez le pack HD ou les images de sol d'un mod. Si vous supprimez ce dossier, elles sont toutes refaites. Elles ne sont jamais livrées avec wkbai, et les transitions du jeu passent toujours en premier ; une transition générée ne fait que combler un motif qui manque au jeu.
- **Des bords que les règles oublient :** deux images que les règles de bords de la base de textures n'autorisent pas côte à côte sont tout de même retenues quand leurs pixels se rejoignent assez bien pour qu'aucune couture ne se voie.

Grâce aux deux, les cases où aucune image ne convient sont rares : sur de grandes cartes d'un terrain réel et vallonné, quelques dizaines, là où il y en avait des milliers. Le rapport de construction les nomme toujours.

## Les bases d'après des règles <!-- #bases-from-rules -->

`players` et `bases`, dans `map.json`, disposent les bases des joueurs quand la carte est construite :

- **Départs :** le `start` de chaque joueur est un lieu en mètres, ou `"auto"` pour que la construction en choisisse un (`bases.auto` pour tous les joueurs qui n'en ont pas). Les départs choisis sont aussi éloignés que possible les uns des autres, à l'écart du bord de la carte et de l'eau, sur un sol plat et assez vaste pour bâtir.
- **Le centre urbain** (un manoir, sauf si `base` en nomme un autre) va à l'endroit le plus proche du départ où les règles du jeu laisseraient un paysan le construire, tourné vers le milieu de la carte, avec sa propre ville, pour que le joueur puisse bâtir des maisons autour dès la première minute.
- **Bâtiments :** `buildings` (pour un joueur, ou `bases.buildings` pour tous) énumère ce avec quoi chaque base commence en plus : combien, à quelle distance du centre urbain et de quel côté (vers le milieu, à l'opposé, ou dans une direction). Chacun va à l'endroit le plus proche que permettent les règles du jeu, et un passage reste libre devant la porte du centre urbain.
- **Les paysans** se tiennent en rangs devant la porte.

Le rapport de construction (`bases`) dit où est allé chaque départ, chaque centre urbain et chaque bâtiment, et nomme ceux qui n'ont pas trouvé de place.

## Bois et ressources d'après des règles <!-- #woods-and-resources-from-rules -->

`scatter`, dans `map.json`, dispose les arbres et les ressources de la carte selon des règles chaque fois qu'elle est construite, au nom du joueur neutre : des forêts sur les matériaux choisis, avec leur densité, leur espacement, leur regroupement, leur pente et leur distance aux bases, jusqu'à un maximum ; de l'or et de la pierre par groupes, près des bases ou sur toute la carte.

- **Les forêts selon leur milieu :** une règle qui contient `habitat` fait pousser sa forêt là où des arbres pousseraient : par taches sur les bonnes terres, davantage sur les pentes à l'ombre que sur celles au soleil, plus volontiers près de l'eau mais pas en lignes le long de celle-ci, de plus en plus clairsemée vers les hauteurs, avec des clairières, et jamais sur des rives gorgées d'eau. `cover` fixe la part boisée du terrain ; la règle s'en tient à un budget d'arbres par kilomètre carré (`maxPerKm2`, 700 par défaut, à peu près comme sur les cartes d'origine), pour que les bois restent denses là où ils sont au lieu d'être clairsemés partout.
- **Des ressources équitables :** les groupes proches des bases (`fair`, activé par défaut) sont disposés de la même façon pour chaque base : même nombre, même taille, mêmes distances ; seul le côté diffère.
- **D'autres règles** peuvent suivre l'humidité du sol (`moisture`) ou une couche peinte (`densityMask`). Le mélange d'arbres d'une forêt peut changer avec la hauteur (`objectsHigh`), ou suivre une couche peinte avec `"highMask"` (par exemple une image de l'emplacement des pins). Rien n'est placé dans l'eau, sur un sol escarpé, sur un autre objet, contre un bâtiment ou dans une ville. Les ressources proches des bases sont posées d'abord, puis le reste. Le rapport de construction compte ce qui a été placé, pour chaque règle et chaque base.

## Lointain enregistré <!-- #stored-far-land -->

Un dossier de carte peut apporter le pays qui l'entoure : `farland.png` (des hauteurs en 16 bits, le nord en haut) et `farland.json` (la position de son coin sud-ouest, la taille de ses cellules, ses hauteurs minimale et maximale et son niveau de la mer). Quand [Étendre la carte](../../options/graphics/terrain-grass.md#extend-map) est activé, ce pays est dessiné autour de la carte à la place de collines et de côtes inventées, et se fond avec elle à partir de son bord.

## Indications pour le lointain <!-- #hints-for-the-far-land -->

Sans lointain enregistré, une carte peut tout de même dire ce qui s'étend au-delà de ses bords : `farland`, dans `water.json`, est une liste d'indications que suit Étendre la carte. Chacune a un `kind`, une direction (`toward` : un nom de point cardinal comme `"east"`, ou des degrés ; le nord est le haut de la carte) et la largeur de l'angle qu'elle couvre, vu du milieu de la carte (`spread`, 90 degrés par défaut) :

- **`sea` :** la mer au-delà de ce côté, avec sa propre côte ; `level` fixe sa hauteur quand la carte n'a pas de mer.
- **`land` :** la terre ferme, sans mer.
- **`mountains` :** de hautes chaînes.
- **`lowland` :** un pays doux, sans les collines sauvages.
- **`river` :** la rivière qui quitte la carte le plus près de `at` (ou toutes celles de ce côté) s'infléchit vers cette direction en poursuivant son cours.

`from` fixe à quelle distance du bord (en cases, au moins 8) l'indication agit pleinement, et `weight` sa force. Une carte sans indications montre le lointain comme auparavant.

## Les contrôles de l'eau <!-- #the-water-checks -->

Quand un dossier de carte est construit, son eau est contrôlée ; le rapport de construction (`water`) et `wkbai --author describe` énumèrent ce qui a été trouvé, avec les positions en mètres :

- **Lacs :** la taille et la profondeur de chacun, et s'il s'agit de la mer ou d'un lac. Un lac qui fuit par le bord de la carte, qui se déverse dans la vallée voisine bien au-delà de l'endroit où il est peint, qui inonde plus de la moitié de la carte ou qui noie un lac plus bas donne un avertissement, tout comme une flaque : un grand lac partout profond de moins d'un mètre.
- **Rivières :** la part du cours de chacune qui a de l'eau, son plus long tronçon à sec, les endroits où son eau remonte vers l'aval (un barrage la coupe) et sa vitesse. Les cases peintes en rivière qui restent à sec sont nommées.
- **Chutes et rapides :** chaque cascade qui sera dessinée, avec sa largeur et sa hauteur de chute, chaque chute placée qui ne dessine rien, et les tronçons raides dessinés en eau vive.
- **Les rivières qui quittent la carte,** et toutes les indications de lointain ; une indication de rivière là où aucune rivière ne quitte la carte donne un avertissement.

## Contrôles des emplacements et de l'équité <!-- #placement-and-fairness-checks -->

Le rapport de construction (`placement`, `fairness`) et `wkbai --author describe`, y compris pour les cartes d'origine, contrôlent les objets :

- **Emplacements :** chaque bâtiment est confronté aux règles de construction du jeu, comme si un paysan le posait là : sol, pente, place et ville. Chacun de ceux qui les enfreignent est nommé avec sa position. Les unités qui se trouvent dans un bâtiment ou en eau profonde, et les ressources sur l'emprise d'un bâtiment, sont nommées aussi.
- **Équité :** pour chaque base, le bois, l'or, la pierre et la nourriture à moins de 200 m (`bases.fairnessRadiusM`), le sol qu'elle pourrait cultiver et son rival le plus proche. Quand la base la plus pauvre a moins des trois quarts du bois, de l'or ou de la pierre de la plus riche, c'est un avertissement.

Les matériaux sont des données : `Maps\Materials\All_Textures.json` pour les textures du jeu ; un mod ou un jeu de textures apporte son propre fichier du même genre pour sa base de textures.

## Cartes de hauteurs et terrain réel <!-- #heightmaps-and-real-land -->

- **Une image de hauteurs** (`wkbai --author heightmap`) : une image en niveaux de gris (PNG de 8 ou 16 bits, fichier brut, `.hgt` de SRTM ou GeoTIFF), recadrée et ajustée à une plage de hauteurs, devient la base du plan (`layers\source.png`). Les formes du plan s'y fondent : on peut donc y tailler des rivières et des cols.
- **Un terrain réel** (`wkbai --author elevation`) : les données d'altitude d'un lieu réel, tirées de fichiers GeoTIFF Copernicus GLO-30 ou `.hgt` de SRTM, ou, pour la Grande-Bretagne, d'OS Terrain 50 de l'Ordnance Survey (des dalles `.asc` sur le British National Grid, `"source": "os-terrain-50"`), adaptées à la carte : resserrées à sa taille, les pentes conservées ou accentuées, aplaties là où elles sont trop raides pour jouer, et la mer détectée. wkbai ne télécharge jamais rien : sans les fichiers, `wkbai --author elevation-tiles` nomme les dalles nécessaires pour ce lieu, avec l'endroit où les trouver, leur taille et leur licence. La licence des données et la mention de source qu'elle demande sont inscrites dans les références de `map.json` ; conservez-les quand vous partagez la carte. Les cartes de lieux réels peuvent porter d'autres mentions, par exemple pour leurs bois et leurs rivières, sous `region.data`.

## Le dossier build <!-- #the-build-folder -->

Avant qu'un dossier de carte puisse être joué, wkbai le construit dans `build\`, à l'intérieur du dossier : une carte, un niveau et l'eau sous la forme que charge le jeu, avec un rapport de ce qu'il a trouvé. Il le fait de lui-même quand le dossier est nouveau, quand quelque chose y a changé ou quand une nouvelle version de wkbai construit les cartes autrement (comme celle qui a apporté [le sol d'après des règles](#the-ground-from-rules)) ; le premier chargement après un changement prend donc un peu plus de temps. Dans le salon d'escarmouche, cela se fait en arrière-plan, sous une fenêtre « Préparation de la carte » avec une barre de progression ([la liste des cartes](../frontend/skirmish/settings.md#the-map-list)). Vous pouvez supprimer `build\` à tout moment, ou l'omettre quand vous partagez la carte ; si vous le joignez, la carte se charge sur l'autre ordinateur sans être reconstruite, à condition qu'elle garde son nom et sa place parmi les cartes, que rien n'y ait changé et que les deux ordinateurs aient la même version de wkbai.

La construction numérote les joueurs comme les cartes d'origine (le joueur neutre 1026, les joueurs à partir de 1027), pour que les règles du jeu qui nomment un joueur marchent aussi sur les cartes créées dans wkbai : par exemple une charrette qui a perdu son conducteur, la diplomatie de l'IA et les bâtiments le long des chemins. Les dossiers de carte construits par un wkbai plus ancien sont reconstruits une fois, à leur premier chargement.

## Falaises en travers de la diagonale <!-- #cliffs-across-the-diagonal -->

Le jeu dessine chaque case de 5 m sous la forme de deux triangles. Le jeu d'origine coupe toujours toutes les cases selon la même diagonale : une falaise ou une côte escarpée qui traverse la grille dans l'autre sens est donc en dents de scie, un cran par case. Sur les cartes propres à wkbai, chaque case est coupée selon la diagonale dont les coins ont les hauteurs les plus proches, et une telle falaise forme une seule paroi droite ; quand la [tessellation du terrain](../../options/graphics/terrain-grass.md#terrain-tessellation) est activée, le sol lissé respecte ces parois. Une falaise orientée selon un autre angle (ni une rangée, ni une colonne, ni une diagonale) garde de légers crans ; une pente étalée sur quelques mètres les atténue.

`heights.split`, dans `map.json`, choisit la coupe : `"auto"` pour la nouvelle, `"fixed"` pour celle de l'original. En son absence, les cartes créées dans wkbai (et les cartes d'origine enregistrées depuis l'éditeur) prennent `"auto"` ; les cartes importées (plus bas) gardent `"fixed"`, et les cartes d'origine elles-mêmes sont dessinées comme elles l'ont toujours été. Les pinceaux de relief de l'éditeur mettent les coupes à jour pendant que vous peignez.

Le jeu suit lui aussi la coupe :

- **Les unités se tiennent sur le sol tel qu'il est dessiné** : rien ne flotte au-dessus du coin coupé d'une falaise ni ne s'y enfonce.
- **On peut marcher sur les coins coupés en haut d'une falaise :** une case du sommet dont la moitié plate est de niveau est jugée d'après cette moitié. La falaise elle-même reste infranchissable, tout comme la moitié plate à son pied.
- **Les ombres en ray tracing** tombent des falaises telles qu'elles sont dessinées.
- **La moitié plate d'une case de falaise** montre le sol du plateau ou du fond de vallée voisin au lieu de l'image de la falaise, si bien que le bord de la falaise suit lui aussi la diagonale.

## Importer une carte d'origine <!-- #importing-an-original-map -->

`wkbai --author import "<level>"` transforme une carte d'origine (par exemple `2 Player 4 Peaks.lvl`) en dossier de carte dans `saved\Maps`, chaque case restant telle quelle. Une carte importée se joue exactement comme l'originale. Enregistrer une carte d'origine depuis l'éditeur en fait aussi un dossier de carte, avec vos modifications.

## Le catalogue et la description <!-- #the-catalog-and-describe -->

Deux commandes aident un créateur de cartes à voir ce qu'on peut mettre sur une carte et ce qui s'y trouve. Elles s'exécutent sans ouvrir la fenêtre du jeu et répondent en JSON :

- `wkbai --author catalog` : tout ce qu'on peut mettre sur une carte, lu dans les données du jeu et les bases de textures chargées (les unités et les textures d'un mod y figurent donc) : chaque unité, bâtiment et objet par sorte, avec son emprise et ce qu'il contient ; chaque groupe de textures de sol avec son type de terrain, la façon dont les unités y passent et les textures qui peuvent le border ; les ciels, les arbres et les limites de taille d'une carte. Les [transitions générées](#generated-transitions) sont comptées (`generatedGroups`), sans figurer parmi les groupes du jeu. `--mod <name>` lit un seul mod, `--mod none` le jeu seul.
- `wkbai --author describe "<map>"` : une carte, dossier ou niveau d'origine, en chiffres : sa taille, ses hauteurs et ses pentes, son eau, la part de chaque sol, et ses objets par sorte et par joueur. `--png <file>` la dessine aussi vue d'en haut.
- `wkbai --author <folder>` construit un dossier de carte ; son rapport, avec les avertissements éventuels et les cases concernées, est `report.json` dans son dossier `build`.

## La vérification de la carte et les aperçus <!-- #the-map-check-and-previews -->

`wkbai --author check "<map>"` vérifie en une fois une carte, dossier ou niveau d'origine, et nomme chaque problème avec sa position en mètres, sa gravité (une erreur : la carte ne peut pas être jouée comme prévu ; un avertissement : il faudrait le corriger ; ou une simple information) et une correction proposée :

- **Joueurs :** un joueur sans unités ni bâtiments, ou sans caméra de départ.
- **Le terrain :** la part où un paysan peut marcher, ce qui barre le reste (pentes, terrain, eau), et les terres coupées de la terre principale. Une terre isolée qui porte des bâtiments, des unités, de l'or ou de la pierre donne un avertissement, avec une rampe d'accès comme correction.
- **Les chemins entre les départs :** pour chaque paire de départs, leur distance, le chemin par voie de terre et de combien il est plus long, et son point le plus étroit. Des départs sans chemin par voie de terre entre eux sont une erreur.
- **Emplacements, eau et équité :** comme dans [les contrôles de l'eau](#the-water-checks) et [les contrôles des emplacements et de l'équité](#placement-and-fairness-checks), avec en plus le rival le plus proche de chaque départ par voie de terre, les hauteurs près de chaque départ, les passages étroits et la symétrie de la carte.
- **Coutures :** les cases dont les images de sol ne se raccordent pas, avec le sol qui ferait le lien.

`--out <file>` écrit le rapport en JSON ; `--png <file>` dessine les problèmes sur la carte.

`wkbai --author preview "<map>" --dir <folder>` dessine la carte vue d'en haut en une seconde environ : son relief, les endroits où les unités peuvent marcher (avec les chemins entre les départs et leurs points les plus étroits), son eau, les cercles d'équité autour des bases, les problèmes et la minicarte. La commande écrit aussi des caméras au-dessus du sol pour chaque départ, les premiers problèmes, chaque côté et l'eau (ses chutes, ses lacs et la rivière près du milieu), pour des images prises dans le jeu. Le jeu prend ces images sans son interface, par temps clair, avec les réglages Ultra, le lointain et toute la carte visibles. Avec [`hiddenWindow`](../../options/config-file.md#hiddenwindow), le jeu les prend sans afficher sa fenêtre.

## Concevoir des cartes avec un assistant IA <!-- #designing-maps-with-an-ai-assistant -->

Le dossier `tools\agent` du code source contient un second serveur pour les assistants IA comme Claude Code, `wkbai_author_mcp.py`, à côté de celui du [contrôle par agent](../../options/agent-control.md). Il permet à un assistant de concevoir des cartes : consulter le catalogue, décrire des cartes existantes, créer un dossier de carte, importer une carte d'origine, lire et modifier le `map.json` d'un dossier, planifier et créer le terrain ([le terrain d'après un plan](#the-land-from-a-plan)), régler l'eau (lacs, cours d'eau et leurs vitesses, mers, chutes et [indications pour le lointain](#hints-for-the-far-land)) et lire [les contrôles de l'eau](#the-water-checks), régler les [marées](tides.md) et lire l'effet d'une basse mer de vive-eau, régler le [climat](climate.md) et lire ce que donnent la latitude et les cases de la carte, disposer les [bases](#bases-from-rules) et les [bois et ressources](#woods-and-resources-from-rules) et lire les [contrôles des emplacements et de l'équité](#placement-and-fairness-checks), peindre le sol selon des règles ([le sol d'après des règles](#the-ground-from-rules)), faire entrer une carte de hauteurs ou un terrain réel ([cartes de hauteurs et terrain réel](#heightmaps-and-real-land)), construire la carte, puis [la vérifier et dessiner des aperçus](#the-map-check-and-previews), avec des images du jeu lui-même. Il peut aussi ouvrir une carte dans le jeu et l'y modifier : hauteurs (avec des rampes dans les falaises), sol, lacs et objets, la vérifier, prendre des images, annuler et enregistrer. Chaque modification est une étape à annuler de l'éditeur de cartes. Cela passe par le [contrôle par agent](../../options/agent-control.md#changing-a-map). Avant d'utiliser de vraies données d'altitude, il vous dit de quels fichiers il a besoin et d'où ils viennent, pour que vous décidiez s'il faut les télécharger. Le jeu qu'il ouvre tourne avec sa fenêtre masquée, sauf si vous demandez à la voir. Ses cartes vont dans un dossier de travail à part, ou dans `saved\Maps` de votre propre dossier pour qu'Escarmouche les énumère. Les notes du fichier lui-même expliquent comment l'installer.

`tools\agent\MAP_AUTHORING.md` est le guide de l'assistant : ce qu'il doit demander sur le climat et l'eau, l'ordre des étapes, et la règle selon laquelle tout cours d'eau naît d'une source et va jusqu'à un lac ou à la mer. La seule exception est un grand fleuve qui vient d'au-delà de la carte et déborde chaque année, comme le Nil, là où le climat et la latitude conviennent à une oasis fluviale. `tools\agent\examples` contient deux cartes d'exemple, 3 Player Fallen City et une vallée du Nil, sous forme de recettes : les étapes de l'assistant dans l'ordre, avec des notes sur chaque choix. `run_recipe.py` rejoue une telle recette du début à la fin.

## En multijoueur <!-- #in-multiplayer -->

Un dossier de carte compte comme une règle du jeu, au même titre qu'un niveau : tous les joueurs doivent avoir la même copie, sinon le salon signale que les règles ne correspondent pas ([les mods en multijoueur](../../mechanics/mods.md#mods-in-multiplayer)).

> wkbai : le jeu d'origine n'a pas de dossiers de carte ; ses cartes sont une carte `.bcm` et un niveau `.lvl` dans ses archives. wkbai sait toujours les lire, et l'éditeur sait toujours les enregistrer ([enregistrer au format d'origine](saving.md#saving-in-the-original-format)).
