---
title: Modèles
order: 60
translation-of: 76b73a577845
---

# Modèles <!-- #models -->

L'éclairage des bâtiments, des unités, des arbres et des décors.

![Graphismes > Modèles](shot:options-models)

## Reflets brillants des modèles <!-- #model-highlights -->

Désactivé par défaut. Activé : les modèles sont éclairés point par point au lieu de sommet par sommet comme dans l'original, avec l'éclat du soleil sur les parties brillantes : le métal, la pierre mouillée, le verre. Les modèles et les textures qui apportent leurs propres cartes de surface (comme les mods HD) ne montrent tous leurs détails qu'avec ce réglage. **Coût :** quelques lectures de texture de plus par pixel de modèle ; faible.

## Reflets sur les bâtiments et les unités <!-- #reflections-on-buildings-and-units -->

Avec « Reflets brillants des modèles » : ce que reflètent les surfaces brillantes.

- **Bas** (par défaut) : le ciel et le sol.
- **Élevé (espace écran) :** aussi ce qui se trouve autour d'elles à l'écran.
- **Ultra (+ ray tracing) :** l'espace écran comme sur Élevé, et aussi ce qui se trouve hors de l'écran, en traçant des rayons. Demande une carte graphique avec ray tracing ; sans elle, le résultat est celui d'Élevé.

**Coût :** faible sur Bas ; Élevé et Ultra ajoutent une passe sur tout l'écran, Ultra aussi des rayons.

## Détail de surface des modèles <!-- #model-surface-detail -->

Avec « Reflets brillants des modèles » : pour les textures sans carte de surface propre, la force avec laquelle leurs parties claires et sombres apparaissent comme de petites bosses : de 0 (plat) à 8, 2 par défaut.

## Relief par parallaxe (modèles) <!-- #parallax-occlusion-mapping-models -->

Avec « Reflets brillants des modèles » : donne un vrai relief aux textures des modèles HD, comme les joints entre les briques et le veinage des planches, avec leurs propres petites ombres. Il faut des textures avec des cartes de hauteur, comme celles des modèles HD ([cartes de matériaux](../../mechanics/mods.md)).

- **Désactivé**.
- **Bas :** moins de pas par rayon.
- **Élevé** (par défaut) : l'aspect qu'avaient les modèles avant ce réglage.

**Coût :** faible : environ 0,05 ms sur une vue de plusieurs bâtiments HD, sur Élevé.

## Profondeur de la parallaxe (modèles) <!-- #parallax-depth-models -->

Avec « Relief par parallaxe (modèles) » activé : la profondeur du relief, de 0 à 4 fois sa profondeur réelle (1 par défaut, jusqu'à 6 cm ; 4 donne 24 cm). Au zoom habituel du jeu, la profondeur réelle déplace la surface de moins d'un pixel : on voit donc surtout les ombres du relief ; augmentez-la pour en voir davantage. **Coût :** aucun.

## Lumière ambiante des modèles <!-- #model-ambient-light -->

La lumière qui atteint les modèles de tous les côtés, de 0 à 1. Par défaut 0,38, comme dans l'original. Des valeurs plus élevées éclaircissent les côtés à l'ombre.

## Soleil sur les modèles <!-- #model-sunlight -->

La force avec laquelle le soleil éclaire les modèles, de 0 à 1,5. Par défaut 0,78, comme dans l'original.

> wkbai : l'original éclaire les modèles sommet par sommet, avec les deux valeurs « Lumière ambiante des modèles » et « Soleil sur les modèles ». L'éclat, les reflets et le détail de surface sont propres à wkbai.
