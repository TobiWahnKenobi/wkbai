---
title: Ciel et météo
order: 20
translation-of: 033994b517e1
---

# Ciel et météo <!-- #sky-and-weather -->

Le ciel et ses nuages, et la part du temps qu'il fait qui est dessinée. Le temps d'une partie, et l'allure de ses nuages, de beau temps ou d'orage, se choisissent dans l'[onglet Saisons et météo](../../ui/frontend/skirmish/weather.md) du salon ; cette page ne décide que de leur aspect.

![Graphismes > Ciel et météo](shot:options-sky)

## Ciel <!-- #sky -->

Activé (par défaut) : le ciel est dessiné. Désactivé : aucun ciel n'est dessiné derrière le paysage, et « Modèle de ciel » est grisé.

## Modèle de ciel <!-- #sky-model -->

Comment est dessiné le ciel derrière les nuages volumétriques :

- **Normal :** le ciel peint de l'original.
- **Physique** (par défaut) : un ciel calculé d'après la position du soleil : le bleu au zénith (clair à midi), la brume à l'horizon dans les couleurs mêmes du ciel, plus chaude du côté d'un soleil bas, et l'ombre de la Terre qui monte après le coucher du soleil. À l'aube et au crépuscule, le ciel passe du jaune du soleil au bleu par le turquoise, et à l'opposé du soleil s'élève la bande sombre de l'ombre de la Terre, surmontée d'une bande rose. Près de l'horizon, le soleil et la lune paraissent jusqu'à moitié plus larges.

Demande « Ciel » activé et « Nuages » sur Volumétriques. **Coût :** pour ainsi dire aucun.

## Ombres des nuages <!-- #cloud-shadows -->

Activé (par défaut) : les ombres des nuages passent sur le pays. Désactivé : aucune ombre de nuage, et les réglages des nuages ci-dessous sont grisés.

## Nuages <!-- #clouds -->

Comment les nuages sont faits. Demande « Ombres des nuages ».

