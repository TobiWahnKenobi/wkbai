---
title: Sprengkarren
order: 10
translation-of: fc811a45e4cc
---

# Sprengkarren

<!-- gen:icon -->
![Sprengkarren](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 50 Gold |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 200 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 10 alle 2 s |
| Tempo | 5 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The explosive cart is a moving bomb: drive it next to a target and [Detonate](../commands/trigger-explosives.md) it. It costs 200 food and 50 gold at the [Armoury](../buildings/armoury-stone.md) and needs an [Observatory](../buildings/observatory.md). It has 200 hit points and arrow armour, but no attack.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Waffenkammer](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Observatorium](../buildings/observatory.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Sprengen](../commands/trigger-explosives.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Detonate](../commands/trigger-explosives.md):** lights a 30-second fuse; the charge bar counts it down. While the fuse burns the cart speeds up from 5 to 8. Then it explodes and is gone.
- **The blast** hits every unit and building within 30 m, yours included, through any armour: up to 480 hit points and 300 structure right next to it, falling to nothing at 30 m. The ring shown when you select it is only 20 m.
- **Flaming arrows** from archers or Fire Boats set it off at once, two times in three, lit or not.
- **On a ship:** if it explodes aboard a [Cog](cog.md), the cog is destroyed too.
- **Arrow armour:** arrows and javelins do only a quarter of their damage.

## Stark gegen <!-- #strong-against -->

- **Gatehouses, walls and buildings**: 300 structure at the centre.
- **Packed formations**: 480 at the centre kills anything except the biggest monsters.

## Schwach gegen <!-- #weak-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Being caught on the way.** A knight does 24 a blow, and it cannot fight back.
- **Flaming arrows**, which can blow it up among your own troops.

## Tipps <!-- #tips -->

- Light the fuse about 30 s before it reaches the target, and keep your own troops more than 30 m away.
- Use it on gatehouses and packed formations.
- Keep it away from enemy archers with flaming arrows.
