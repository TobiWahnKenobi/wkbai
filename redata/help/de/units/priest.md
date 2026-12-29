---
title: Priester
order: 10
translation-of: 079456174683
---

# Priester

<!-- gen:icon -->
![Priester](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 150 Nahrung, 150 Holz |
| Nahrungsverbrauch | 4 |
| Trefferpunkte | 80 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The priest is the Imperial holy man from the [Church](../buildings/church-stone.md), for 150 food and 150 wood. He doubles the damage of your troops, burns demons, unmasks spies and succubi, and makes your peasants work harder. He has only 80 hit points and a 15-point blow, but arrows hardly hurt him: he takes a quarter of an arrow's damage.

## Fähigkeiten <!-- #abilities -->

- **Charge:** his spells use a charge bar of 60, which refills by about 1 a second.
- **[Bless](../commands/bless.md)** (60 charge, range 50 m): the target and up to 7 of its nearest allies within 20 m deal **double damage**, hand to hand and with missiles, for 30 seconds. A blessing also lifts a curse. A priest set to [guard](../commands/guard.md) a unit blesses it by himself when he has the charge.
- **[Exorcise Demons](../commands/exorcism.md)** (15 charge, range 70 m): 100 damage to a demonic unit, shared out with that player's demonic units within 10 m of it. Demonic units are the [Succubus](succubus.md), [High Priestess](high-priestess.md), [Arch Druid](arch-druid.md), the elementals, the [Fomorian Beast](rock-thrower.md), [DeathWyrm](infernal-engine.md), [Spider Demon](horde-spewer.md), [Gibbering Horde](gibbering-horde.md), [Behemoth](behemoth.md) and [Abaddon](abaddon.md).
- **[Burn a Heretic](../commands/burn-heretic.md):** burns a preaching heretic (a peasant possessed by a succubus) and frees the peasants who were listening to it. No charge needed.
- **Unmasking:** enemy spies, succubi and possessed peasants that come within his sight (25 m) lose their disguise.
- **Holy protection:** enemy spells (Charm, Possess, Berserker Rage) fail on your units within 50 m of him.
- **[Pray](../commands/pray-at-church.md):** point him at a Church nobody else is using. While he prays there, your peasants stop to pray at that Church after every seventh delivery and come back able to carry 1 more unit of goods.
- **[Pray for Righteousness](../commands/pray-for-righteousness.md):** at your Cathedral or a building making the Sacrifice for the Archangel, he speeds it up (0.3 every 1.1 seconds).

## Stark gegen <!-- #strong-against -->

- **Demons and Pagan casters**: one exorcism takes 100 hit points off a lone [Succubus](succubus.md) (who has 100).
- **Spies and possessed peasants**, which he unmasks.
- **Archers**: their arrows barely scratch him.

## Schwach gegen <!-- #weak-against -->

- **Any soldier that reaches him**, especially cavalry and gunners (bullets do their full damage less his armour 5).
- A demon standing in a group shares the exorcism with the others, so each takes less.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kirche](../buildings/church-stone.md)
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
- [Halt](../commands/halt.md)
- [Dämonen austreiben](../commands/exorcism.md)
- [Verhören](../commands/interrogate.md)
- [Einen Ketzer verbrennen](../commands/burn-heretic.md)
- [Segen](../commands/bless.md)
- [Angreifen](../commands/attack.md)
- [Beten](../commands/pray-at-church.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Flieht](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- [Bless](../commands/bless.md) your front line just before it meets the enemy; 30 seconds of double damage wins most fights.
- Keep a priest with every army facing Pagans: he unmasks succubi and makes their spells fail.
- Exorcise lone demons; against a crowd the damage is spread thin.
- Put an idle priest to [Pray](../commands/pray-at-church.md) at home.
