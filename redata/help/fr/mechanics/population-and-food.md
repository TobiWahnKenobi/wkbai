---
title: Nourriture, population et entretien
order: 30
translation-of: adbd4673bdd7
---

# Nourriture, population et entretien <!-- #food-population-and-upkeep -->

Les soldats mangent. Chaque unité militaire a une **consommation de nourriture** (la plupart des fantassins 1, la cavalerie et les engins de siège 2, les prêtres et les grandes créatures davantage ; les paysans et la milice 0). Vos fermiers fournissent du **ravitaillement**. Tant qu'il couvre la consommation, tout va bien ; sinon, vos réserves de nourriture s'épuisent et, une fois vides, vos soldats ont faim.

## Le ravitaillement <!-- #the-food-support -->

Ravitaillement = **4 + le nombre de fermiers au travail × le ravitaillement par fermier**.

| Recherche (à la [maison des guildes](../buildings/guildhall-stone.md)) | Ravitaillement par fermier |
|---|---|
| aucune | 4 |
| [Charrue lourde](../upgrades/heavy-plough.md) | 6 |
| [Harnais de cheval](../upgrades/horse-harness.md) | 10 |
| [Rotation des cultures](../upgrades/crop-rotation.md) | 15 |

Un fermier ne compte que tant qu'il exécute la tâche Cultiver (le trajet de livraison compris). La barre de nourriture, en haut de l'écran, compare la consommation au ravitaillement.

## La pénalité d'entretien <!-- #the-upkeep-penalty -->

Deux choses se produisent dès que votre armée mange un peu trop :

1. **La nourriture est taxée à la livraison.** Chaque chargement de nourriture que livre un paysan est amputé de la part consommation ÷ ravitaillement. Avec une armée qui mange la moitié de votre ravitaillement, les fermiers rapportent la moitié de leur nourriture ; au niveau du ravitaillement ou au-dessus, ils ne rapportent rien. (Quand vous dépassez le ravitaillement, un « 0 » s'affiche au-dessus des paysans qui livrent.)
2. **Les réserves fondent.** Toutes les 3,1 secondes, si la consommation dépasse le ravitaillement, un dixième du manque est prélevé sur vos réserves de nourriture.

Une petite armée bien nourrie coûte donc peu ; une armée proche de votre ravitaillement dévore l'essentiel de votre récolte.

## La famine <!-- #starving -->

Quand les réserves de nourriture sont vides et que la consommation dépasse toujours le ravitaillement :

- toutes les 3,1 secondes, les soldats qui mangent perdent des points de vie : un dixième du manque en tout, réparti sur autant d'entre eux que vaut le manque (une armée à 20 au-dessus de son ravitaillement blesse 20 soldats de 0,1 chacun) ;
- seules souffrent les unités qui ont plus d'un dixième de leurs points de vie, et **la famine ne tue jamais** : une unité s'arrête à 1 point de vie ;
- le remède : plus de fermiers, la recherche agricole, moins de soldats, ou de la nourriture reçue en tribut.

Former une unité qui vous ferait dépasser votre ravitaillement affiche un avertissement sur son bouton, mais ne vous en empêche pas.

## La limite de population <!-- #the-population-limit -->

- **Ce qui compte :** tous les personnages que vous possédez, y compris ceux en garnison dans des bâtiments et ceux transportés par des navires (mais pas les membres de l'armée fantôme). Les paysans comptent comme les soldats.
- **La limite** se règle dans le salon (200 par défaut, jusqu'à 10 000 dans wkbai). Une fois atteinte, la formation attend : la file d'un bâtiment patiente jusqu'à ce qu'une place se libère.
- **Les généraux IA** de niveau Conscrit ont la moitié de la limite de l'humain, les vétérans les trois quarts ; ceux d'élite ont la limite entière ([adversaires IA](ai-opponents.md)).
- **En campagne,** la limite augmente avec les provinces que vous conquérez ([campagne](campaign.md)).

![La barre de nourriture et la population en haut de l'écran, avec une armée au-dessus de son ravitaillement](shot:mech-food-support)

> **wkbai.** En hiver, avec les saisons de wkbai activées, les champs sont en jachère et le ravitaillement par fermier est réduit (la moitié pendant un hiver doux, un quart pendant un hiver normal, rien pendant un hiver rude). Une ville vit alors de la nourriture qu'elle a mise de côté. Voir [saisons et météo](seasons-weather.md#fields-in-winter).
