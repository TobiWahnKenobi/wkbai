---
title: Ombres et lumière
order: 30
translation-of: ae94f15125e2
---

# Ombres et lumière <!-- #shadows-and-light -->

Les ombres du soleil et l'autre lumière qui tombe sur le pays : celle des feux, celle du ciel et celle que renvoient le sol et les murs.

![Graphismes > Ombres et lumière](shot:options-lighting)

## Ombres des bâtiments <!-- #building-shadows -->

Activé (par défaut) : les bâtiments et les arbres projettent des ombres au soleil. Désactivé : aucune, et les réglages d'ombres qui en dépendent sont grisés.

wkbai donne aussi une ombre au soleil aux objets immobiles qui n'en ont pas dans l'original : les ruines et les bâtiments détruits (ceux du cercle de pierres aussi), les affleurements rocheux, les gisements d'or, les épaves, les arbres abattus, les pierres, les souches, les portails, l'observatoire, la boutique en pierre, la taverne rurale, le socle de la statue, le mannequin d'entraînement, le chariot de ravitaillement brisé et les géants.

## Lumière dans les ombres des bâtiments <!-- #light-in-building-shadows -->

Avec « Ombres des bâtiments » : la lumière qui reste dans les ombres, de 0 (noir) à 1 (aucune ombre). Par défaut 0,71, comme dans l'original.

## Ombres des murs <!-- #wall-shadows -->

Avec « Ombres des bâtiments » ; activé par défaut. Les murs et les palissades projettent aussi des ombres. L'original ne leur en donne pas.

## Détail des ombres des bâtiments <!-- #building-shadow-detail -->

Avec « Ombres des bâtiments » : la netteté des ombres.

- **Original** (par défaut) : comme dans l'original.
- **Élevé :** deux fois plus fines.
- **Très élevé :** quatre fois plus fines.

La carte d'ombres plus fine prend effet à la prochaine carte. **Coût :** plus de mémoire graphique et un peu plus de temps pour dessiner les ombres.

## Ombres des personnages <!-- #character-shadows -->

Activé (par défaut) : les unités projettent des ombres. Dans wkbai, les poules, les moutons, les charrettes, les paysans aux champs et les écuyers en projettent aussi ; l'original ne leur en donne pas.

## Vraies ombres des personnages <!-- #real-character-shadows -->

Avec « Ombres des personnages » et « Ombres des bâtiments » ; activé par défaut. Les unités projettent des ombres à leur vraie forme, qui bougent avec elles, au lieu de la tache ronde et sombre que l'original place sous chacune.

## Ombres en ray tracing <!-- #ray-traced-shadows -->

Avec « Ombres des bâtiments » ; désactivé par défaut. Les ombres que le soleil donne aux bâtiments, aux arbres et aux unités sont tracées rayon par rayon au lieu d'être tirées d'une carte d'ombres : elles sont donc exactes à toute distance et jamais en escalier. Demande une carte graphique avec ray tracing ; voir [Graphismes](index.md#ray-tracing). **Coût :** moins de travail qu'avant pour le processeur, mais plus pour la carte graphique : dans le test de performances de wkbai, environ 5 à 6 ms de temps de carte graphique de plus par image que la carte d'ombres qu'elles remplacent (10 ms en tout au lieu de 4,4, Radeon RX 6900 XT). Là où c'est le processeur qui freine le jeu, comme sur cette machine de test, le jeu tourne quand même plus vite ; sur une carte graphique plus faible, il peut tourner plus lentement.

## Ombres de contact <!-- #contact-shadows -->

Activé (par défaut) : les petites ombres là où les pieds des unités, les clôtures et les murs touchent le sol, que les ombres ordinaires sont trop grossières pour montrer. **Coût :** faible.

## Ombres des arbres au sol <!-- #tree-ground-shadows -->

