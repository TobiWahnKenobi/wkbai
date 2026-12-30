---
title: Espía
order: 10
translation-of: f07182205d80
---

# Espía

<!-- gen:icon -->
![Espía](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 50 oro |
| Consumo de comida | 1 |
| Puntos de vida | 120 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 3 |
| Campo de visión | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The spy works behind enemy lines. It goes about disguised as a peasant, hides in carts, sets fire to buildings, blows open gates and lures enemy peasants to your side. It costs 100 food and 50 gold at the [Tavern](../buildings/tavern-wood.md), has 120 hit points and sees 50 m, but fights no better than a peasant (15-point blow, armour 5).

## Habilidades <!-- #abilities -->

- **Disguise:** a spy always looks like a peasant to the enemy, and enemy soldiers don't attack it on their own. It is unmasked when an enemy [Priest](priest.md) or Bishop (25 m), Inquisitor (70 m), High Priestess (30 m), Arch Druid (35 m) or spy (50 m) sees it; then everyone attacks it. When it can no longer see any of them it disguises itself again. Scouts and towers don't see through it. More in [disguises and spies](../mechanics/disguises-and-spies.md).
- **[Enter Cart](../commands/enter-cart.md):** the spy hides in a cart, one spy a cart, and rides along unseen. It climbs out when the cart delivers its load or is destroyed. Every 4 seconds you get a glimpse of where the cart is.
- **[Blow Open Gates](../commands/blow-open-gates.md):** 10 seconds at an enemy gatehouse destroy it outright.
- **[Spy on Infantry](../commands/spy-on-infantry.md):** 5 seconds at an enemy Barracks or Hall of Warriors reveal all of that player's foot soldiers on the map for a short while.
- **[Arson Attack](../commands/arson.md):** 15 seconds at an enemy building set it on fire.
- **[Start Mission](../commands/start-mission.md):** once you have built a [Monastery](../buildings/monastery.md), every 20 seconds the nearest enemy peasant within 25 m comes to pray with the spy, walks to your Monastery and becomes your [Archer](archer.md), [Squire](mounted-spearman.md) or [Spearman](spearman.md) (while you are under your population limit). [Stop converting enemy Peasants](../commands/stop-mission.md) ends it.

## Fuerte contra <!-- #strong-against -->

- **Gatehouses and buildings**, through its tricks rather than its blade.
- **Enemy peasants**, which its mission turns into your soldiers.

## Débil contra <!-- #weak-against -->

- **Clergy and casters** that unmask it, and then any soldier.
- In open fight it loses to almost everything.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Taberna](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Puede convertirse en, o hacer aparecer:** [Arquero](archer.md), [Escudero](mounted-spearman.md), [Lancero](spearman.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Subir a la carreta](../commands/enter-cart.md)
- [Alto](../commands/halt.md)
- [Volar las puertas](../commands/blow-open-gates.md)
- [Espiar a la infantería](../commands/spy-on-infantry.md)
- [Interrogar](../commands/interrogate.md)
- [Incendiar](../commands/arson.md)
- [Atacar](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Guarnecer](../commands/garrison.md)
- [Reponer munición](../commands/resupply.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Misión sagrada](../commands/start-mission.md)
- [Dejar de convertir campesinos enemigos](../commands/stop-mission.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Open an enemy gate with [Blow Open Gates](../commands/blow-open-gates.md) just as your army arrives.
- Ride into an enemy town in a cart, then slip out when it delivers.
- Check for enemy priests before you send a spy in: one in sight blows its cover.
- Your own priests and spies unmask enemy spies; keep one near your Barracks and gates.
