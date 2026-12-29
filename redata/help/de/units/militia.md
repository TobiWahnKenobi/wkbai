---
title: Miliz
order: 10
translation-of: e6c284dc2430
---

# Miliz

<!-- gen:facts -->
```facts
blueprint: Militia
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 75 Nahrung |
| Trefferpunkte | 80 |
| Rüstung | 10 (vorn 7, Seiten 2, hinten 0) |
| Nahkampfangriff | 20 alle 2 s |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Militia are peasants with weapons. You get them by [converting a peasant](../commands/convert-to-militia.md): it walks to your nearest Manor or [Village](../buildings/village-wood.md) and takes up arms there, at no cost. Militia eat no food. With 80 hit points, a 20-point blow every 2 seconds and armour 7 from the front (2 on the sides, none behind) they count as heavy infantry, but they hold off raiders, not a real army. They don't go back to work on their own.

## Fähigkeiten <!-- #abilities -->

- **[Convert to Peasant](../commands/convert-to-peasant.md):** point at your own Manor or Village. The militiaman walks there, waits 2 seconds and becomes a peasant again.

## Stark gegen <!-- #strong-against -->

- **Raiders and light foot**: 18 a blow to an [Archer](archer.md), 15 to a [Vandavar Barbarian](vandavar.md).
- **Peasants and other civilians**, which have almost no armour.

## Schwach gegen <!-- #weak-against -->

- **Real soldiers.** A [Spearman](spearman.md) hits militia for 23 and takes 12; a [Knight](knight.md) kills one in four blows.
- **Their back**, armour 0.
- The [Archangel](michael.md) and similar demons make idle militia flee.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Entsteht aus:** [Bauern zur Miliz einziehen](../commands/convert-to-militia.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Gebäude, das sie ausbildet, und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Karren nehmen](../commands/take-cart.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Wieder zum Bauern machen](../commands/convert-to-peasant.md)
- [Angreifen](../commands/attack.md)
- [Besetzen](../commands/garrison.md)
- [Formieren](../commands/formation.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Call them up when the town is attacked and send them back to work with [Convert to Peasant](../commands/convert-to-peasant.md) afterwards.
- Every peasant under arms is a peasant not gathering, so keep it short.
- They can [form up](../commands/formation.md) like other heavy infantry; a Line makes them a little sturdier.
