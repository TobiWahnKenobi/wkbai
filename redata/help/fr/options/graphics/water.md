---
title: Eau
order: 40
translation-of: 52b1f4ee4c04
---

# Eau <!-- #water -->

Les mers, les lacs et les rivières, et les cascades et les chutes là où les rivières tombent.

![Graphismes > Eau](shot:options-water)

## Eau <!-- #water -->

Comment l'eau est dessinée. Un clic passe au niveau suivant.

- **Original :** l'eau de l'original : deux couches de la texture d'eau de la carte qui défilent l'une sur l'autre.
- **Désactivé :** une couleur unie.
- **Très bas :** la texture d'eau avec des vagues qui ondulent et le scintillement du soleil.
- **Bas :** aussi le ciel qui s'y reflète (avec les [nuages volumétriques](sky-weather.md#clouds), également les formes mêmes des nuages et les cellules orageuses, sur les lacs, la mer et la glace ; se désactive avec [Reflets des nuages dans l'eau](#clouds-in-the-water)), une eau plus sombre là où elle est profonde, les ombres des nuages, de l'écume le long des rives, des aspects différents pour les rivières et la mer, et de courts reflets du paysage.
- **Moyen :** la haute mer comme sur Élevé, mais sur une surface plate, avec des reflets plus longs.
- **Élevé** (par défaut) : la surface elle-même bouge avec les vagues, avec de l'écume sur les crêtes et dans le ressac. Demande une carte graphique capable de tessellation ; sans elle, l'eau est celle de Moyen.

  Les moutons suivent le vent : aucun jusqu'à une petite brise, de plus en plus nombreux quand il forcit, plus nombreux sur les 150 derniers mètres avant une rive vers laquelle courent les vagues et plus rares au large. Une crête qui se brise est blanche en son milieu, avec derrière elle un réseau de filets d'écume déchirés. Sa clarté suit la lumière : elle ne luit donc pas la nuit.
- **Très élevé :** entre Élevé et Ultra.
- **Ultra :** des vagues plus fines plus loin au large, et les reflets les plus longs. Douze vagues de longueurs sans rapport entre elles courent autour de la direction du vent, si bien qu'aucun motif ne se répète.

**Coût :** sur une vue avec une grande rivière et une cascade, Original a pris 4,8 ms par image, Élevé 5,4 et Ultra 5,7 (eau et cascades ensemble, Radeon RX 6900 XT) ; les vagues d'Ultra sont devenues depuis environ un tiers plus rapides. Le premier démarrage d'une nouvelle version de wkbai peut prendre plusieurs minutes avec l'eau sur Ultra, le temps que son shader soit préparé pour votre carte graphique ; les démarrages suivants se servent de celui qui a été enregistré.

**La mer lointaine :** avec [Étendre la carte](terrain-grass.md#extend-map), la mer au-delà du bord de la carte a des vagues et une rugosité qui suivent la force et la direction du vent, jusqu'à l'horizon : par temps calme, elle reflète la terre ; par vent fort, le reflet se brise. L'eau proche s'y fond avec la distance : il n'y a donc ni bord ni rectangle là où la carte finit, et l'eau lointaine ne devient pas un miroir.

## Courant des rivières <!-- #flowing-rivers -->

Avec « Eau » sur Bas ou plus ; activé par défaut. Les rivières coulent vers l'aval au lieu d'onduler sur place, en suivant les rivières de la carte. **Coût :** aucun de mesurable. Le calcul du courant prend un instant au chargement d'une carte aux nombreuses rivières.

## Cascades <!-- #waterfalls -->

Les cascades et les chutes là où tombent les rivières peintes, ainsi que les rapides, les chutes et les cascades des rivières en pente d'un dossier de carte ([rivières avec de l'eau](../../ui/editor/map-format.md#the-land-from-a-plan)) :

Les rapides sont dessinés comme de l'eau qui coule : des têtes blanches, des filets d'écume dans le sens du courant et des langues d'eau claire entre eux.

- **Désactivé :** aucune (l'original n'en a pas non plus).
- **Bas :** la nappe d'eau qui tombe et les petites chutes.
- **Moyen :** aussi de l'écume sur l'eau en contrebas et un peu de brume.
- **Élevé** (par défaut) : aussi la vue à travers la nappe, qui se déchire en filets de plus en plus rapides dans leur chute, davantage de brume et d'embruns. La nappe transparente demande « Eau » sur Bas ou plus.
- **Ultra :** les détails les plus fins, une nappe qui ondoie, des ronds qui s'élargissent à son pied, toute la brume et tous les embruns.

**Coût :** compris dans celui de l'eau ci-dessus ; seulement quand une cascade est en vue.

## Reflets de l'eau en espace écran <!-- #screen-space-water-reflections -->

Avec « Eau » sur Bas ou plus ; activé par défaut. L'eau reflète le paysage, les bâtiments et les unités qui la dominent, dans la mesure où ils sont à l'écran. Désactivé : elle ne reflète que le ciel (et les reflets en ray tracing, s'ils sont activés).

## Reflets de l'eau en ray tracing <!-- #ray-traced-water-reflections -->

Avec « Eau » sur Bas ou plus ; désactivé par défaut. En traçant des rayons, l'eau reflète les bâtiments, les arbres et les unités même quand ils sont hors de l'écran ou cachés. Les reflets en espace écran montrent toujours le paysage. Demande une carte graphique avec ray tracing ; voir [Graphismes](index.md#ray-tracing). **Coût :** environ 0,3 à 0,4 ms, dont la plus grande part pour construire à chaque image la scène que parcourent les rayons. Avec « Ombres en ray tracing » activé aussi, les deux ensemble coûtent moins, puisque la carte d'ombres n'est plus dessinée.

## Reflets des nuages dans l'eau <!-- #clouds-in-the-water -->

Avec « Eau » sur Bas ou plus et les nuages volumétriques ; activé par défaut. Les lacs, la mer et la glace reflètent les formes mêmes des nuages et les tours d'un orage, qui dérivent avec les nuages dans le ciel ; les vagues les brisent. Désactivé : l'eau ne reflète que les couleurs du ciel, grisées uniformément selon la couverture nuageuse. **Coût :** environ 0,1 ms.

> wkbai : l'eau de l'original est le niveau Original. Tout ce qui va au-delà, le courant et les cascades sont propres à wkbai.
