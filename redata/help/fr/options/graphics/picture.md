---
title: Image
order: 70
translation-of: e0ecfa935d24
---

# Image <!-- #picture -->

Les couleurs de la scène 3D, comme sur un téléviseur. L'interface (menus, panneaux, texte) n'en est pas affectée. **Coût :** aucun, à part celui, faible, de l'aspect HDR.

![Graphismes > Image](shot:options-picture)

## Exposition <!-- #exposure -->

La quantité de lumière que prend l'image, comme avec un appareil photo : de 0,25 à 4, 1 par défaut. Au-dessous de 1, la scène s'assombrit ; au-dessus de 1, elle s'éclaircit.

## Luminosité <!-- #brightness -->

Éclaircit ou assombrit toutes les couleurs d'autant : de -0,5 à 0,5, 0 par défaut.

## Contraste <!-- #contrast -->

Écarte les couleurs du gris moyen ou les en rapproche : de 0,25 à 2, 1 par défaut.

## Saturation <!-- #saturation -->

La force des couleurs : de 0 (noir et blanc) à 2 (deux fois plus vives), 1 par défaut.

## Aspect HDR <!-- #hdr-look -->

Activé (par défaut) : le jour, l'image gagne un peu en contraste (Contraste cinéma) et en couleur (Vibrance), et sa luminosité suit ce que vous regardez (Adaptation visuelle). La nuit, rien ne change. Désactivé : aucun des trois, quels que soient leurs propres réglages. **Coût :** très faible.

Activé ou non, les couleurs vives gardent leur teinte en s'approchant du blanc au lieu de se délaver, et les hautes lumières se fondent doucement dans le blanc.

## Vibrance <!-- #vibrance -->

Avec « Aspect HDR » activé : renforce les couleurs ternes plus que les couleurs vives, de 0 à 1, 0,35 par défaut.

## Contraste cinéma <!-- #filmic-contrast -->

Avec « Aspect HDR » activé : le contraste de l'image en plein jour, de 0 (aucun) à 2, 1 par défaut. Il est plus faible sous les nuages et sous la pluie, et nul la nuit, pour que les scènes sombres ne se perdent pas dans le noir ; quand une grande partie de la vue est presque blanche (un ciel nuageux, le soleil), il s'atténue aussi.

## Adaptation visuelle <!-- #eye-adaptation -->

Avec « Aspect HDR » activé (réglage activé au départ) : comme le fait l'œil, l'image s'éclaircit un peu quand vous regardez quelque chose de sombre (une forêt) et s'assombrit quand vous regardez quelque chose de clair, en une ou deux secondes, le jour seulement. Elle se retient quand une grande partie de la vue est presque blanche, pour que le ciel ne soit pas brûlé.

## Température des couleurs et teinte <!-- #colour-temperature-and-tint -->

La balance des blancs, comme sur un appareil photo, sans changer la luminosité de l'image. **Température des couleurs (froid – chaud) :** de -1, plus bleu, à 1, plus chaud (plus de rouge et de jaune), 0 par défaut. **Teinte (vert – magenta) :** de -1, plus vert, à 1, plus magenta, 0 par défaut.

## Ombres, tons moyens et hautes lumières <!-- #shadows-midtones-and-highlights -->

Chacun de -1 à 1, 0 par défaut. **Ombres :** au-dessus de 0, les parties les plus sombres s'éclaircissent ; au-dessous de 0, elles s'approfondissent. **Tons moyens :** le milieu de l'image plus clair ou plus sombre, sans toucher au noir ni au blanc. **Hautes lumières :** les parties les plus claires plus ou moins lumineuses.

## Vignettage <!-- #vignette -->

Les coins de l'image plus sombres, comme à travers un vieil objectif : de 0 (aucun, par défaut) à 1.

## Grain de pellicule <!-- #film-grain -->

Un grain fin qui bouge sur l'image, surtout dans les tons moyens, comme sur de la pellicule : de 0 (aucun, par défaut) à 1.

## Rayons de lumière <!-- #light-shafts -->

La clarté des rayons de soleil entre les ombres des nuages, avec [Nuages](sky-weather.md#clouds) sur Rayons de lumière ou Volumétriques : de 0 (aucun) à 4, 1 par défaut.

## Réinitialiser l'image <!-- #reset-picture -->

Remet les réglages de l'image à leurs valeurs par défaut : exposition, luminosité, contraste, saturation, vibrance, contraste cinéma, température des couleurs et teinte, ombres, tons moyens et hautes lumières, vignettage, grain de pellicule et rayons de lumière, ainsi que le [seuil et l'intensité du halo](effects.md#bloom-threshold). Les réglages à activer ou désactiver (Aspect HDR, Adaptation visuelle, Sortie HDR) restent comme ils sont ; le bouton [Par défaut](../index.md#default) de la page, lui, les remet aussi. Annuler revient en arrière, comme pour tout changement.

## Sortie HDR (HDR10) <!-- #hdr-output-hdr10 -->

Désactivé (par défaut). Activé : l'image est envoyée à l'écran en HDR10 ; le soleil sur l'eau, les feux et les parties les plus claires du ciel brillent plus que le blanc de l'interface, jusqu'au pic de l'écran. Il faut le [moteur de rendu Direct3D 12](../system.md#renderer) et un écran que Windows utilise en HDR (paramètres d'affichage de Windows : **Utiliser HDR**) ; sinon, la sortie reste désactivée, et le [journal](../../troubleshooting.md#the-log) dit pourquoi. Prend effet après un redémarrage.

## Blanc papier HDR et pic HDR <!-- #hdr-paper-white-and-hdr-peak -->

Avec « Sortie HDR » activé. **Blanc papier HDR (nits) :** la luminosité du blanc, celui de l'interface et le blanc ordinaire de la scène : de 80 à 500, 200 par défaut. Augmentez-la dans une pièce claire. **Pic HDR (nits, 0 : celui de l'écran) :** la luminosité maximale des hautes lumières, jusqu'à 4000 ; 0 (par défaut) prend le pic annoncé par l'écran, 1000 s'il n'en annonce aucun.

> wkbai : l'original n'a aucun réglage de l'image ; ceux-ci sont propres à wkbai. Même sans l'aspect HDR, les endroits très clairs sont plus doux que dans l'original, qui les coupe net au blanc.
