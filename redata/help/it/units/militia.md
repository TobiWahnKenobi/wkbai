---
title: Milizia
order: 10
translation-of: 574bcabdf17f
---

# Milizia

<!-- gen:facts -->
```facts
blueprint: Militia
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 75 cibo |
| Punti vita | 80 |
| Armatura | 10 (fronte 7, fianchi 2, retro 0) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Militia are peasants with weapons. You get them by [converting a peasant](../commands/convert-to-militia.md): it walks to your nearest Manor or [Village](../buildings/village-wood.md) and takes up arms there, at no cost. Militia eat no food. With 80 hit points, a 20-point blow every 2 seconds and armour 7 from the front (2 on the sides, none behind) they count as heavy infantry, but they hold off raiders, not a real army. They don't go back to work on their own.

## Abilità <!-- #abilities -->

- **[Convert to Peasant](../commands/convert-to-peasant.md):** point at your own Manor or Village. The militiaman walks there, waits 2 seconds and becomes a peasant again.

## Forte contro <!-- #strong-against -->

- **Raiders and light foot**: 18 a blow to an [Archer](archer.md), 15 to a [Vandavar Barbarian](vandavar.md).
- **Peasants and other civilians**, which have almost no armour.

## Debole contro <!-- #weak-against -->

- **Real soldiers.** A [Spearman](spearman.md) hits militia for 23 and takes 12; a [Knight](knight.md) kills one in four blows.
- **Their back**, armour 0.
- The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make idle militia flee.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Proviene da:** [Arruolare contadini nella milizia](../commands/convert-to-militia.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Attaccare a volontà](../commands/aggression.md)
- [Tenere la posizione](../commands/passivity.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Rimandare nei campi](../commands/convert-to-peasant.md)
- [Attaccare](../commands/attack.md)
- [Presidiare](../commands/garrison.md)
- [Schierarsi](../commands/formation.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Call them up when the town is attacked and send them back to work with [Convert to Peasant](../commands/convert-to-peasant.md) afterwards.
- Every peasant under arms is a peasant not gathering, so keep it short.
- They can [form up](../commands/formation.md) like other heavy infantry; a Line makes them a little sturdier.