- **Original :** les ombres de nuages de l'original, un motif qui défile sur le sol.
- **Ombres mouvantes :** un champ de nuages qui dérive avec le vent ; ses ombres tombent là où le soleil les place.
- **Rayons de lumière :** la même chose, avec des rayons de soleil dans l'air entre les ombres.
- **Volumétriques** (par défaut) : aussi de vrais nuages dans le ciel, éclairés dans toute leur épaisseur, avec des bords lumineux du côté du soleil. Leurs bords sont doux de près et plus fermes au loin. Le ciel porte plusieurs sortes de nuages selon les régions : de longues rues de nuages couchées dans le sens du vent (tel qu'il soufflait au début de la partie), des troupeaux de petits flocons, des cumulus ronds et d'énormes amas de plus d'un kilomètre de large. Ils se forment, dérivent et changent avec le temps. Leur dessous est plus ou moins gris selon l'épaisseur de nuage au-dessus : une mince couche reste blanche jusqu'à sa base, un haut amas grisonne par-dessous, et un profond nuage de pluie est sombre. Dans l'air humide, les nuages montent plus haut ; dans l'air sec, ils restent plus plats.

**Bancs et trouées :** les trois dernières sortes ne répartissent pas les nuages également jusqu'à l'horizon. Des bancs plus fournis et des trouées plus ouvertes, larges de quelques kilomètres, dérivent avec les nuages, et les ombres au sol les suivent. L'effet est plus ou moins marqué d'un épisode de temps à l'autre : une journée nuageuse est presque uniforme, la suivante se morcelle en bancs. Par temps d'averses ou de tempête, le ciel est toujours morcelé. La pluie, la neige et la neige fondue gardent un ciel fermé, avec tout au plus de faibles trouées quand les nuages sont au plus mince, le brouillard garde sa nappe uniforme et l'orage ses propres tours. Ce n'est qu'une question d'aspect : le temps lui-même n'en est pas changé.

**Selon le temps, l'heure et le vent :** quand les saisons et la météo de la partie sont activées, les amas de nuages sont bas par un matin humide et montent à mesure que la journée se réchauffe. Ils sont au plus plat avant l'aube et au plus haut au milieu de l'après-midi, surtout en été. Les couches fermées de la pluie et de la neige ne suivent guère ce rythme, les nuages d'orage pas du tout. Les averses amènent de hauts amas à la base sombre, avec du ciel bleu entre eux, la neige fondue une couche basse et humide, plus sombre que celle de la neige, et la tempête des nuages bas et déchirés sous de hautes traînées. Les nuages bas penchent avec le vent, d'autant plus qu'il est fort ; les voiles d'altitude dérivent plus vite, et un peu à droite du vent d'en bas. Là encore, ce n'est qu'une question d'aspect.

**Avant la pluie et après elle :** dans une partie avec un [climat](../../mechanics/climate.md), le ciel annonce ce qui vient. Pendant les deux dernières minutes et demie avant la pluie, la neige fondue ou la neige, de hauts voiles s'épaississent dans le ciel ; puis une couche grise se referme au-dessous et descend, et le soleil n'est plus qu'un disque pâle au travers. Avant une tempête ou un orage, seuls les voiles viennent. Ce signe n'apparaît pas tant qu'il pleut, qu'il neige, qu'il y a de l'orage ou du brouillard, ni avec la météo classique. Pendant environ trois minutes après que la pluie, la neige ou un orage a laissé place à un temps plus sec, les amas de nuages montent plus haut. Là encore, ce n'est qu'une question d'aspect.

**Au coucher du soleil et à l'aube :** avec le [modèle de ciel Physique](#sky-model), tant que le soleil est à quelques degrés au-dessus de l'horizon ou juste au-dessous, les crêtes des nuages et leurs flancs tournés vers lui s'embrasent d'or, d'orange puis de rouge à mesure qu'il descend, sur des corps gris violacé ; les nuages à l'opposé du soleil prennent une teinte rose, les voiles d'altitude rougeoient en dernier, et le bas du ciel devient orange tout autour. Sous l'orage, la pluie ou la neige, ou sous un ciel tout à fait couvert, il n'en reste que peu ou rien : le crépuscule garde un gris-bleu ardoise.

**Coût :** les trois premiers ne coûtent presque rien (environ 0,1 ms). Ce que coûte Volumétriques dépend de la [qualité des nuages](#cloud-quality).

## Qualité des nuages <!-- #cloud-quality -->

Avec les nuages volumétriques : la finesse avec laquelle les nuages sont calculés.

- **Bas :** au quart de la taille de l'écran, avec le moins de pas.
- **Moyen** (par défaut) : à la moitié de la taille.
- **Élevé :** en pleine taille, avec plus de pas.
- **Ultra :** en pleine taille, avec le plus de pas et une lumière plus fine.

Bas et Moyen sont agrandis en douceur à la taille de l'écran, sans bords en escalier.

Sur Élevé et Ultra, l'ombre d'un nuage au sol a la forme même du nuage. Sur Bas et Moyen, elle dépend seulement de la quantité de nuages au-dessus.

Avec le [Dessin accéléré des nuages](#faster-cloud-drawing), Élevé et Ultra recalculent à chaque image un quart des pixels des nuages et reprennent les autres des images précédentes, déplacés avec la caméra et le vent. Cela prend environ un tiers du temps qu'il faudrait pour les calculer tous. Lors d'une rotation très rapide, les bords doux des petits nuages peuvent laisser voir un instant un léger motif.

**Coût :** l'un des paramètres graphiques les plus lourds. Avec beaucoup de nuages en vue, le ciel et ses nuages prennent environ 1 ms par image sur Bas, 3 ms sur Élevé et 4 ms sur Ultra (jusqu'à 6,5 ms quand le ciel remplit la vue), mesurés en 1280 x 720 sur une Radeon RX 6900 XT ; Moyen se situe entre Bas et Élevé. Une image plus grande coûte plus. Le ciel caché derrière le relief ou sous l'horizon ne prend pas de temps.

## Détail des nuages <!-- #cloud-detail -->

Avec les nuages volumétriques : le détail des formes des nuages.

À tous les niveaux, des bourgeonnements creusent et gonflent la surface des nuages, avec des plis plus sombres entre eux.

- **Bas :** une seule densité, égale dans toute la couche de nuages.
- **Moyen** (par défaut) : des nuages épais et des nuages minces ; une couverture nuageuse aux parties plus denses et plus légères.
- **Élevé :** aussi les nuages d'orage en tours sous de larges enclumes.
- **Très élevé :** aussi les bourgeonnements qui se font de l'ombre entre eux, plus de pas à travers le nuage et la lumière que le sol renvoie d'en bas.
- **Ultra :** aussi la lumière diffusée maintes fois à l'intérieur du nuage, selon sa densité à cet endroit : le cœur épais des nuages est un peu plus clair et plus doux.

**Coût :** les niveaux supérieurs ajoutent des lectures de texture pour chaque pixel de ciel, et Très élevé et Ultra font un quart de pas en plus à travers les nuages. Ultra ne coûte pour ainsi dire pas plus que Très élevé.

À partir d'Élevé, un cumulonimbus se compose d'un haut corps central qui descend vers des épaules plus basses, avec des dômes et des surplombs le long de ses flancs, et d'une enclume de fibres peignées par le vent, d'où pendent des poches. Ses tours vivent leur propre vie : quand l'orage arrive, un amas bas jaillit en 12 secondes environ, sa tête s'enfle plus que sa tige, et une enclume s'étale au sommet. Quand il est passé, elles se dissipent en 15 secondes environ : l'enclume s'amincit, la tour s'affaisse et s'élargit, des trous s'ouvrent et ses bords s'effilochent en lambeaux. Leurs ombres au sol suivent. Tout cela se déroule selon le temps du jeu et s'arrête donc quand la partie est en pause.

> wkbai : avant cette version, Ultra était ce que Très élevé est aujourd'hui.

## Nuages sur deux étages <!-- #two-levels-of-cloud -->

Avec les nuages volumétriques. Activé : des troupeaux de petits nuages flottent plus haut que la base plate des grands amas, si bien que les nuages bas se tiennent à deux hauteurs. Une couche fermée et un orage restent d'un seul tenant. Désactivé : tous les nuages bas ont leur base à la même hauteur. Les [niveaux de qualité](quality.md) l'activent à partir de Très élevé ; vous pouvez le changer sans perdre votre niveau. **Coût :** environ 0,1 à 0,3 ms.

## Dessin accéléré des nuages <!-- #faster-cloud-drawing -->

Avec les nuages volumétriques, la [qualité des nuages](#cloud-quality) sur Élevé ou Ultra et les [ombres des nuages](#cloud-shadows) activées ; grisé sinon. Activé (par défaut) : chaque image redessine un quart des pixels des nuages et reprend les autres des images précédentes. Désactivé : chaque image les redessine tous. Désactivez-le si les nuages bavent ou scintillent, par exemple lors de rotations très rapides. Aucun niveau de qualité ne le change, et vous pouvez le changer sans perdre votre niveau. **Coût :** avec beaucoup de nuages en vue, le ciel et ses nuages prennent environ 3 ms par image sur Élevé et 4 ms sur Ultra quand il est activé, environ 7,6 et 11,2 ms quand il est désactivé (1280 x 720, Radeon RX 6900 XT).

## Nuages vus d'en haut <!-- #clouds-from-above -->

Avec les nuages volumétriques ; désactivé par défaut, et aucun niveau de qualité ne le change. Désactivé : les nuages s'effacent quand la caméra monte à travers eux, et le terrain reste dégagé pour jouer. Activé : quand la caméra est au-dessus des nuages, vous les voyez d'en haut, étendus sur le terrain, avec les collines devant eux. C'est prévu pour les captures d'écran et les films, car les nuages cachent le terrain et tout ce qui s'y trouve. **Coût :** environ 5 à 8,5 ms par image tant que la caméra est au-dessus des nuages, rien tant qu'elle est au-dessous.

## Effets de la météo et des saisons <!-- #weather-and-season-effects -->

La part de la météo qui est dessinée, quand la partie a les [saisons et la météo](../../ui/frontend/skirmish/weather.md#seasons-and-weather) :

- **Bas :** un tiers de la pluie et de la neige.
- **Moyen :** deux tiers ; de la neige sur les toits et les modèles, des modèles mouillés plus sombres.
- **Élevé** (par défaut) : tout ; des traces de pas dans la neige et la boue.
- **Ultra :** encore moitié plus de pluie et de neige, et davantage de traces, qui durent plus longtemps.

Les crues, la neige et la glace au sol et la lumière du jour et de la nuit sont dessinées à tous les niveaux : elles font partie du jeu, ce n'est pas de la décoration. **Coût :** surtout pour le processeur, sous une forte pluie ou une neige abondante.

## Qualité de la neige <!-- #snow-quality -->

L'aspect de la neige au sol :

- **Bas :** de simples plaques blanches.
- **Moyen** (par défaut) : des plaques plus douces qui restent couvrantes jusque très loin, plus bleues là où la neige est mince.
- **Élevé :** aussi le soleil qui scintille dans la neige.
- **Ultra :** sur les bâtiments, les arbres et les unités aussi, la neige se dépose selon le relief même des surfaces : sur le dessus des briques et des pierres, les arêtes de l'écorce et les feuilles tournées vers le haut ; et quand elle s'épaissit, elle remplit les creux de ce qui regarde vers le ciel.

**Coût :** très faible jusqu'à Élevé ; Ultra coûte un peu plus sur les modèles enneigés (quelques lectures de texture de plus par pixel).

## Qualité de la glace <!-- #ice-quality -->

L'aspect de l'eau gelée :

- **Bas :** un simple gris-bleu.
- **Moyen** (par défaut) : éclairée, reflétant le ciel, avec des fissures.
- **Élevé :** aussi un éclat lustré, du givre scintillant et des bulles prises dans la glace.

Sur Moyen et Élevé, la glace est d'un blanc gris pâle, éclairée comme le terrain dégagé autour d'elle. Quand il y a de la neige, une fine poudre couvre la glace, avec des congères plus larges, et la glace peu profonde le long des rives disparaît sous la neige.

Les trous que l'artillerie ouvre dans la glace ([briser la glace](../../mechanics/seasons-weather.md#breaking-the-ice)) apparaissent à tous les niveaux comme des plaques brisées et des glaçons à la dérive, sous un éclairage plat sur Bas.

**Coût :** très faible.

## Surfaces mouillées par la pluie <!-- #wet-surfaces-in-rain -->

L'aspect mouillé du sol et de tout ce qu'il porte, sous la pluie et jusqu'à ce qu'il ait séché :

- **Désactivé :** le sol et les modèles mouillés sont seulement plus sombres.
- **Bas :** ils brillent aussi : le sol, les bâtiments, les unités et les brins d'herbe reflètent le ciel et le soleil.
- **Élevé** (par défaut) : aussi des flaques sur les sols plutôt plats, où les gouttes de pluie dessinent des ronds.

## Arcs-en-ciel <!-- #rainbows -->

Activé (par défaut) : un arc-en-ciel peut apparaître à l'opposé du soleil quand celui-ci est bas et brille pendant que la pluie tombe ou vient de tomber.

## Air tremblant pendant les canicules <!-- #heat-shimmer-in-a-heatwave -->

Activé (par défaut) : pendant une canicule, l'air au loin tremble très légèrement le jour.

> wkbai : l'original a un ciel peint et une ombre de nuages qui défile, que garde le niveau Original. Tout le reste de cette page est propre à wkbai.