Activé à partir de Bas (désactivé avec Original). La carte d'ombres du soleil ne couvre qu'une certaine étendue devant la caméra ; les arbres plus lointains restaient donc sans ombre. Avec ce réglage, chacun d'eux reçoit une ombre douce au sol, au pied et du côté opposé au soleil pour la cime, aussi sombre que les ombres ordinaires, qui apparaît en fondu là où celles-ci s'arrêtent. Ne sert pas avec les [ombres en ray tracing](#ray-traced-shadows), qui donnent déjà une ombre à chaque arbre. **Coût :** faible.

## Lumière des feux <!-- #light-from-fires -->

Activé (par défaut) : les feux éclairent le sol et les modèles autour d'eux : bâtiments en flammes, flèches enflammées, sorts de feu, jusqu'à 16 à la fois. Avec [Feu](#fire) sur Bas ou Élevé, la lumière est plus orangée, vacille et ondoie avec les flammes ; sur Élevé, elle est aussi plus forte et porte d'autant plus loin que le bâtiment est endommagé. Des feux proches les uns des autres partagent une seule lumière plus grande, un arbre en feu éclaire une zone plus large, et les fenêtres éclairées gardent leur lumière à côté d'un grand feu. Le jour, le soleil l'emporte sur la lumière des feux ; la nuit, elle est plus forte. Beaucoup de feux rapprochés n'éclairent pas le sol davantage que quelques-uns.

## Feu <!-- #fire -->

L'aspect des feux.

- **Original :** les images de flammes du jeu d'origine.
- **Bas :** des flammes dessinées qui montent et vacillent, enfoncées dans le bâtiment qui brûle au lieu d'être posées devant lui, avec de la suie qui s'éclaircit et se dissipe en montant, et une colonne de fumée au-dessus d'un bâtiment en feu.
- **Élevé** (par défaut) : les flammes de Bas, en plus fin, avec une lueur autour de chaque feu, une colonne de fumée plus épaisse et l'air chaud qui tremble au-dessus.

Sur Bas et Élevé, les flammes penchent et dérivent avec le [vent](../../mechanics/seasons-weather.md#wind), et un arbre en feu dégage une seule colonne de fumée. La [lumière des feux](#light-from-fires) est plus orangée, vacille et ondoie avec les flammes. Bas et Élevé ont besoin du moteur de rendu amélioré ; sans lui, les feux ont l'aspect d'Original. Ce feu n'est qu'une affaire d'aspect : il ne change rien au jeu, et les enregistrements restent les mêmes.

## Lumière du ciel <!-- #light-from-the-sky -->

Activé (par défaut) : le paysage et les modèles sont éclairés par les couleurs du ciel à proportion de ce qu'ils en voient ; les vallées, les espaces entre les maisons et les côtés à l'ombre sont donc plus sombres et teintés par le ciel ; là où le ciel est caché, la lumière du soleil renvoyée par le sol prend le relais. Désactivé : la règle simple de l'original, qui garde chaque pente au moins un peu éclairée. **Coût :** environ 0,3 ms.

## Lumière indirecte (GI dynamique) <!-- #bounced-light-dynamic-gi -->

Avec « Lumière du ciel ». La lumière du soleil, de la lune, du ciel et des feux rebondit sur le sol et les bâtiments vers ce qui les entoure, dans la couleur de ce qui l'a renvoyée.

- **Désactivé** (par défaut) : seulement le simple rebond de « Lumière du ciel ».
- **Bas :** sur le sol et les bâtiments, une fois.
- **Élevé :** sur les unités aussi, deux fois, et recueillie de plus loin.
- **Ultra :** comme Élevé, et la nuit les fenêtres éclairées, les feux et les lampes des bâtiments donnent une vraie lumière, de l'endroit où ils se trouvent et dans leur couleur.

**Coût :** Bas environ 0,1 ms, Élevé environ 0,2 à 0,3 ms ; la lumière des fenêtres d'Ultra ajoute quelques centièmes.

## Force de la lumière indirecte <!-- #bounced-light-strength -->

Avec « Lumière indirecte » activé : la force du rebond, de 0 à 3, 1 par défaut.

## Force de la lumière des fenêtres (Ultra) <!-- #window-light-strength-ultra -->

Avec « Lumière indirecte » sur Ultra : la force de la lumière des fenêtres, des feux et des lampes, de 0 à 3, 1 par défaut, en plus de celle du rebond.

## Portée des lumières nocturnes <!-- #night-light-distance -->

Jusqu'à quelle distance du point que vous regardez porte la lumière des fenêtres, des lampes, des torches et des feux, de 100 à 600, 240 par défaut. Les lumières brillent à pleine force jusqu'à 70 % de cette distance, puis s'estompent ; elles apparaissent et disparaissent donc en douceur quand vous vous déplacez. Une portée plus grande coûte un peu plus avec « Lumière indirecte » sur Ultra.

## Brume météorologique (dans l'air) <!-- #weather-haze-air-fog -->

Activé (par défaut) : la brume au loin suit le temps qu'il fait. L'air sec et pur après la pluie laisse voir loin ; une journée d'été humide ou chaude est plus brumeuse ; la pluie, la neige et la bruine rapprochent la vue, surtout une forte pluie et un blizzard ; la poussière d'une sécheresse rend l'air chaud et trouble ; et par un matin de brume, le brouillard repose dans les vallées. Les nuages lointains et le lointain se fondent dans la même brume, qui prend dans chaque direction la couleur du ciel, plus claire vers le soleil. Le ciel lui-même devient plus laiteux dans l'air brumeux. Désactivé : le brouillard comme avant, à la même distance par tous les temps. Sans effet quand « Sans brouillard » ou « Distances de brouillard perso » est activé, ou dans une partie où [le jour et la nuit et les saisons](../../ui/frontend/skirmish/weather.md) sont tous deux désactivés dans le salon.

- **Coût :** très faible.

## Bancs de brouillard (types de brouillard) <!-- #fog-banks-kinds-of-fog -->

Activé (à partir d'Élevé) : dans une partie où les [Types de brouillard](../../ui/frontend/skirmish/weather.md#kinds-of-fog) sont activés dans le salon, le brouillard matinal, la brume de mer et les nuages sur les collines sont dessinés là où ils se trouvent, en bancs qui ont un sommet. Désactivé : un mince brouillard bas sur toute la carte tient lieu de brouillard matinal et de brume de mer, et les nuages sur les collines ne sont pas dessinés. Les règles sont les mêmes dans les deux cas : on voit moins loin là où se trouve le brouillard, dessiné ou non. Demande « Brume météorologique » ; avec [Sans brouillard](view-fog.md#fog-off) ou [Distances de brouillard perso](view-fog.md#own-fog-distances) activé, aucun de ces brouillards n'est dessiné.

- **Coût :** faible, et aucun tant qu'il n'y a pas de tel brouillard.

## Occlusion ambiante <!-- #ambient-occlusion -->

Activé (par défaut) : les coins, le sol au pied des bâtiments et les espaces entre les objets sont un peu plus sombres, comme à la lumière réelle. **Coût :** faible.

## Force de l'occlusion ambiante <!-- #ambient-occlusion-strength -->

Avec « Occlusion ambiante » activé : de combien ces endroits s'assombrissent, de 0 (pas du tout) à 1, 0,7 par défaut. Sa portée se règle dans le [fichier de paramètres](../config-file.md#ssaoradius).

> wkbai : l'original a les ombres des bâtiments (au niveau de détail Original, sans les murs), les ombres rondes des unités et son propre éclairage simple. Le reste de cette page est propre à wkbai.
