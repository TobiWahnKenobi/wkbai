---
title: Bosquet sacré
order: 10
translation-of: ec5e3af41171
---

# Bosquet sacré

<!-- gen:icon -->
![Bosquet sacré](game:interface/icons/buildings/temple.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Temple
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 250 bois, 50 or |
| Durée de construction | 50 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 250 bois, 50 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le bosquet sacré forme les grandes prêtresses et accueille les fêtes païennes ([Beltaine](../upgrades/festival-of-beltane.md), [Samain](../upgrades/festival-of-samhain.md)) ainsi que les [Bénédictions de la Déesse](../upgrades/sacrifice-for-fertility.md). Il transforme votre manoir en donjon païen et débloque les cavaliers de bataille, les chasseresses à cheval et les barbares vandavars.

## Effet <!-- #what-it-does -->

- **Forme** des grandes prêtresses ; accueille les fêtes et les [Bénédictions de la Déesse](../upgrades/sacrifice-for-fertility.md) (300 secondes).
- **Sacrifices :** pendant qu'un sacrifice est en cours ici, sélectionnez des paysans et faites un clic droit sur le bâtiment ([Sacrifice à l'Homme d'osier](../commands/wickerman-sacrifice.md)). Chaque paysan brûlé raccourcit l'attente de 10 secondes.
- **Donjon païen :** une fois terminé, il transforme votre manoir en donjon païen.

## Défense <!-- #defence -->

- **Solidité :** 500.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 2,5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent le [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Arbre de mai](maypole.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Grande prêtresse](../units/high-priestess.md)
- **Recherches ici :** [Fête de Beltaine](../upgrades/festival-of-beltane.md), [Fête de Samain](../upgrades/festival-of-samhain.md), [Bénédictions de la Déesse](../upgrades/sacrifice-for-fertility.md)
- **Sa construction débloque :** [Temple de la Lune](black-mass.md), [Cercle de pierres](henge.md), [Cavalier de bataille](../units/heavy-horseman.md), [Chasseresse à cheval](../units/pagan-mounted-bowoman.md), [Barbare vandavar](../units/vandavar.md), [Fort (recherche)](../upgrades/fort-wood.md), [Cavalerie lourde : Barde de mailles](../upgrades/heavy-cavalry-mail-barding.md), [Infanterie lourde : Cotte de mailles](../upgrades/heavy-infantry-chainmail.md), [Infanterie lourde : Acier corroyé](../upgrades/heavy-infantry-pattern-welded-blade.md), [Cavalerie légère : Barde de mailles](../upgrades/light-cavalry-mail-barding.md), [Cavalerie légère : Armes à pointe d'acier](../upgrades/light-cavalry-steel-tipped-weapon.md), [Infanterie légère : Armure de cuir bouilli](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Trouver les grandes prêtresses](../commands/high-priestess-locator.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Les fêtes augmentent le rendement de vos fermes.
