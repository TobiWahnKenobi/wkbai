---
title: Ressources
order: 10
translation-of: 218611af4635
---

# Ressources <!-- #resources -->

La barre du haut montre trois réserves : la **nourriture**, les **matériaux** et l'**or**. Tout ce que vous formez, construisez ou recherchez est payé avec elles. Les paysans récoltent les matières premières dans la nature et les rapportent ; seul compte ce qui arrive dans un bâtiment de stockage.

![Comment les ressources arrivent dans vos réserves](../../img/mechanics/resource-flow.svg)

## Les quatre ressources <!-- #the-four-goods -->

| Ressource | D'où elle vient | Remarques |
|---|---|---|
| **Nourriture** | [Fermes](../buildings/standard-farm.md), un fermier chacune | Ce que rapporte une ferme dépend du sol sous elle (ci-dessous). Les données du jeu ne connaissent ni pêche ni chasse pour vos réserves. |
| **Matériaux** (bois) | Arbres : de 95 à 300 de bois chacun | Un paysan coupe 1 de bois par coup. Un arbre abattu a disparu pour de bon. |
| **Pierre** | Affleurements rocheux : de 10 à 200 de pierre chacun | La pierre n'est pas une réserve à part : chaque pierre livrée ajoute **2 matériaux**. |
| **Or** | Gisements d'or (de 10 à 200 d'or), [boutiques](../buildings/shop-stone.md), [marchands](../units/merchant.md), tribut | Un filon rapetisse à mesure qu'on l'exploite et disparaît une fois vide. |

**Réserves de départ.** Le salon les fixe : par défaut 500 de nourriture, 500 de matériaux et 200 d'or. *Ress. aléatoires* (Désactivé, Bas, Moyen, Élevé ; Moyen par défaut) retire au début les affleurements rocheux et les gisements d'or propres à la carte et en répartit de nouveaux : quelques-uns près du manoir de chaque joueur et d'autres sur toute la carte, d'autant plus nombreux que le réglage est élevé. Désactivé garde ceux de la carte. Les arbres ne changent jamais. (Placer des affleurements sur vos propres cartes : [le mode Objets de l'éditeur de cartes](../ui/editor/objects.md#tips).) En campagne, vous commencez avec ce que votre profil emporte ([campagne](campaign.md)).

## Les fermes et le sol <!-- #farms-and-the-ground -->

Une ferme tire sa fertilité du sol où elle se dresse, une fois pour toutes, au moment où elle est placée :

| Sol | Ferme | Nourriture par coup de houe |
|---|---|---|
| fertile | Ferme fertile | 1,5 |
| ordinaire | Ferme ordinaire | 1 |
| aride | Ferme aride | 0,5 |

Un seul paysan à la fois travaille dans une ferme. Un fermier augmente aussi votre **ravitaillement** tant qu'il travaille, ce qui compte plus que la nourriture elle-même : voir [nourriture, population et entretien](population-and-food.md).

## Porter et livrer <!-- #carrying-and-delivering -->

- **Le chargement.** Un paysan porte au plus **10** d'une ressource, puis marche jusqu'au lieu de livraison le plus proche. Un paysan qui a prié dans une église porte **12** ou plus, au moins jusqu'à son prochain jour de repos ([les paysans et leur travail](peasants-and-work.md#church-and-maypole)).
- **Où livrer.**
  - Le **manoir** (plus tard donjon, château ou palais) et un **[entrepôt](../buildings/warehouse-stone.md)** mettent les marchandises directement dans vos réserves.
  - Un **[village](../buildings/village-wood.md)** les garde dans ses propres réserves. Une [charrette](../units/cart.md) (jusqu'à 500) les emporte ensuite au manoir. Un nouveau village demande une charrette au manoir le plus proche dès qu'il est terminé.
- **Des moulins en chemin.** Un fermier qui passe à moins de 40 m d'un [moulin à vent](../buildings/windmill.md) en allant livrer double son chargement ; un bûcheron fait de même près d'une [scierie](../buildings/sawmill.md). Les recherches *Moulin à vent perfectionné* et *Scierie perfectionnée* portent cet effet à ×2,5.
- **La nourriture perd son entretien.** À la livraison, elle est réduite de la part que mange votre armée. Voir [la pénalité d'entretien](population-and-food.md#the-upkeep-penalty).

## L'or <!-- #gold -->

- **L'extraction** donne 1 d'or par coup dans un filon.
- **Les boutiques.** Un paysan qui tient une boutique change des matériaux en or : chaque cycle prend 1 unité de matériaux dans vos réserves et produit 0,28 d'or. Avec une [banque](../buildings/bank.md) à moins de 60 m de son chemin, l'or vaut 1,5 fois plus. Une boutique s'arrête quand vous n'avez plus de matériaux.
- **Le commerce.** Les [marchands](../units/merchant.md) transportent des marchandises entre un [comptoir](../buildings/trading-post.md) et votre ville. Plus le comptoir est loin de leur lieu de livraison, plus chaque voyage rapporte d'or.
- **Le tribut** d'un autre joueur arrive aussitôt ([diplomatie](diplomacy.md#tributes)).

## Sacs et pertes <!-- #sacks-and-losses -->

- **Les sacs.** Un village ou une charrette détruits avec des marchandises les laissent au sol sous forme de sacs. N'importe quel paysan (ou un chariot de ravitaillement) peut ramasser un sac et le livrer, le vôtre comme celui de l'ennemi.
- **Résidence détruite.** Vos réserves sont réparties entre vos résidences. Quand un ennemi en détruit une, vous perdez vos réserves divisées par (le nombre de ces bâtiments + 1), et l'ennemi les gagne.

## Où voir tout cela <!-- #where-to-see-it -->

La barre du haut montre les trois réserves et la barre de nourriture ; le panneau d'activité des paysans, au-dessus de la minicarte, montre combien de paysans font chaque tâche. Voir [la barre du haut](../ui/hud/top-bar.md) et [l'activité des paysans](../ui/hud/peasant-activity.md).

![La barre du haut avec la nourriture, les matériaux et l'or, et un paysan qui porte du bois](shot:mech-resources-topbar)

> **wkbai.** Avec les saisons de wkbai activées, les champs ne donnent rien en hiver, et les fermiers qui hivernent à l'intérieur ajoutent un petit bonus au bois et à l'or ([saisons et météo](seasons-weather.md), [les paysans la nuit et en hiver](peasant-lodging.md)).
