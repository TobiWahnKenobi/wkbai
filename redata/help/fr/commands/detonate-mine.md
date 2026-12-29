---
title: Mine explosive
order: 10
translation-of: 01e0bf5c06d0
---

# Mine explosive

<!-- gen:icon -->
![Mine explosive](game:interface/icons/SIC_Detonate.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Sets off the [Explosive Mine](../buildings/explosive-mine.md) your [Sapper](../units/sapper.md) has laid.

## Fonctionnement <!-- #how-it-works -->

- **Button:** it shows once the sapper's mine is laid. Each sapper has one mine at a time.
- **What happens:** the sapper lights a fuse. After 1 second a burning fuse appears 2 m in front of him and runs along the ground to the mine. When it stops within 10 m of the mine, the mine explodes.
- **Damage:** every unit and building within 30 m, yours and your allies' too. The closer, the harder: next to the mine about 480 damage to units and 300 to buildings, falling to nothing at 30 m.
- **Sight:** the blast lights up 40 m around it for 5 seconds.
- **Failure:** if the fuse can't get within 10 m of the mine, it goes out and the button comes back.
- **Afterwards:** the sapper can lay a new mine.
- **Counter:** an enemy sapper can [Defuse Mine](defuse-mine.md) first. If the mine is removed while the fuse runs, the fuse goes out too.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Sapeur](../units/sapper.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Keep the sapper and your own troops more than 30 m from the mine when you set it off.
