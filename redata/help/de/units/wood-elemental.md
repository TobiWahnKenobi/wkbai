---
title: Holzelementar
order: 10
translation-of: 1f9e03c6ea13
---

# Holzelementar

<!-- gen:facts -->
```facts
blueprint: Wood Elemental
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 50 Gold |
| Trefferpunkte | 200 |
| Rüstung | 20 (vorn 15, Seiten 15, hinten 15) |
| Nahkampfangriff | 40 alle 2 s |
| Schaden an Gebäuden | 10 pro Schlag |
| Tempo | 5 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Wood Elemental is a tree woken by an [Arch Druid](arch-druid.md): 200 hit points, a 40-point blow every 2 seconds with a long reach, armour 15 on every side and speed 5. It is a demon: it eats nothing and can't be healed.

## Fähigkeiten <!-- #abilities -->

- **[Awaken Wood Elemental](../commands/awaken-wood-elemental.md):** the druid stands next to a tree and spends 75 charge. The tree shrinks for 15 seconds and the elemental steps out of it. No building is needed.
- **Lasts** until it is killed or its druid dies; then it turns back into a tree.
- While it lives, its druid's charge refills a quarter slower; that comes back when the elemental dies.
- It takes only a quarter of an arrow's damage.

## Stark gegen <!-- #strong-against -->

- **Archers and light foot**: 38 a blow to an [Archer](archer.md), and arrows do nothing through its armour.
- **Spearmen**: 32 a blow through a [Spearman](spearman.md)'s front, which does 15 back.

## Schwach gegen <!-- #weak-against -->

- **Exorcism**: a [Priest](priest.md) does 100 to it, half its hit points.
- **Heavy infantry**: a [Man-at-Arms](pikeman.md) does 20 a blow, a [Warrior of the Sun](pagan-pikeman.md) 25.
- **Gunners**: bullets do 5 a shot, arrows nothing.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Entsteht aus:** [Holzelementar erwecken](../commands/awaken-wood-elemental.md)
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
- [Halt](../commands/halt.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- It is cheap: wake one in any wood next to a fight, and wake more while the druid has charge.
- Use its speed (5) and reach to catch archers.
- Keep it away from enemy priests.
