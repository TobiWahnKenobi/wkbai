---
title: Graphismes
order: 10
translation-of: 878012fd0942
---

# Graphismes <!-- #graphics -->

L'onglet Graphismes compte dix pages. Ensemble, elles décident jusqu'où vous voyez, de l'aspect du ciel, de la lumière, de l'eau et du sol, et de la finition de l'image. La première, Qualité, règle la plupart des autres d'un seul coup.

| Page | Ce qu'elle règle |
|---|---|
| [Qualité](quality.md) | La qualité graphique dans son ensemble (Original, Bas, Moyen, Élevé, Très élevé, Ultra), et le test de performances qui trouve la plus élevée que votre ordinateur affiche avec fluidité |
| [Vue et brouillard](view-fog.md) | Jusqu'où vous voyez, le brouillard de distance, le brouillard au bord de la carte, l'angle de vue |
| [Ciel et météo](sky-weather.md) | Le ciel, les nuages, la quantité de pluie et de neige dessinée, la neige et la glace, les arcs-en-ciel |
| [Ombres et lumière](shadows-light.md) | Les ombres des bâtiments et des unités, les ombres en ray tracing, la lumière des feux et du ciel, la lumière indirecte, l'occlusion ambiante |
| [Eau](water.md) | L'aspect de l'eau, le courant des rivières, les cascades, les reflets |
| [Terrain et herbe](terrain-grass.md) | La forme et le lustre du sol, le pays au-delà du bord de la carte, l'herbe |
| [Modèles](models.md) | L'éclairage des bâtiments et des unités |
| [Image](picture.md) | Exposition, luminosité, contraste, saturation |
| [Anticrénelage](anti-aliasing.md) | Contours lissés, mise à l'échelle, netteté, filtrage des textures |
| [Effets](effects.md) | Halo lumineux, flou de mouvement, effet maquette |

## Le moteur de rendu amélioré <!-- #the-enhanced-renderer -->

La plupart des effets propres à wkbai (nuages volumétriques, nouvelle eau, herbe, tessellation, lumière du ciel et des feux, ray tracing, effets sur l'image finie) ont besoin du moteur de rendu amélioré, activé par défaut (`enhancedGraphics` dans le [fichier de paramètres](../config-file.md#enhancedgraphics)). Sans lui, le jeu est dessiné comme l'original le dessine, et ces paramètres sont sans effet.

## Ce qui coûte le plus <!-- #what-costs-the-most -->

Les durées d'image ci-dessous ont été mesurées en 1920 x 1080 sur une Radeon RX 6900 XT ; une carte graphique plus lente paie davantage, mais dans les mêmes proportions.

- **Qualité des nuages** sur Élevé ou Ultra : avec beaucoup de nuages en vue, le ciel et ses nuages prennent environ 3 ms par image sur Élevé et 4 ms sur Ultra, contre 1 ms sur Bas (mesurés en 1280 x 720 ; une image plus grande coûte plus). C'est l'un des postes les plus lourds.
- **Eau** et **Cascades :** environ 0,6 ms par image sur Élevé et 0,9 ms sur Ultra de plus qu'avec Original, sur une vue avec une grande rivière et une cascade.
- **Anticrénelage** AMD FSR 3.1 en pleine résolution : environ 0,5 ms ; avec la mise à l'échelle FSR 3.1, l'image est au contraire calculée plus vite.
- **Reflets en ray tracing :** environ 0,3 à 0,4 ms. Les ombres en ray tracing coûtent environ 5 à 6 ms de plus que la carte d'ombres qu'elles remplacent, mais donnent moins de travail au processeur ([Ombres en ray tracing](shadows-light.md#ray-traced-shadows)).
- **Lumière indirecte** (GI dynamique) sur Bas ou Élevé : 0,1 à 0,3 ms.
- **Étendre la carte :** presque rien par image, mais la création du lointain prend des secondes au chargement d'une carte : quelques secondes sur Moyen et Élevé, jusqu'à environ 12 secondes sur Ultra (moins une fois qu'il est gardé sur le disque).
- La plupart des autres paramètres (herbe, brouillard, arcs-en-ciel, réglages de l'image, éclairage des modèles) coûtent trop peu pour être mesurés.

## Sur un ordinateur plus lent <!-- #on-a-slower-computer -->

Le plus rapide : choisissez une [qualité graphique](quality.md#graphics-quality) plus basse, ou laissez le [test de performances](quality.md#benchmark) en choisir une. Pour garder vos propres réglages, baissez d'abord ceux-ci, dans cet ordre :

1. **Mise à l'échelle** sur Qualité ou Équilibré ([Anticrénelage](anti-aliasing.md#upscaling-amd-fsr)) : le plus grand gain pour la plus petite perte.
2. **Qualité des nuages** sur Bas, ou **Nuages** sur Rayons de lumière ([Ciel et météo](sky-weather.md)).
3. **Eau** sur Moyen ou Bas ([Eau](water.md#water)).
4. **Lumière indirecte** désactivée, **Effets de la météo et des saisons** sur Bas.
5. **Distance de l'herbe** et **Densité de l'herbe** réduites ([Terrain et herbe](terrain-grass.md)).

Si vous êtes parti de Très élevé ou d'Ultra, essayez aussi une [distance d'affichage](view-fog.md#view-distance) plus courte et [Étendre la carte](terrain-grass.md#extend-map) sur Près ou Désactivé : ces deux niveaux montrent le pays bien au-delà de la carte.

## Ray tracing <!-- #ray-tracing -->

Les **Ombres en ray tracing**, les **Reflets de l'eau en ray tracing** et le niveau Ultra des **Reflets sur les bâtiments et les unités** ont besoin d'une carte graphique capable de tracer des rayons depuis ses shaders (ray tracing 1.1 de DirectX 12, ou l'équivalent dans Vulkan). Sans une telle carte, ils reviennent à la méthode ordinaire et ne coûtent rien.
