---
title: Village
order: 10
translation-of: 13dc80f15342
---

# Village

<!-- gen:icon -->
![Village](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois |
| Durée de construction | 30 s |
| Solidité (état du bâtiment) | 400 |
| Coût de réparation | 300 bois |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le village est un petit hameau de paysans à l'écart du manoir. Il fournit paysans et charrettes, reçoit les marchandises récoltées à proximité et les expédie chez vous par charrette. La plupart des autres bâtiments exigent d'abord un village.

## Effet <!-- #what-it-does -->

- **Dépôt :** les paysans qui travaillent à proximité livrent ici au lieu de rentrer à pied. Les marchandises restent dans le dépôt du village.
- **Charrette :** une fois le village terminé, le manoir le plus proche lui envoie gratuitement une [charrette](../units/cart.md). Elle transporte jusqu'à 500 à la fois vers vos réserves ([transport et livraison](../mechanics/resources.md#carrying-and-delivering)).
- **Fournit** paysans et charrettes.
- **Pertes :** s'il est détruit alors qu'il contient des marchandises, elles restent au sol dans des sacs que les paysans de n'importe quel joueur peuvent ramasser.
- **Ligne de ravitaillement :** [Établir une ligne de ravitaillement par terre](../commands/set-up-overland-supply-route.md) fixe l'itinéraire d'une charrette.

## Défense <!-- #defence -->

- **Solidité :** 400.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 15 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
- **Provient de :** construire : [Château impérial](castle-celestial.md), construire : [Château païen](castle-pagan.md), construire : [Château de la Renaissance](castle-tech.md), construire : [Donjon impérial](keep-celestial.md), construire : [Donjon païen](keep-pagan.md), construire : [Donjon de la Renaissance](keep-tech.md), construire : [Manoir](manor.md), construire : [Palais impérial](palace-celestial.md), construire : [Palais païen](palace-pagan.md), construire : [Palais de la Renaissance](palace-tech.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Paysan](../units/peasant.md), [Charrette](../units/cart.md)
- **Sa construction débloque :** [Caserne](barracks-stone.md), [Église](church-stone.md), [Port](dock-wood.md), [Maison des guildes](guildhall-stone.md), [Arbre de mai](maypole.md), [Boutique](shop-stone.md), [Écurie](stables.md), [Ferme ordinaire](standard-farm.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Établir une ligne de ravitaillement par terre](../commands/set-up-overland-supply-route.md)
- [Annuler le ravitaillement](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Construisez vos villages près de bonnes terres, de bois ou de mines pour raccourcir les trajets.
- Les charrettes portent les marchandises du village à vos réserves : protégez la route.
- Ne laissez pas un village se remplir loin de chez vous : s'il tombe, son contenu est perdu au profit de l'ennemi.
- Débloque la ferme, la caserne, l'écurie, l'église, l'arbre de mai, la maison des guildes, la boutique et le port.
