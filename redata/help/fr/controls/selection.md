---
title: Sélectionner
order: 30
translation-of: f289b9a1ba96
---

# Sélectionner <!-- #selecting -->

Ce que vous sélectionnez reçoit vos ordres. Son [panneau de sélection](../ui/hud/selection-panel.md) et ses [boutons d'ordre](../ui/hud/command-panel.md) s'affichent en bas à gauche.

## Cliquer <!-- #clicking -->

- **Clic** sur une de vos unités ou un de vos bâtiments : lui seul est sélectionné.
- **Maj + clic :** l'ajoute à la sélection. (Maj + clic sur un élément déjà sélectionné l'y laisse.)
- **Clic sur le sol :** plus rien n'est sélectionné.
- Placer le curseur sur quelque chose que vous ne pouvez pas sélectionner (un ennemi, un arbre) l'affiche quand même dans le panneau de sélection, tant que rien n'est sélectionné.

## Tous ceux du même type <!-- #all-of-a-kind -->

Prenez toutes les unités d'un même type **à moins de 25 m** de celle sur laquelle vous cliquez :

- **Double clic** sur une unité : toutes celles de son type à proximité.
- **Certains soldats** (quand les données du jeu le prévoient) fonctionnent à l'inverse : un **simple** clic prend tous ceux de leur type à proximité, un double clic celui-là seulement.
- **Un clic sélectionne toutes les unités** ([option](help:option/singleClickSelectsAll), activée au départ) : désactivez-la, et un simple clic prend toujours une seule unité, un double clic toujours toutes celles de son type.

> wkbai : l'original parle des unités « aux alentours » ; wkbai entend par là 25 m autour de l'unité cliquée, qu'elles soient à l'écran ou non.

## Sélection au cadre <!-- #box-selection -->

![Un cadre de sélection tracé autour d'un groupe d'archers](shot:controls-box-select)

Appuyez sur le bouton gauche au-dessus du sol et faites glisser : un cadre blanc suit la souris. Quand vous relâchez, tout ce qui est à vous et dont le centre se trouve dans le cadre est **ajouté**. Sans Maj, la pression a déjà vidé la sélection et vous n'obtenez que le contenu du cadre ; avec Maj, vous l'ajoutez à ce que vous aviez.

## Ce qui peut être sélectionné ensemble <!-- #what-can-be-selected-together -->

Le jeu met sans cesse de l'ordre dans la sélection :

- seuls restent **vos propres** unités et bâtiments ; les ennemis et ce qui est neutre ne peuvent pas être sélectionnés ;
- dès qu'une unité est sélectionnée, **les bâtiments en sortent** : un cadre autour d'une ville et de ses paysans sélectionne les paysans ;
- un soldat en **formation** représente sa formation : c'est elle qui est sélectionnée ;
- il n'y a **aucune limite** de nombre.

## Groupes <!-- #control-groups -->

| Touches | Effet |
|---|---|
| **Ctrl + 1 ... 9, 0** (ou Ctrl + Pavé num. 1 ... 9) | Enregistre la sélection dans ce groupe, à la place de son contenu |
| **1 ... 9, 0** (ou Pavé num. 1 ... 9) | Sélectionne de nouveau ce groupe |
| Le même chiffre **deux fois** en moins de 0,4 seconde | Déplace aussi la caméra au milieu du groupe |

Les unités perdues entre-temps n'y figurent plus. Pavé num. 0 n'est pas un groupe : cette touche tourne la caméra.

## Touches de sélection <!-- #selection-keys -->

Une touche par sorte de chose ; une nouvelle pression passe à la suivante, en commençant par la plus proche de la caméra. La caméra s'y rend et un anneau blanc la signale sur la minicarte. Appuyer entre-temps sur une autre de ces touches fait repartir du début.

| Touche | Sélectionne |
|---|---|
| **V** | Un village |
| **I** | Un paysan inactif |
| **X** | Un prêtre, un évêque, un inquisiteur, un druide, une succube, une grande prêtresse ou un sapeur |
| **B** | Une caserne (ou une salle des guerriers) |
| **L** | Une écurie |
| **K** | Un bâtiment économique |
| **M** | Votre manoir, donjon, château ou palais |
| **Z** | Un bâtiment en feu |
| **N** | Un éclaireur ou un espion |
| **C** | Un chariot de ravitaillement |
| **T** | Un comptoir |
| **Y** | Une tour ou un fort |
| **U** | Un port |
| **J** | Un lieu digne d'intérêt (seulement montré, pas sélectionné) |

Les listes viennent des données du jeu (ses définitions « Hot Key ») ; un mod peut donc changer ce que choisit chaque touche.

## Par activité <!-- #by-activity -->

Les tubes de l'[activité des paysans](../ui/hud/peasant-activity.md) sélectionnent tous les paysans qui font un même travail : cliquez sur l'icône de ferme, et tous vos fermiers sont sélectionnés.

> wkbai : les unités de l'original répondent de vive voix quand on les sélectionne ; wkbai ne joue pas encore ces voix.
