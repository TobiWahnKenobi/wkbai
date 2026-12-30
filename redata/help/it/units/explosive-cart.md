---
title: Carretto esplosivo
order: 10
translation-of: d9694f37b101
---

# Carretto esplosivo

<!-- gen:icon -->
![Carretto esplosivo](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 50 oro |
| Consumo di cibo | 3 |
| Punti vita | 200 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 10 ogni 2 s |
| Velocità | 5 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The explosive cart is a moving bomb: drive it next to a target and [Detonate](../commands/trigger-explosives.md) it. It costs 200 food and 50 gold at the [Armoury](../buildings/armoury-stone.md) and needs an [Observatory](../buildings/observatory.md). It has 200 hit points and arrow armour, but no attack.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Armeria](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Osservatorio](../buildings/observatory.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Far esplodere](../commands/trigger-explosives.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Detonate](../commands/trigger-explosives.md):** lights a 30-second fuse; the charge bar counts it down. While the fuse burns the cart speeds up from 5 to 8. Then it explodes and is gone.
- **The blast** hits every unit and building within 30 m, yours included, through any armour: up to 480 hit points and 300 structure right next to it, falling to nothing at 30 m. The ring shown when you select it is only 20 m.
- **Flaming arrows** from archers or Fire Boats set it off at once, two times in three, lit or not.
- **On a ship:** if it explodes aboard a [Cog](cog.md), the cog is destroyed too.
- **Arrow armour:** arrows and javelins do only a quarter of their damage.

## Forte contro <!-- #strong-against -->

- **Gatehouses, walls and buildings**: 300 structure at the centre.
- **Packed formations**: 480 at the centre kills anything except the biggest monsters.

## Debole contro <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Being caught on the way.** A knight does 24 a blow, and it cannot fight back.
- **Flaming arrows**, which can blow it up among your own troops.

## Consigli <!-- #tips -->

- Light the fuse about 30 s before it reaches the target, and keep your own troops more than 30 m away.
- Use it on gatehouses and packed formations.
- Keep it away from enemy archers with flaming arrows.
