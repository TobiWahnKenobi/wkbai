---
title: Formation et recherche
order: 65
translation-of: c2d4a624e5a9
---

# Formation et recherche <!-- #training-and-research -->

## Former des unités <!-- #training-units -->

Sélectionnez un bâtiment et cliquez sur le bouton d'une unité dans le panneau de commandes ([panneau de commandes](../ui/hud/command-panel.md)).

- **Le prix est payé au clic.** Chaque clic ajoute une unité à la file derrière les autres. Annuler une unité en attente (cliquez sur son icône dans la file) rend le prix entier.
- **États du bouton :**
  - allumé : vous pouvez la former maintenant ;
  - gris : vous n'en avez pas encore les moyens, ou vous êtes à votre limite de population ; la formation commence dès que c'est possible ;
  - fantôme : il vous manque un bâtiment ou une recherche (l'infobulle dit lequel), ou votre [allégeance](alignment.md) l'exclut ;
  - avec un avertissement : la former ferait dépasser votre ravitaillement à votre armée ([nourriture et entretien](population-and-food.md)). Vous pouvez tout de même la former.
- **Temps de formation.** Une unité grandit dans son bâtiment jusqu'à avoir tous ses points de vie, à un rythme constant : une grande unité prend donc plus de temps qu'une petite. La barre de progression du bâtiment le montre.
- **La limite de population** suspend la file tant que vous l'avez atteinte ([population](population-and-food.md#the-population-limit)).
- **Point de ralliement.** Avec le bâtiment sélectionné, faites un clic droit sur le sol (ou sur un arbre, une ferme, une mine ou un mannequin d'entraînement) : les nouvelles unités s'y rendent et commencent la tâche, s'il y en a une.

## La recherche <!-- #research -->

Certains bâtiments proposent des **recherches** (appelées aussi améliorations) au lieu d'unités. Une recherche s'achète une fois par joueur et vaut ensuite pour toutes vos unités, y compris celles que vous formez plus tard.

- Cliquez sur son bouton ; le prix est payé aussitôt et la barre du bâtiment se remplit, d'un cran par seconde, jusqu'à la fin. Un gong retentit quand elle est terminée.
- Si le bâtiment est détruit avant la fin de la recherche, elle peut être relancée ailleurs.
- L'infobulle du bouton indique l'effet de la recherche. Les pages des [améliorations](../upgrades/index.md) les énumèrent toutes.

## Armures et armes <!-- #armour-and-weapons -->

La [forge](../buildings/blacksmith.md) améliore les armures et les armes de chaque classe en trois niveaux. Chaque niveau multiplie l'attaque ou l'armure de la classe :

| Niveau | Multiplicateur | Donné par |
|---|---|---|
| 1 | ×1,15 | la forge elle-même |
| 2 | ×1,3 | un [monastère](../buildings/monastery.md), un [bosquet sacré](../buildings/temple.md) ou une [scierie](../buildings/sawmill.md) |
| 3 | ×1,45 | l'[université](../buildings/university.md) |

Les quatre classes se recherchent séparément :

| Classe | Armure | Armes |
|---|---|---|
| Infanterie lourde | [Armure d'écailles](../upgrades/heavy-infantry-scalemail.md), [Cotte de mailles](../upgrades/heavy-infantry-chainmail.md), [Armure de plates](../upgrades/heavy-infantry-plate-armour.md) | [Acier de Damas](../upgrades/heavy-infantry-damascene-blade.md), [Acier corroyé](../upgrades/heavy-infantry-pattern-welded-blade.md), [Acier trempé](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| Infanterie légère | [Armure de cuir](../upgrades/light-infantry-leather-armour.md), [Armure de cuir bouilli](../upgrades/light-infantry-hardened-leather-armour.md), [Armure annelée](../upgrades/light-infantry-ringmail-armour.md) | [Armes à pointe de fer](../upgrades/light-infantry-iron-tipped-weapon.md), [Armes à pointe d'acier](../upgrades/light-infantry-steel-tipped-weapon.md), [Armes perforantes](../upgrades/light-infantry-armour-piercing-weapon.md) |
| Cavalerie lourde | [Barde de cuir](../upgrades/heavy-cavalry-leather-barding.md), [Barde de mailles](../upgrades/heavy-cavalry-mail-barding.md), [Barde de plates](../upgrades/heavy-cavalry-plate-barding.md) | [Fers à cheval](../upgrades/horse-shoe.md), [Étriers](../upgrades/stirrup.md), [Destriers](../upgrades/warhorse.md) |
| Cavalerie légère | [Haubert matelassé](../upgrades/light-cavalry-quilted-hauberk.md), [Barde de mailles](../upgrades/light-cavalry-mail-barding.md), [Barde de plates](../upgrades/light-cavalry-plate-barding.md) | [Armes à pointe de fer](../upgrades/light-cavalry-iron-tipped-weapon.md), [Armes à pointe d'acier](../upgrades/light-cavalry-steel-tipped-weapon.md), [Armes perforantes](../upgrades/light-cavalry-armour-piercing-weapon.md) |

Les multiplicateurs entrent dans le calcul des dégâts ([combat](combat.md#hand-to-hand-damage)) : de meilleures armes augmentent l'attaque avant l'armure ; une meilleure armure augmente ce qui en est retranché.

## Recherches économiques <!-- #economy-research -->

| Recherche | Où | Effet |
|---|---|---|
| [Charrue lourde](../upgrades/heavy-plough.md), [Harnais de cheval](../upgrades/horse-harness.md), [Rotation des cultures](../upgrades/crop-rotation.md) | [Maison des guildes](../buildings/guildhall-stone.md) | ravitaillement par fermier 6, 10, 15 ([nourriture](population-and-food.md#the-food-support)) |
| [Moulin à vent perfectionné](../upgrades/advanced-windmill.md), [Scierie perfectionnée](../upgrades/advanced-sawmill.md) | [Université](../buildings/university.md) | le bonus du moulin ou de la scierie passe à ×2,5 au lieu de ×2 |
| [Vision partagée](../upgrades/reconnaissance.md) | [Comptoir](../buildings/trading-post.md) | vos alliés voient ce que voient vos unités ([brouillard de guerre](fog-of-war.md#allies)) |

![Le panneau de commandes d'une forge avec les recherches d'armures et d'armes](shot:mech-research-blacksmith)
