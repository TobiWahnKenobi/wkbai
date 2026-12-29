---
title: Terrain et herbe
order: 50
translation-of: 55d007fd5509
---

# Terrain et herbe <!-- #terrain-and-grass -->

Le sol : sa forme et son lustre, le pays dessiné au-delà du bord de la carte, l'herbe qui y pousse et le mouvement des arbres et de l'herbe dans le vent.

![Graphismes > Terrain et herbe](shot:options-terrain)

## Fresnel du sol (reflet du ciel) <!-- #ground-fresnel-sky-sheen -->

À quel point le sol reflète le ciel quand vous le regardez sous un angle rasant, comme le fait un vrai sol : de 0 (désactivé) à 1, 0,35 par défaut. **Coût :** environ 0,1 ms quand on voit beaucoup de sol lointain.

## Tessellation du terrain <!-- #terrain-tessellation -->

Près de la caméra, le sol est divisé en morceaux plus fins, lissés entre les points de hauteur de la carte : les collines sont donc arrondies au lieu d'être à facettes. Les bâtiments et les unités se tiennent sur le sol lissé ; les hauteurs du jeu lui-même ne changent pas. Sur les cartes propres à wkbai, les falaises en travers de la diagonale de la grille restent des parois droites au lieu d'être arrondies en marches ([falaises en diagonale](../../ui/editor/map-format.md#cliffs-across-the-diagonal)).

- **Désactivé :** le sol de l'original.
- **Bas :** jusqu'à 4 morceaux par bord de case.
- **Moyen** (par défaut) : jusqu'à 8.
- **Élevé :** jusqu'à 16.

Demande une carte graphique capable de tessellation. **Coût :** faible sur Moyen, plus élevé sur Élevé quand la caméra est basse.

## Relief par parallaxe (terrain) <!-- #parallax-occlusion-mapping-terrain -->

Donne un vrai relief aux textures du sol : les pierres, les ornières et les mottes ressortent, cachent ce qui se trouve derrière elles et projettent leurs propres petites ombres. Il faut des textures de sol avec des cartes de hauteur, venues d'un mod ou d'un pack de textures ([cartes de matériaux](../../mechanics/mods.md#material-maps-for-the-ground)) ; celles du jeu n'en ont pas, si bien que sans un tel pack ce réglage ne change rien.

- **Désactivé** (par défaut).
- **Bas**, **Moyen**, **Élevé :** plus de pas le long de chaque rayon de vue et de soleil, donc un relief plus fin aux bords plus propres.

Le sol assez lointain pour que son relief fasse moins d'un tiers de pixel de profondeur est dessiné sans lui. **Coût :** jusqu'à environ 0,5 ms sur Élevé quand un sol proche remplit l'écran, environ 0,2 ms avec les vues habituelles (Radeon RX 6900 XT, 1920 x 1080).

## Profondeur de la parallaxe (terrain) <!-- #parallax-depth-terrain -->

Avec « Relief par parallaxe (terrain) » activé : la profondeur du relief du sol, de 0 à 4 fois sa profondeur réelle (1 par défaut, jusqu'à 12 cm ; 4 donne 48 cm). Au zoom habituel du jeu, la profondeur réelle est peu visible : augmentez-la pour mieux voir le relief. **Coût :** aucun.

## Étendre la carte <!-- #extend-map -->

Le pays continue au-delà du bord de la carte, avec des collines, des côtes et des mers faites pour s'accorder à la carte : le monde ne s'arrête donc pas à la frontière. Il est seulement dessiné : les unités ne peuvent pas y aller, et le jeu lui-même ne change pas. Une carte qui apporte son propre lointain (celle d'un lieu réel, par exemple) montre celui-ci à la place ([lointain enregistré](../../ui/editor/map-format.md#stored-far-land)) ; une carte peut aussi indiquer ce qui se trouve au-delà de chaque côté, comme une mer, des montagnes ou le cours de ses rivières ([indications pour le lointain](../../ui/editor/map-format.md#hints-for-the-far-land)). Le lointain prend l'aspect de la carte : son sol et son herbe se prolongent au-delà du bord, ses arbres sont des mêmes espèces, celui d'une carte désertique (dont les terres comptent plus de 30 % de sable) se poursuit en sable avec peu d'arbres, ses montagnes sont blanches au-dessus de la limite des neiges de la carte, et le soleil scintille sur sa mer comme sur l'eau de la carte.

- **Désactivé** (par défaut).
- **Près :** une bande de terre autour de la carte, large de 64 cases.
- **Loin :** un pays plus grossier au-delà, jusqu'à environ 3,6 km de la carte.
- **Horizon :** jusqu'à environ 30 km, aussi loin que porte le regard.

Pour voir Loin et Horizon, il vous faut une longue [distance d'affichage](view-fog.md#view-distance) ; les qualités Très élevé et Ultra en règlent une.

Un changement s'applique quand vous cliquez sur OK (et au chargement d'une carte), car la création du lointain prend quelques secondes. N'apparaît pas dans l'éditeur de cartes. **Coût :** presque rien par image (0,1 à 0,2 ms) ; pour le temps de création, voyez « Détail de l'extension ».

## Détail de l'extension <!-- #extend-map-detail -->

Avec « Étendre la carte » sur Loin ou Horizon : la finesse du lointain : **Bas**, **Moyen** (par défaut), **Élevé** ou **Ultra**. Chaque niveau est deux fois plus fin que le précédent. **Coût :** le temps de le créer au chargement d'une carte : quelques secondes sur Moyen et Élevé, jusqu'à environ 12 secondes sur Ultra. Si vous le gardez sur le disque (voir plus bas), ce temps est gagné la fois suivante.

## Textures du lointain <!-- #far-land-textures -->

Avec « Étendre la carte » sur Loin ou Horizon ; activé avec les qualités Très élevé et Ultra, désactivé en dessous. Le lointain montre les images de sol de la carte (herbe, forêt, sable, roche et neige) par-dessus ses couleurs : à l'échelle d'une case près de la carte, puis de plus en plus grossières avec la distance, jusqu'à ce qu'il ne reste que les couleurs. Désactivé, il ne montre que ses couleurs. **Coût :** quelques lectures de texture pour chaque pixel de lointain.

## Arbres du lointain <!-- #far-land-trees -->

Avec « Étendre la carte » sur Loin ou Horizon ; activé avec les qualités Très élevé et Ultra, désactivé en dessous. Les bois et les bosquets du lointain reçoivent des arbres, jusqu'à environ 4 km au-delà de la carte : des images des espèces de la carte, dans les mêmes proportions que sur la carte, vues du côté d'où vous regardez et éclairées comme le lointain autour d'elles (soleil, ombres des collines, ciel, neige et brume). Au-delà d'environ 1,2 km, ils s'éclaircissent, et ceux qui restent sont un peu plus grands. Ils ne projettent pas d'ombre eux-mêmes ; voir « Ombres des arbres du lointain ». **Coût :** environ 0,5 ms par image sur une grande carte avec quelque 20 000 arbres lointains, et une seule fois moins d'une seconde à la création du lointain.

## Ombres des arbres du lointain <!-- #far-land-tree-shadows -->

Avec « Arbres du lointain » ; activé avec Très élevé et Ultra, désactivé en dessous. Une ombre douce sous chaque arbre lointain : une tache sombre à son pied par toutes les lumières, et l'ombre de sa cime à l'opposé du soleil, plus longue quand le soleil descend, qui s'efface la nuit, sous les nuages et dans la brume. **Coût :** trop faible pour être mesuré.

## Ombres du lointain <!-- #far-land-shadows -->

Avec « Étendre la carte » sur Loin ou Horizon ; activé par défaut. Quand le soleil est bas, les collines du lointain se font de l'ombre entre elles. Leur création prend un peu plus de temps.

## Garder le lointain sur le disque <!-- #keep-the-far-land-on-disk -->

Avec « Étendre la carte » sur Loin ou Horizon ; activé par défaut. Une fois créé, le lointain est gardé dans votre dossier utilisateur, et n'est recréé que si la carte change, ou un paramètre dont il dépend. La partie suivante sur la même carte démarre plus vite.

## Taille du cache du lointain (Mo) <!-- #far-land-cache-size-mb -->

Avec « Garder le lointain sur le disque » : la place qu'il peut occuper au plus, de 256 à 32 768 Mo, par pas de 256 ; 4 096 par défaut. Quand elle est pleine, le lointain utilisé il y a le plus longtemps part en premier.

## Arbres dans le vent <!-- #trees-in-the-wind -->

Comment les arbres et les buissons bougent dans le [vent](../../ui/frontend/skirmish/wind.md) de la partie. Le tronc reste enraciné, la cime et les branches ploient sous le vent, davantage quand il est plus fort et dans les rafales. Les arbres se balancent en quelques dizaines de groupes, si bien que les voisins ne bougent pas au même pas. Leurs ombres ploient avec eux, les [ombres en ray tracing](shadows-light.md#ray-traced-shadows) aussi.

- **Désactivé :** les arbres restent immobiles.
- **Balancement :** les arbres ploient et se balancent.
- **Balancement et feuilles** (par défaut) : aussi les rameaux et les feuilles qui frémissent.

Si le vent est désactivé dans le salon, les arbres et l'herbe bougent quand même comme dans une petite brise régulière. **Coût :** pour ainsi dire aucun (au plus environ 0,04 ms avec des centaines d'arbres en vue).

Les grandes forêts sont dessinées par la carte graphique elle-même : les arbres immobiles y restent en mémoire, et c'est elle qui choisit et dessine ceux qui sont en vue, avec leurs ombres. Une carte de 30 000 arbres s'affiche plusieurs fois plus vite qu'avant. Un arbre que l'on abat, qui est sélectionné ou qui se trouve sous la souris est dessiné à l'ancienne pendant ce temps. Si les forêts s'affichent mal sur votre carte graphique, [`forest`](../config-file.md#forest) désactive cette méthode.

## Lumière à travers les feuilles et la peau <!-- #light-through-leaves-and-skin -->

Activé (par défaut) : le soleil brille à travers les feuilles, si bien qu'une cime éclairée par-derrière luit d'un vert jaune, plus vif encore quand vous regardez à travers elle vers le soleil. Sur la peau, la lumière épouse les formes avec douceur et chaleur. **Coût :** très faible.

## Herbe <!-- #grass -->

Activé (par défaut) : des brins d'herbe poussent sur les sols verts près de la caméra. Ils prennent la couleur et la lumière du sol où ils poussent, si bien qu'une prairie et le sol entre ses brins et au-delà semblent ne faire qu'une seule surface. Tout près de la caméra, chaque brin a sa propre nuance, un peu plus claire ou plus sombre, plus jaune ou plus bleue, par plaques de quelques mètres ; entre 15 m et 70 m environ, elle se fond dans la couleur du sol. Une plaque de terre, de roche ou de sable au milieu de cases herbeuses n'a pas de brins.

## Herbe dans le vent <!-- #grass-in-the-wind -->

Avec « Herbe » : comment les brins bougent dans le [vent](../../ui/frontend/skirmish/wind.md) de la partie.

- **Désactivé :** les brins restent immobiles.
- **Vagues :** les brins penchent sous le vent, et des vagues de rafales courent sur l'herbe.
- **Champ** (par défaut) : le vent au ras du sol. Il est plus calme à l'abri des collines, des bois, des bâtiments et des murs, et plus fort sur les crêtes. Les rafales passent par plaques, la direction du vent tournoie un peu, et les pointes frémissent.

**Coût :** Vagues presque rien ; Champ environ 0,14 ms de plus.

## Densité de l'herbe <!-- #grass-density -->

Avec « Herbe » : le nombre de brins qui poussent sur chaque unité carrée de sol, de 0 à 24, 3 par défaut. **Coût :** faible ; plus il y a de brins, plus il y a à dessiner quand la caméra est basse.

## Hauteur de l'herbe <!-- #grass-height -->

Avec « Herbe » : la hauteur des brins, de 0,2 à 3 fois leur hauteur habituelle, 1 par défaut.

## Distance de l'herbe <!-- #grass-distance -->

Avec « Herbe » : jusqu'à quelle distance de la caméra l'herbe est dessinée, de 10 à 250 unités, 80 par défaut. **Coût :** plus elle va loin, plus il y a de brins à dessiner.

## Bump mapping du terrain <!-- #terrain-bump-mapping -->

Activé (par défaut) : la texture du sol montre de petites bosses à la lumière, comme dans l'original.

> wkbai : de tout ce que contient cette page, le sol de l'original n'a que le bump mapping. L'original n'a pas de vent.
