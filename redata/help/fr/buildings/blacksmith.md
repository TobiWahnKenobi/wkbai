---
title: Forge
order: 10
translation-of: f6dd90177e1f
---

# Forge

<!-- gen:icon -->
![Forge](game:interface/icons/buildings/Blacksmith.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Blacksmith
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois, 50 or |
| Durée de construction | 60 s |
| Solidité (état du bâtiment) | 500 |
| Coût de réparation | 300 bois, 100 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La forge permet de rechercher de meilleures armes et armures pour tous les types de soldats : infanterie lourde et légère, cavalerie lourde et légère. Chaque série compte trois étapes ; la deuxième exige le deuxième niveau de votre manoir (donjon), la troisième son troisième niveau (château).

## Effet <!-- #what-it-does -->

- **Recherches :** trois étapes d'armes et d'armures pour l'infanterie lourde, l'infanterie légère, la cavalerie lourde et la cavalerie légère (voir la liste ci-dessous). Les étapes suivantes attendent votre donjon, puis votre château.
- **Les tours aussi :** les armes de l'infanterie légère rendent également plus acérées les flèches de votre manoir, de vos forts, de vos tours de guet et des tours de vos murs.

## Défense <!-- #defence -->

- **Solidité :** 500.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 10 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Maison des guildes](guildhall-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Recherches ici :** [Cavalerie lourde : Fers à cheval](../upgrades/horse-shoe.md), [Cavalerie lourde : Étriers](../upgrades/stirrup.md), [Cavalerie lourde : Destriers](../upgrades/warhorse.md), [Cavalerie lourde : Barde de cuir](../upgrades/heavy-cavalry-leather-barding.md), [Cavalerie lourde : Barde de mailles](../upgrades/heavy-cavalry-mail-barding.md), [Cavalerie lourde : Barde de plates](../upgrades/heavy-cavalry-plate-barding.md), [Infanterie lourde : Cotte de mailles](../upgrades/heavy-infantry-chainmail.md), [Infanterie lourde : Armure d'écailles](../upgrades/heavy-infantry-scalemail.md), [Infanterie lourde : Armure de plates](../upgrades/heavy-infantry-plate-armour.md), [Infanterie lourde : Acier de Damas](../upgrades/heavy-infantry-damascene-blade.md), [Infanterie lourde : Acier corroyé](../upgrades/heavy-infantry-pattern-welded-blade.md), [Infanterie lourde : Acier trempé](../upgrades/heavy-infantry-tempered-steel-blade.md), [Cavalerie légère : Armes à pointe de fer](../upgrades/light-cavalry-iron-tipped-weapon.md), [Cavalerie légère : Armes à pointe d'acier](../upgrades/light-cavalry-steel-tipped-weapon.md), [Cavalerie légère : Armes perforantes](../upgrades/light-cavalry-armour-piercing-weapon.md), [Cavalerie légère : Haubert matelassé](../upgrades/light-cavalry-quilted-hauberk.md), [Cavalerie légère : Barde de mailles](../upgrades/light-cavalry-mail-barding.md), [Cavalerie légère : Barde de plates](../upgrades/light-cavalry-plate-barding.md), [Infanterie légère : Armes à pointe de fer](../upgrades/light-infantry-iron-tipped-weapon.md), [Infanterie légère : Armes à pointe d'acier](../upgrades/light-infantry-steel-tipped-weapon.md), [Infanterie légère : Armes perforantes](../upgrades/light-infantry-armour-piercing-weapon.md), [Infanterie légère : Armure de cuir](../upgrades/light-infantry-leather-armour.md), [Infanterie légère : Armure de cuir bouilli](../upgrades/light-infantry-hardened-leather-armour.md), [Infanterie légère : Armure annelée](../upgrades/light-infantry-ringmail-armour.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Améliorez d'abord le type de troupes que vous utilisez vraiment le plus.
- Elle nécessite une maison des guildes.
