---
title: Terrain
order: 10
translation-of: 0eb738fafb71
---

# Terrain <!-- #terrain -->

Le mode **Terrain** modèle le sol : collines, vallées, rampes, plateaux et creux que remplissent les lacs.

Choisissez un outil, puis maintenez le bouton gauche sur le sol et déplacez la souris. Le pinceau est rond. Il agit le plus fort en son centre et faiblit vers son bord, si bien que les collines sont arrondies.

## Élever <!-- #raise -->

Soulève le sol sous le pinceau, un peu plus à chaque instant où vous maintenez le bouton.

## Abaisser <!-- #lower -->

Enfonce le sol sous le pinceau. Abaissez le sol pour creuser la cuvette d'un lac ([Eau](water.md)).

## Lisser <!-- #smooth -->

Rapproche chaque point du sol de la hauteur de ses voisins. Servez-vous-en pour arrondir des arêtes vives, adoucir une pente que des unités doivent gravir ou fondre une zone surélevée dans le terrain qui l'entoure.

## Aplanir <!-- #flatten -->

Amène le sol sous le pinceau à la hauteur où vous avez commencé le trait. Commencez au sommet d'une colline et peignez vers l'extérieur pour former un plateau, ou commencez dans une vallée pour tailler un chemin plat. Les bâtiments et les fermes demandent un sol plan.

## Rayon (m) <!-- #radius-m -->

La taille du pinceau : de 5 à 100 mètres (20 au départ). Une case mesure 5 m de large ; un rayon de 20 m couvre donc environ 8 cases de large.

## Intensité <!-- #strength -->

La rapidité du pinceau : de 1 à 100 (20 au départ). Pour **Élever** et **Abaisser**, c'est le nombre de paliers de hauteur par seconde au centre du pinceau. Pour **Lisser** et **Aplanir**, c'est la vitesse à laquelle le sol se rapproche de la hauteur visée.

## Hauteurs fines <!-- #fine-heights -->

Activé au départ. Le sol peut alors prendre n'importe quelle hauteur entre les paliers de la carte, ce qui donne des pentes régulières.

- **Désactivé :** le pinceau travaille par paliers entiers, comme les cartes du jeu d'origine.
- **Où elles sont conservées :** la partie fine de chaque hauteur va dans un fichier propre à wkbai, à côté de la carte (`.wkbmap`). Le jeu d'origine ne lit que les paliers entiers de la carte ; il voit donc vos collines légèrement arrondies vers le bas.

## Ce qui se passe après un trait <!-- #what-happens-after-a-stroke -->

- **L'eau se répand de nouveau :** les lacs inondent le nouveau sol. Un creux que vous creusez à côté d'un lac se remplit s'il est plus bas que l'eau.
- **Les objets se posent sur le nouveau sol :** les bâtiments, les unités et les arbres de la zone modifiée montent ou descendent avec lui.
- **Annuler** défait le trait entier ([Annuler et rétablir](index.md#undo-and-redo)).

## Conseils <!-- #tips -->

- **Les hauteurs sont des paliers :** la carte en compte 256 entiers. L'échelle d'une carte fixe la hauteur d'un palier : la même intensité donne donc des collines plus hautes sur certaines cartes que sur d'autres.
- **Les pentes raides arrêtent les unités :** elles restent bloquées sur un sol très escarpé. Laissez des rampes vers chaque plateau que les armées doivent atteindre, et lancez [Vérifier](saving.md#check) pour vous assurer que chaque départ peut rejoindre les autres par voie de terre.
- **La hauteur compte au combat :** les unités placées plus haut voient plus loin, ce qui donne plus de portée aux archers. Une colline près du centre vaut la peine qu'on se batte pour elle.
- **La bande de bordure :** les pinceaux atteignent aussi la bande de terrain qui entoure la zone jouable. Personne n'y joue ; c'est la toile de fond. Avec [Étendre la carte](help:option/extendMap), wkbai prolonge le pays au-delà à partir de cette bande.
