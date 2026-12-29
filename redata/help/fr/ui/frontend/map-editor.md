---
title: Éditeur de cartes
order: 90
parent: ui/frontend/editors
translation-of: 161771be06bf
---

# Éditeur de cartes <!-- #map-editor -->

Choisissez une carte à modifier. Elle s'ouvre en pause, avec la fenêtre de [l'éditeur de cartes](../editor/index.md) à côté : hauteurs, textures du sol, eau, objets et joueurs. Ce que vous créez est enregistré comme une nouvelle carte dans votre dossier personnel, puis apparaît dans cette liste et dans le salon d'escarmouche. La carte que vous avez ouverte n'est jamais modifiée.

![La liste des cartes de l'éditeur de cartes](shot:frontend-editlevels)

Vous découvrez l'éditeur ? [Créer une carte d'escarmouche](../editor/make-a-map.md) vous guide pas à pas.

## La liste des cartes <!-- #the-list-of-maps -->

Toutes les cartes jouables : les cartes d'escarmouche sous la forme « Quatre pics (2) » (le nom, puis le nombre de joueurs), puis les provinces de la campagne Kingmaker sous leur nom, puis les cartes enregistrées avec l'éditeur, sous leur propre nom. L'éditeur enregistre chaque carte dans un [dossier de carte](../editor/map-format.md), qui figure à la fin de la liste sous son nom entier (« 2 Player Green Vale »). Une carte enregistrée au format de l'original dont le nom commence par le nombre de joueurs figure au contraire parmi les cartes d'escarmouche, sous la forme « Green Vale (2) ». Les didacticiels et les niveaux de l'histoire ne sont pas dans la liste. Un clic sélectionne une carte ; un double clic l'ouvre.

L'éditeur ne peut ni ajouter ni retirer de joueurs : choisissez donc une carte qui en a autant que vous en voulez sur la vôtre.

## Modifier <!-- #edit -->

Ouvre la carte sélectionnée dans l'éditeur. Un double clic sur une carte fait de même.

## Retour <!-- #back -->

Revient à l'écran [Éditeurs](editors/index.md). Échap fait de même.

## Conseils <!-- #tips -->

- Sur une carte ouverte d'ici, **F8** ([`mapEditor`](help:key/mapEditor)) masque l'éditeur et le réaffiche. Dans les autres parties, F8 ne fait rien.
- Les modes, les outils et les touches de l'éditeur sont décrits dans [l'éditeur de cartes](../editor/index.md).
- L'éditeur n'est pas disponible en multijoueur.

> wkbai : le jeu d'origine n'a pas d'éditeur de cartes intégré. Il ne sait pas lire les dossiers de carte de wkbai, mais [Exporter pour l'original](../editor/saving.md#export-for-the-original) transforme votre carte en fichiers qu'il lit ; il ne voit alors que des hauteurs arrondies au pas entier et les 63 premiers lacs.
