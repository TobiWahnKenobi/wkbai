---
title: Soigner
order: 10
translation-of: 0f3699b6e60e
---

# Soigner

<!-- gen:icon -->
![Soigner](game:interface/icons/sic_heal.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Le [guerrier saint](../units/monastic-knight.md) s'occupe des blessés : il chevauche jusqu'à une unité amie blessée et lui rend des points de vie grâce à son mana, puis passe à la suivante.

## Fonctionnement <!-- #how-it-works -->

- **Donner l'ordre :** cliquez sur le bouton, puis sur une unité amie blessée (le curseur de soin n'apparaît qu'au-dessus d'une telle unité).
- **Cible :** une de vos unités ou une unité alliée qui a perdu des points de vie. Les machines et les bateaux ne se soignent pas (on les répare, voir [Réparer (unité)](repair-character.md)), pas plus que les unités qui refusent les soins, comme l'Archange.
- **Portée :** il s'approche à 5 m.
- **Effet :** une fois par seconde, il rend jusqu'à 15 points de vie (25 après la [chirurgie](../upgrades/surgery.md)), jamais plus que l'unité n'en a perdu.
- **Coût :** 10 points de mana par seconde de soin. S'il n'en a pas assez, il attend près de l'unité d'en avoir de nouveau 10.
- **Patient suivant :** quand l'unité est guérie, il passe de lui-même à l'unité amie blessée la plus proche à moins de 30 m.
- **Recharge :** sa barre contient 30 points de mana (trois soins) et remonte de 2 toutes les 1,9 s, soit un soin toutes les 9,5 s environ une fois qu'elle est vide. Les chariots de ravitaillement ne la remplissent pas.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Guerrier saint](../units/monastic-knight.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Recherchez la [chirurgie](../upgrades/surgery.md) : chaque soin rend 25 points de vie au lieu de 15 pour le même mana.
