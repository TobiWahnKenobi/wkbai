---
title: Inquisitor
order: 10
translation-of: baeb7710b483
---

# Inquisitor

<!-- gen:icon -->
![Inquisitor](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 50 Gold |
| Nahrungsverbrauch | 6 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Fernkampfangriff | 30 alle 5 s, Reichweite 70 m |
| Schaden an Gebäuden | 25 pro Geschoss |
| Tempo | 4 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Inquisitor ist der imperiale Hexenjäger aus der [Kathedrale](../buildings/cathedral-stone.md). Er verbrennt Ketzer, treibt Dämonen aus, verbannt sie und schleudert aus 70 m Entfernung heiliges Feuer auf Feinde. Er hat 100 Trefferpunkte, Rüstung 5 vorn und Pfeilschutz.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kathedrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Statue des Erzengels](../buildings/michael-statue.md) oder Bau: [Observatorium](../buildings/observatory.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Einen Ketzer verbrennen](../commands/burn-heretic.md)
- [Dämonen austreiben](../commands/exorcism.md)
- [Dämon verbannen](../commands/banish.md)
- [Verhören](../commands/interrogate.md)
- [Heilige Flamme](../commands/holy-fire.md)
- [Beten](../commands/pray-at-church.md)
- [Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)
- [Munition auffüllen](../commands/resupply.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

Seine Kräfte zehren von seinem eigenen Aufladebalken mit 90 Punkten, der sich von selbst um etwa 1 Punkt pro Sekunde füllt. Vorratswagen füllen ihn nicht.

- **[Heilige Flamme](../commands/holy-fire.md):** 15 Punkte pro Schuss, ein voller Balken reicht also für 6 Schuss. Etwa alle 5 s ein Schuss, Reichweite 70 m, braucht freie Sicht. 30 Schaden und 25 Schaden an Gebäuden; Einheiten im Umkreis von 8 m um den Einschlag erleiden ein Zehntel. **Gegen Dämonen wirkt sie doppelt.**
- **[Dämonen austreiben](../commands/exorcism.md):** 15 Punkte, 70 m, nur auf einen Dämon. 200 Schaden, verteilt auf die Dämonen dieses Spielers im Umkreis von 10 m um das Ziel: Ein einzelner Dämon bekommt die ganzen 200 ab.
- **[Dämon verbannen](../commands/banish.md):** 50 m, braucht mindestens 20 Punkte. Es kostet 1 Punkt für je 17 Trefferpunkte, die der Dämon noch hat; reichen deine Punkte, wird der Dämon zum Palast seines Besitzers zurückgeschickt.
- **[Einen Ketzer verbrennen](../commands/burn-heretic.md):** Er geht zu einem Bauern, der Ketzerei predigt, und verbrennt ihn.
- **[Beten](../commands/pray-at-church.md)** in einer Kirche (Frömmigkeit 4: Wer dort betet, bringt mehr mit zurück) und **[Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)** in einer Kathedrale; das füllt den Vorrat für die Taten Gottes des [Bischofs](bishop.md), etwa 0,9 pro Sekunde und Inquisitor.

Dämonen sind die Schnatternde Horde, der Sukkubus, die Hohepriesterin, der Erzdruide, der Spinnendämon, der Todeswurm, die Fomorische Bestie, die Elementare, der Behemoth und Abaddon.

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Heidnische Zauberkundige und Ungeheuer.** Die Heilige Flamme richtet bei einem [Erzdruiden](arch-druid.md) oder Spinnendämon 58 an, bei einem [Sukkubus](succubus.md) oder einer [Hohepriesterin](high-priestess.md) 55, selbst bei einem Behemoth oder Abaddon 35. Eine Austreibung richtet bis zu 200 an.
- **Bogenschützen**: Dank seines Pfeilschutzes richtet ein Pfeil von vorn nichts bei ihm aus. Das Spiel stuft ihn als gut gegen Bogenschützen und Belagerungsgeräte ein.

## Schwach gegen <!-- #weak-against -->

- **Gewöhnliche Soldaten.** Gegen einen Ritter richtet seine Heilige Flamme nur 18 an, und er hat 100 Trefferpunkte: Ein Ritter fügt ihm 24 pro Schlag zu, eine Kugel 15.
- **Leerer Balken**: 6 Schuss, danach etwa 15 s für jeden weiteren.

## Tipps <!-- #tips -->

- Schick Inquisitoren gegen feindliche Sukkuben, Druiden, Priesterinnen und Ungeheuer; dort lohnen sie sich.
- Heb dir eine Austreibung für den größten Dämon auf oder für eine dichte Gruppe von Dämonen.
- Halte schwere Infanterie vor ihm; eine Linie halten kann er nicht.
