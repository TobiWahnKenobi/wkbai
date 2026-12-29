---
title: Prier pour la vertu
order: 10
translation-of: 6b2a9147fb8a
---

# Prier pour la vertu

<!-- gen:icon -->
![Prier pour la vertu](game:interface/icons/sic_pray.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Un homme d'Église prie dans une [cathédrale](../buildings/cathedral-stone.md) pour remplir plus vite sa piété, la réserve qui paie les Actes de Dieu de l'[évêque](../units/bishop.md). Auprès d'une [statue de l'Archange](../buildings/michael-statue.md) qui accomplit son rite [Invoquer l'Archange](../upgrades/sacrifice-for-michael.md), les prières font venir l'Archange plus tôt.

## Fonctionnement <!-- #how-it-works -->

- **Donner l'ordre :** faites un clic droit sur votre cathédrale ou celle d'un allié, ou sur une statue de l'Archange pendant son rite, après avoir sélectionné un [prêtre](../units/priest.md), un [évêque](../units/bishop.md) ou un [inquisiteur](../units/inquisitor.md) (le curseur de prière s'affiche). Dans un bâtiment qui forme des hommes d'Église, le bouton y envoie chaque nouvel arrivant (voir [Les nouvelles unités d'un bâtiment](../controls/orders.md#a-buildings-new-units)).
- **Portée :** il se tient juste à côté du bâtiment.
- **Effet :** toutes les 1,1 s, il ajoute de la piété : un prêtre 0,3, un évêque 0,6, un inquisiteur 1. Auprès de la statue, la même quantité fait avancer le rite.
- **Limites :** le nombre d'hommes d'Église en prière dans un même bâtiment n'est pas limité. Les prières ne comptent plus tant que la barre est pleine ; l'homme d'Église reste là jusqu'à ce que vous lui donniez un autre ordre.
- **Coût :** aucun.

## Piety <!-- #piety -->

Les Actes de Dieu ([Visions](inflict-vision.md), [Cécité](inflict-blindness.md), [Peste](inflict-plague.md), [Fimbulvetr](inflict-fimblewinter.md), [Tremblement de terre](inflict-earthquake.md), [Foudre](inflict-lightning.md), [Colère du Ciel](inflict-firestorm.md) et [Absinthe](inflict-wormwood.md)), que déchaîne l'évêque, se paient avec la piété de toutes vos cathédrales et de celles de vos alliés réunies. Chaque cathédrale paie sa part du coût, en proportion de ce qu'elle contient.

- **D'elle-même :** une cathédrale ne gagne aucune piété tant que vous n'avez pas recherché la [croisade](../upgrades/crusade.md). Ensuite, chacune gagne 1,4 toutes les 1,9 s (environ 44 par minute).
- **Ce qu'elle contient :** 100 au départ, 400 après la croisade, 1000 après la [chasse aux sorcières](../upgrades/malleus-maleficarum.md), 1200 dès qu'une [statue de l'Archange](../buildings/michael-statue.md) est construite.
- **Prières :** les hommes d'Église ajoutent de la piété en plus, et ils peuvent remplir une cathédrale même avant la croisade, jusqu'à ses 100 premiers points.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Inquisiteur](../units/inquisitor.md), [Prêtre](../units/priest.md), [Évêque](../units/bishop.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Trois prêtres en prière ajoutent à peu près autant que ce que la cathédrale gagne d'elle-même.
- Avant la croisade, la prière est le seul moyen de remplir une cathédrale, et 100 points de piété sont exactement le prix des [Visions](inflict-vision.md).
