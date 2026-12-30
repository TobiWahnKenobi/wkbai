---
title: Carreta explosiva
order: 10
translation-of: d9694f37b101
---

# Carreta explosiva

<!-- gen:icon -->
![Carreta explosiva](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 comida, 50 oro |
| Consumo de comida | 3 |
| Puntos de vida | 200 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 10 cada 2 s |
| Velocidad | 5 |
| Campo de visión | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The explosive cart is a moving bomb: drive it next to a target and [Detonate](../commands/trigger-explosives.md) it. It costs 200 food and 50 gold at the [Armoury](../buildings/armoury-stone.md) and needs an [Observatory](../buildings/observatory.md). It has 200 hit points and arrow armour, but no attack.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Armería](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatorio](../buildings/observatory.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Detonar](../commands/trigger-explosives.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Detonate](../commands/trigger-explosives.md):** lights a 30-second fuse; the charge bar counts it down. While the fuse burns the cart speeds up from 5 to 8. Then it explodes and is gone.
- **The blast** hits every unit and building within 30 m, yours included, through any armour: up to 480 hit points and 300 structure right next to it, falling to nothing at 30 m. The ring shown when you select it is only 20 m.
- **Flaming arrows** from archers or Fire Boats set it off at once, two times in three, lit or not.
- **On a ship:** if it explodes aboard a [Cog](cog.md), the cog is destroyed too.
- **Arrow armour:** arrows and javelins do only a quarter of their damage.

## Fuerte contra <!-- #strong-against -->

- **Gatehouses, walls and buildings**: 300 structure at the centre.
- **Packed formations**: 480 at the centre kills anything except the biggest monsters.

## Débil contra <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Being caught on the way.** A knight does 24 a blow, and it cannot fight back.
- **Flaming arrows**, which can blow it up among your own troops.

## Consejos <!-- #tips -->

- Light the fuse about 30 s before it reaches the target, and keep your own troops more than 30 m away.
- Use it on gatehouses and packed formations.
- Keep it away from enemy archers with flaming arrows.
