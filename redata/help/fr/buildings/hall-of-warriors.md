---
title: Salle des guerriers
order: 10
translation-of: d8bf9687c1eb
---

# Salle des guerriers

<!-- gen:icon -->
![Salle des guerriers](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 bois, 50 or |
| Durée de construction | 80 s |
| Solidité (état du bâtiment) | 600 |
| Coût de réparation | 400 bois, 50 or |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La salle des guerriers forme l'infanterie païenne : guerrières de l'aube, chasseresses et guerriers du soleil, puis la légion des morts-vivants. Elle nécessite un temple de la Lune et n'est pas proposée sur la voie impériale.

## Effet <!-- #what-it-does -->

- **Forme** les fantassins païens (voir la liste ci-dessous).
- **Point de ralliement :** placez-le sur un [mannequin d'entraînement](training-dummy.md) et les nouveaux guerriers commenceront aussitôt à s'entraîner.

## Défense <!-- #defence -->

- **Solidité :** 600.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Feu :** chaque flèche enflammée qui touche a 5 % de chances de mettre le feu au bâtiment. Si personne n'intervient, l'incendie grandit jusqu'à le réduire en cendres, et il peut gagner d'autres bâtiments dans un rayon de 25 m. Envoyez des paysans [éteindre le feu](../commands/extinguish.md).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Temple de la Lune](black-mass.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Forme :** [Guerrière de l'aube](../units/pagan-spearwoman.md), [Chasseresse de l'aube](../units/pagan-archer.md), [Chasseresse du soleil](../units/pagan-archer-upgrade.md), [Guerrier du soleil](../units/pagan-pikeman.md), [Légion des morts-vivants](../units/undead-legion.md)
- **Sa construction débloque :** [Chasseresse de l'aube](../units/pagan-archer.md), [Guerrière de l'aube](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Aucun qui lui soit propre.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Elle nécessite le temple de la Lune : protégez-le aussi, car c'est également lui qui vous donne le château.
