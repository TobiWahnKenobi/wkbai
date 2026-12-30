---
title: Catedral
order: 10
translation-of: 04233f82097e
---

# Catedral

<!-- gen:icon -->
![Catedral](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 600 madera, 150 oro |
| Tiempo de construcción | 200 s |
| Solidez (estado del edificio) | 1000 |
| Coste de reparación | 600 madera, 150 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The cathedral trains bishops and inquisitors and researches [Shield of God](../upgrades/masonry.md), [Surgery](../upgrades/surgery.md), the [Crusade](../upgrades/crusade.md) and the [Crossbow](../upgrades/crossbow.md). It turns your Keep into the Imperial Castle.

## Efecto <!-- #what-it-does -->

- **Piety.** After the [Crusade](../upgrades/crusade.md) every Cathedral gathers piety: 1.4 every 1.9 seconds (about 44 a minute). Each holds up to 100 before the Crusade, 400 after it, 1000 after [Witch Hunt](../upgrades/malleus-maleficarum.md) and 1200 once you build the [Statue of the Archangel](michael-statue.md).
- **Acts of God.** [Bishops](../units/bishop.md) spend the piety of all your cathedrals together: [Inflict Vision](../commands/inflict-vision.md) 100, [Inflict Plague](../commands/inflict-plague.md) 300, [Inflict Blindness](../commands/inflict-blindness.md) 400, [Inflict Earthquake](../commands/inflict-earthquake.md) 900 (after Witch Hunt), [Inflict Lightning](../commands/inflict-lightning.md) 700 (with the Statue). The [Bishop's page](../units/bishop.md) has them all.
- **Imperial Castle:** finishing it turns your Keep into the Imperial Castle.

## Defensa <!-- #defence -->

- **Strength:** 1000.
- **What hurts it:** soldiers barely scratch it (0.1 a blow). Siege engines, sappers and fire do the work ([siege](../mechanics/siege.md#structural-damage)).
- **Fire:** fireproof. Flaming arrows don't set it alight; a spy's arson, Greek fire and lightning still can.
- **Repair:** peasants [repair](../commands/repair.md) it, paying as they go ([strength and repair](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Monasterio](monastery.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Obispo](../units/bishop.md), [Inquisidor](../units/inquisitor.md)
- **Investigaciones aquí:** [Escudo de Dios](../upgrades/masonry.md), [Cirugía](../upgrades/surgery.md), [Cruzada](../upgrades/crusade.md), [Ballesta](../upgrades/crossbow.md)
- **Construirlo desbloquea:** [Obispo](../units/bishop.md), [Scriptorium](scriptorium.md), [Mejora a muralla](../upgrades/technological-wall-to-celestial-wall.md), [Mejora a santo capítulo](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Localizar obispos](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- The Crusade opens the Statue of the Archangel and the first acts of God.
- One Cathedral holds 400 piety: build more to save up for the great acts.
- The [Crossbow](../upgrades/crossbow.md) makes everyone in your forts and towers shoot.
