---
title: Monasterio
order: 10
translation-of: f9a4b5e06b02
---

# Monasterio

<!-- gen:icon -->
![Monasterio](game:interface/icons/buildings/monastery.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastery
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 50 oro |
| Tiempo de construcción | 60 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 300 madera, 50 oro |
| Campo de visión | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The monastery trains monks, researches [Chivalry](../upgrades/chivalry.md) (pikemen and knights) and can be raised into a Holy Chapter. It turns your Manor into the Imperial Keep.

## Efecto <!-- #what-it-does -->

- **Its own monk.** A Monastery comes with a monk who heals your and your allies' wounded within 50 m of it. When enemies come within 50 m, he goes inside and the bell rings; he comes out again when they have gone. Selecting it shows the 50 m.
- **Trains** monks; researches [Chivalry](../upgrades/chivalry.md).
- **Imperial Keep:** finishing it turns your Manor into the Imperial Keep.
- **Holy Chapter:** [Holy Chapter Upgrade](../upgrades/upgrade-holy-chapter.md) raises it into a [Holy Chapter](holy-chapter.md).

## Defensa <!-- #defence -->

- **Strength:** 500.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** each flaming arrow that hits it has a 2.5% chance to set it alight. Left alone, a fire grows until the building burns down, and it can leap to buildings within 25 m. Send peasants to [Extinguish Fire](../commands/extinguish.md).
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Iglesia](church-stone.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Monje](../units/monk.md)
- **Investigaciones aquí:** [Caballería andante](../upgrades/chivalry.md), [Mejora a santo capítulo](../upgrades/upgrade-holy-chapter.md)
- **Construirlo desbloquea:** [Monje](../units/monk.md), [Catedral](cathedral-stone.md), [Fuerte (investigación)](../upgrades/fort-wood.md), [Caballería pesada: Barda de malla](../upgrades/heavy-cavalry-mail-barding.md), [Infantería pesada: Cota de malla](../upgrades/heavy-infantry-chainmail.md), [Infantería pesada: Acero forjado en capas](../upgrades/heavy-infantry-pattern-welded-blade.md), [Caballería ligera: Barda de malla](../upgrades/light-cavalry-mail-barding.md), [Caballería ligera: Armas con punta de acero](../upgrades/light-cavalry-steel-tipped-weapon.md), [Infantería ligera: Armadura de cuero endurecido](../upgrades/light-infantry-hardened-leather-armour.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md)
- **Al terminarlo se convierte en, o hace aparecer:** [Monje](../units/monk.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Research Chivalry early if you want pikemen and knights.
- Build it where your army falls back to: wounded troops near it are healed.
- Unlocks the Cathedral.
