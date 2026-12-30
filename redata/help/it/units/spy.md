---
title: Spia
order: 10
translation-of: f07182205d80
---

# Spia

<!-- gen:icon -->
![Spia](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 50 oro |
| Consumo di cibo | 1 |
| Punti vita | 120 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Velocità | 3 |
| Raggio visivo | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The spy works behind enemy lines. It goes about disguised as a peasant, hides in carts, sets fire to buildings, blows open gates and lures enemy peasants to your side. It costs 100 food and 50 gold at the [Tavern](../buildings/tavern-wood.md), has 120 hit points and sees 50 m, but fights no better than a peasant (15-point blow, armour 5).

## Abilità <!-- #abilities -->

- **Disguise:** a spy always looks like a peasant to the enemy, and enemy soldiers don't attack it on their own. It is unmasked when an enemy [Priest](priest.md) or Bishop (25 m), Inquisitor (70 m), High Priestess (30 m), Arch Druid (35 m) or spy (50 m) sees it; then everyone attacks it. When it can no longer see any of them it disguises itself again. Scouts and towers don't see through it. More in [disguises and spies](../mechanics/disguises-and-spies.md).
- **[Enter Cart](../commands/enter-cart.md):** the spy hides in a cart, one spy a cart, and rides along unseen. It climbs out when the cart delivers its load or is destroyed. Every 4 seconds you get a glimpse of where the cart is.
- **[Blow Open Gates](../commands/blow-open-gates.md):** 10 seconds at an enemy gatehouse destroy it outright.
- **[Spy on Infantry](../commands/spy-on-infantry.md):** 5 seconds at an enemy Barracks or Hall of Warriors reveal all of that player's foot soldiers on the map for a short while.
- **[Arson Attack](../commands/arson.md):** 15 seconds at an enemy building set it on fire.
- **[Start Mission](../commands/start-mission.md):** once you have built a [Monastery](../buildings/monastery.md), every 20 seconds the nearest enemy peasant within 25 m comes to pray with the spy, walks to your Monastery and becomes your [Archer](archer.md), [Squire](mounted-spearman.md) or [Spearman](spearman.md) (while you are under your population limit). [Stop converting enemy Peasants](../commands/stop-mission.md) ends it.

## Forte contro <!-- #strong-against -->

- **Gatehouses and buildings**, through its tricks rather than its blade.
- **Enemy peasants**, which its mission turns into your soldiers.

## Debole contro <!-- #weak-against -->

- **Clergy and casters** that unmask it, and then any soldier.
- In open fight it loses to almost everything.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Taverna](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Può trasformarsi in, o far apparire:** [Arciere](archer.md), [Scudiero](mounted-spearman.md), [Lanciere](spearman.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Salire sul carretto](../commands/enter-cart.md)
- [Alt](../commands/halt.md)
- [Far saltare le porte](../commands/blow-open-gates.md)
- [Spiare la fanteria](../commands/spy-on-infantry.md)
- [Interrogare](../commands/interrogate.md)
- [Appiccare il fuoco](../commands/arson.md)
- [Attaccare](../commands/attack.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Presidiare](../commands/garrison.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
- [Santa missione](../commands/start-mission.md)
- [Smettere di convertire contadini nemici](../commands/stop-mission.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Open an enemy gate with [Blow Open Gates](../commands/blow-open-gates.md) just as your army arrives.
- Ride into an enemy town in a cart, then slip out when it delivers.
- Check for enemy priests before you send a spy in: one in sight blows its cover.
- Your own priests and spies unmask enemy spies; keep one near your Barracks and gates.
