---
title: Porte de la palissade
order: 10
translation-of: ae471a0b742f
---

# Porte de la palissade

<!-- gen:icon -->
![Porte de la palissade](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois |
| Durée de construction | 20 s |
| Solidité (état du bâtiment) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La porte de la palissade est la porte d'une palissade de bois. Vos unités passent quand elle est ouverte ; fermez-la pour tenir l'ennemi dehors.

## Effet <!-- #what-it-does -->

- **Une porte dans le mur.** Ouverte ([Ouvrir (porte de la palissade)](../commands/open-stockade-gatehouse.md)), elle laisse passer vos troupes ; fermée ([Fermer (porte de la palissade)](../commands/close-stockade-gatehouse.md)), elle barre le passage comme le mur.
- **Elle ne tire pas** et n'abrite pas de garnison. Transformez en tours les sections de mur voisines pour la couvrir.

## Défense <!-- #defence -->

- **Solidité :** 50. Moins que la clôture qui l'entoure : c'est à elle que les assaillants s'en prennent d'abord.
- **Ce qui l'endommage :** les soldats l'entament à peine (0,1 par coup). Ce sont les engins de siège, les sapeurs et le feu qui font le travail ([siège](../mechanics/siege.md#structural-damage)).
- **Réparation :** les paysans peuvent la [réparer](../commands/repair.md) ; vous payez au fur et à mesure ([solidité et réparation](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construit par <!-- #built-by -->

<!-- gen:trained -->
- **Construit par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien de nouveau : il ne forme pas d'unités et ne propose pas de recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Ouvrir (porte de la palissade)](../commands/open-stockade-gatehouse.md)
- [Fermer (porte de la palissade)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Ouvrir (porte de la palissade)](../commands/open-stockade-gatehouse.md) et [Fermer (porte de la palissade)](../commands/close-stockade-gatehouse.md) la commandent.
