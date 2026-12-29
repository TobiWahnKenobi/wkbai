---
title: Heiliger Krieger
order: 10
translation-of: 8a8197dd9685
---

# Heiliger Krieger

<!-- gen:icon -->
![Heiliger Krieger](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 20 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 180 |
| Rüstung | 12 (vorn 16, Seiten 9, hinten 6) |
| Nahkampfangriff | 37 alle 2,5 s |
| Tempo | 8,5 |
| Sichtweite | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The Holy Warrior is a holy knight from the [Holy Chapter](../buildings/holy-chapter.md): 180 hit points, a 37-point blow every 2.5 seconds, speed 8.5 and good armour all round (16 at the front, 9 on the sides, 6 behind), for 100 food and 20 gold. It is heavy cavalry that also heals and fights demons.

## Fähigkeiten <!-- #abilities -->

- **[Heal](../commands/monastic-knight-heal.md):** costs 10 charge a second and heals one ally within 5 m by 15 hit points a second (25 after [Surgery](../upgrades/surgery.md)). A full charge bar (30) gives three ticks, 45 hit points. When the patient is whole it moves on to the nearest wounded ally within 30 m. Siege engines and other repairable units can't be healed this way.
- **Heals itself** when it stands idle, hurt and with no enemy within 30 m, as long as it has charge.
- **[Exorcise Demons](../commands/exorcism.md):** 20 damage to a demonic unit within 70 m, shared with the target's demonic comrades within 10 m. It costs 15 charge.
- **Holy protection:** enemy spells fail on your units within 50 m of a Holy Warrior (Charm, Possess, Berserker Rage). It can't be charmed itself.
- The charge bar refills by about 1 a second.

## Stark gegen <!-- #strong-against -->

- **Archers and gunners**: 35 a blow to an [Archer](archer.md); 32 to a [Mangonel](mangonel.md).
- **Missiles**: arrows do little through armour 16 (an [Archer](archer.md) does 1, a [Huntress of the Dawn](pagan-archer.md) 4).
- **Pagan casters and demons** such as the [Succubus](succubus.md), which it hits hard and whose spells it blocks.

## Schwach gegen <!-- #weak-against -->

- **Formed pikes from the front**: a [Warrior of the Sun](pagan-pikeman.md) does 24 a blow, and a formed line makes it break off after one blow unless it is in a Wedge.
- **Monsters and giants**: a [Stone Elemental](stone-elemental-large.md) or the [Imperial War Elephant](war-elephant.md) outclass it.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Heiliges Kapitel](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Heiliges Kapitel](../buildings/holy-chapter.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](../buildings/maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Karren nehmen](../commands/take-cart.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Nahrungsrationen verteilen (Baron Artos, Formation)](../commands/artos-formation-supply.md)
- [Heilen](../commands/monastic-knight-heal.md)
- [Dämonen austreiben](../commands/exorcism.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Use [Heal](../commands/monastic-knight-heal.md) between fights to patch up the army; leave it idle out of reach of the enemy and it heals itself.
- Ride with your army against Pagans: its presence makes enemy succubus spells fail.
- Charge archers and engines in a [Wedge](../commands/formation.md) for a triple first blow.
