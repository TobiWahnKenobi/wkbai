---
title: Qualité
order: 5
translation-of: 0b266d7eb5c8
---

# Qualité <!-- #quality -->

La première page des graphismes. Un seul choix règle les graphismes dans leur ensemble, de l'aspect du jeu d'origine à tout ce que wkbai sait dessiner ; le test de performances trouve le niveau le plus élevé que votre ordinateur affiche avec fluidité.

![Graphismes > Qualité](shot:options-preset)

## Qualité graphique <!-- #graphics-quality -->

Six niveaux. Chacun règle les paramètres des autres pages graphiques (la distance d'affichage et le brouillard, l'eau, les nuages, la lumière, les ombres, l'herbe, le terrain, les effets et l'anticrénelage) pour qu'ils aillent ensemble :

| | Original | Bas | Moyen | Élevé | Très élevé | Ultra |
|---|---|---|---|---|---|---|
| [Distance d'affichage](view-fog.md#view-distance) | 350 (celle de l'original) | 500 | 700 | 1000 | 5000 | Toute la carte |
| [Brouillard](view-fog.md) | Celui de l'original | À partir de la moitié | À partir de la moitié | À partir de 60 % | À partir de 70 % | Aucun sur la carte |
| [Brume météorologique](shadows-light.md#weather-haze-air-fog) | Désactivé | Activé | Activé | Activé | Activé | Activé |
| [Bancs de brouillard](shadows-light.md#fog-banks-kinds-of-fog) | Désactivé | Désactivé | Désactivé | Activé | Activé | Activé |
| [Eau](water.md#water) | Original | Bas | Moyen | Élevé | Très élevé | Ultra |
| [Cascades](water.md) | Désactivé | Bas | Moyen | Élevé | Élevé | Ultra |
| [Nuages](sky-weather.md) | Original | Ombres mouvantes | Volumétriques | Volumétriques | Volumétriques | Volumétriques |
| Qualité / détail des nuages | - | - | Bas / Moyen | Moyen / Élevé | Élevé / Très élevé | Ultra / Ultra |
| [Nuages sur deux étages](sky-weather.md#two-levels-of-cloud) | - | - | Désactivé | Désactivé | Activé | Activé |
| Feu | Original | Bas | Bas | Élevé | Élevé | Élevé |
| Effets de la météo et des saisons | Bas | Bas | Moyen | Élevé | Élevé | Ultra |
| Qualité de la neige / de la glace | Bas / Bas | Bas / Bas | Moyen / Moyen | Moyen / Moyen | Élevé / Élevé | Ultra / Élevé |
| Surfaces mouillées par la pluie | Désactivé | Désactivé | Bas | Élevé | Élevé | Élevé |
| Éclairage des modèles | Par sommet (original) | Par pixel, lumière du ciel | Par pixel, lumière du ciel | Par pixel, lumière du ciel | Par pixel, lumière du ciel | Par pixel, lumière du ciel |
| Lumière du ciel / lumière indirecte | Désactivé / Désactivé | Désactivé / Désactivé | Activé / Désactivé | Activé / Bas | Activé / Élevé | Activé / Ultra |
| Reflets sur les bâtiments et les unités | Bas | Bas | Bas | Élevé | Élevé | Ultra (ray tracing) |
| Ombres et reflets de l'eau en ray tracing | Désactivé | Désactivé | Désactivé | Désactivé | Désactivé | Activé |
| Détail des ombres des bâtiments | Original | Original | Original | Élevé | Très élevé | Très élevé |
| Ombres des murs, vraies ombres des personnages | Désactivé | Murs | Les deux | Les deux | Les deux | Les deux |
| Ombres de contact | Désactivé | Désactivé | Désactivé | Activé | Activé | Activé |
| Ombres des arbres au sol | Désactivé | Activé | Activé | Activé | Activé | Activé |
| Herbe (densité, distance) | Désactivé | Désactivé | 1,5 ; 60 | 3 ; 80 | 4 ; 120 | 6 ; 200 |
| Arbres dans le vent | Désactivé | Balancement | Balancement et feuilles | Balancement et feuilles | Balancement et feuilles | Balancement et feuilles |
| Tessellation du terrain | Désactivé | Désactivé | Bas | Moyen | Moyen | Élevé |
| Parallaxe (terrain / modèles) | Désactivé / Désactivé | Désactivé / Désactivé | Désactivé / Bas | Désactivé / Élevé | Moyen / Élevé | Élevé / Élevé |
| [Étendre la carte](terrain-grass.md) | Désactivé | Désactivé | Désactivé | Près | Loin | Horizon, détail Ultra |
| Textures, arbres et ombres des arbres du lointain | - | - | - | - | Activé | Activé |
| Occlusion ambiante, halo lumineux | Désactivé | Désactivé | Activé | Activé | Activé | Activé |
| [Anticrénelage](anti-aliasing.md#anti-aliasing) | Désactivé | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Filtrage anisotrope | Désactivé | 4x | 8x | 16x | 16x | 16x |
| Arcs-en-ciel, lumière des feux, lumière à travers les feuilles | Désactivé | Activé | Activé | Activé | Activé | Activé |
| Portée des lumières nocturnes | 240 | 240 | 240 | 240 | 300 | 400 |
| [Aspect HDR](picture.md#hdr-look), Fresnel du sol | Désactivé | Activé | Activé | Activé | Activé | Activé |

La ligne « Brouillard » indique où commence le brouillard de distance, en part de la distance où il finit. Dans une partie où [le jour et la nuit ou les saisons](../../ui/frontend/skirmish/weather.md) sont activés dans le salon, la brume météorologique prend sa place, et le brouillard de distance n'est plus qu'une courte bande avant la fin de la vue.

**Original** est l'aspect du jeu d'origine : sa distance d'affichage et son brouillard, son eau, son feu et ses ombres de nuages, pas d'aspect HDR, des modèles éclairés à leurs sommets comme dans l'original, pas d'herbe et pas d'effets sur l'image finie.

**Ultra** montre ce que wkbai sait faire : presque tous les paramètres au maximum, toute la carte en vue et le pays jusqu'à l'horizon, sans brouillard de distance. Il ne reste que la [brume du temps qu'il fait](shadows-light.md#weather-haze-air-fog) : par temps clair, vous voyez jusqu'à l'horizon ; la pluie, la neige et la brume rapprochent la vue. (Pour voir à travers elles aussi, activez [Sans brouillard](view-fog.md#fog-off).) Au premier chargement d'une carte, la création de son lointain demande jusqu'à environ 12 secondes de plus ; ensuite, il vient du disque. Ultra a besoin d'une carte graphique avec [ray tracing](index.md#ray-tracing) pour ses ombres et ses reflets en ray tracing ; sans elle, il garde les ombres et les reflets de Très élevé et tout le reste d'Ultra.

Si vous changez ensuite l'un de ces paramètres sur une autre page, la qualité affiche **Personnalisé** : vos propres réglages. Choisir à nouveau un niveau les règle tous une nouvelle fois.

La distance d'affichage, le brouillard, la brume météorologique, l'aspect HDR et le Fresnel du sol sont eux aussi réglés par le niveau, mais vous pouvez les changer sans le perdre : la page indique alors, par exemple, que vous jouez sur Élevé **avec vos propres distance d'affichage et brouillard**. Les bancs de brouillard peuvent eux aussi être changés sans perdre le niveau ; la page ne le mentionne pas.

Un niveau ne touche pas à ce qui est affaire de goût ou d'écran : les curseurs de l'[image](picture.md), l'angle de vue, la mise à l'échelle, le flou de mouvement et l'effet maquette, la V-sync et le mode d'affichage.

**Quand le changement prend effet :** aussitôt, sauf le **détail des ombres des bâtiments** et le **filtrage anisotrope**, qui prennent effet à la prochaine carte, et **Étendre la carte**, dont le pays est créé quand vous cliquez sur OK (cela prend quelques secondes).

**Après une mise à jour**, un niveau peut correspondre à d'autres réglages qu'avant. Les paramètres enregistrés sur un niveau y sont adaptés au démarrage de wkbai et restent à ce niveau ; vos propres distance d'affichage, brouillard et aspect HDR sont gardés. Vos propres réglages (Personnalisé) ne sont jamais changés. Si une mise à jour rend Ultra plus lourd, cette page vous l'indique une fois : si le jeu est alors trop lent, Très élevé est le choix plus léger.

## Au premier démarrage <!-- #on-the-first-start -->

Au tout premier démarrage, avec un fichier de paramètres neuf, wkbai choisit un niveau pour votre carte graphique et l'inscrit dans le fichier de paramètres (`graphicsPresetChosen` note lequel et pourquoi). Il ne change jamais des réglages que vous avez déjà faits. Les règles :

- **Puce graphique intégrée** (au processeur) : Bas ; les plus puissantes (comme les Radeon 780M et 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max et Ultra) : Moyen.
- **Une carte graphique**, selon sa propre mémoire : moins de 3 Go, Bas ; moins de 6 Go, Moyen ; moins de 10 Go, Élevé ; au-delà, Très élevé. Une carte sans ray tracing (d'une génération antérieure) reçoit au plus Élevé.
- **Ultra** uniquement pour la GeForce RTX 5090 (la carte de bureau ; sa version pour portables reçoit Très élevé). Toutes les autres cartes démarrent au plus sur Très élevé : Ultra, c'est à vous de le choisir.
- Une carte que wkbai ne reconnaît pas : Moyen.

Ces règles ne sont qu'une première estimation ; le test de performances ci-dessous mesure votre propre ordinateur.

## Test de performances <!-- #benchmark -->

Trouve le niveau le plus élevé que votre ordinateur affiche avec fluidité. Lancez-le depuis les options du menu principal avec le bouton **Test de perf.** (en cours de partie, il est grisé) : il quitte l'écran des options, en annulant les changements que vous n'avez pas enregistrés avec OK, et joue une courte scène : le niveau d'origine *4 Peaks* en pause, dont la caméra fait une fois le tour.

Il essaie les niveaux l'un après l'autre à partir de Bas, quelques secondes chacun, pendant qu'une fenêtre indique lequel et où il en est (**Annuler** l'arrête). Avant Très élevé et Ultra, l'image peut rester figée plusieurs secondes, le temps de créer leur lointain. Il s'arrête au premier niveau qui manque l'objectif : **60 images par seconde pour 95 % des images**, à la résolution de votre fenêtre, la V-sync étant désactivée pendant le test. Si même Bas le manque, il essaie Original. Il affiche ensuite la durée d'image de chaque niveau et propose le plus élevé qui a tenu l'objectif :

- **Accepter** règle la qualité graphique sur ce niveau et l'enregistre.
- **Annuler** laisse vos paramètres exactement comme ils étaient. Rien n'est enregistré pendant le test ; fermer wkbai ou quitter la scène les laisse donc intacts aussi.

L'écran des options s'ouvre ensuite de nouveau sur cette page.

Le détail des ombres des bâtiments et le filtrage anisotrope ne changent qu'avec la prochaine carte ; le test les mesure donc tels que vous les avez réglés. La mise à l'échelle dépend de vous elle aussi : si elle est activée, tous les niveaux sont mesurés avec elle, et un niveau plus élevé peut tenir l'objectif.

Vous pouvez fixer un autre objectif dans le [fichier de paramètres](../config-file.md) : `"benchmarkTargetFps": 30` (de 20 à 360) pour 30 images par seconde, ou 144 pour un écran rapide.
