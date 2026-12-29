---
title: Ritter
order: 10
translation-of: e9090f1b505f
---

# Ritter

<!-- gen:icon -->
![Ritter](game:interface/icons/characters/unaligned_knight.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Knight
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 15 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 180 |
| Rüstung | 14 (vorn 12, Seiten 5, hinten 1) |
| Nahkampfangriff | 29 alle 2,5 s |
| Tempo | 8,5 |
| Sichtweite | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Ritter ist die imperiale schwere Kavallerie: 180 Trefferpunkte, Rüstung 12 vorn, 5 an den Seiten und 1 hinten und ein Schlag mit 29 Schaden bei Tempo 8,5. Er kostet 100 Nahrung und 15 Gold und benötigt [Rittertum](../upgrades/chivalry.md) oder eine [Statue des Erzengels](../buildings/michael-statue.md).

![Ritter stürmen im Keil gegen feindliche Bogenschützen](shot:gamedata-knight-charge)

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Ställe](../buildings/stables.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Rittertum](../upgrades/chivalry.md) oder Bau: [Statue des Erzengels](../buildings/michael-statue.md)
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
- [Besetzen](../commands/garrison.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **Keil.** Im [Keil](../mechanics/formations.md) richtet der erste Schlag jedes Reiters dreifachen Schaden an.
- **Abdrehen.** Trifft ein Reiter formierte schwere Infanterie von vorn und reitet dabei nicht im Keil, dreht er nach dem Schlag ab und reitet 25–35 m weg.
- **[Karren nehmen](../commands/take-cart.md):** Er kann einen Karren übernehmen, dessen Fahrer getötet wurde.
- **[Statue des Erzengels](../buildings/michael-statue.md):** Ist sie fertig, werden alle deine Ritter zu [Imperialen Rittern](celestial-knight.md).

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Schützen.** 27 pro Schlag bei einem Bogenschützen oder Musketier: jeweils zwei Schläge. Pfeile richten von vorn 3 bei ihm an, Kugeln 8.
- **Belagerungsgeräte**: 24 pro Schlag bei einem Mangonel oder einer Bombarde; Belagerungsgeräte gelten als schlecht gegen schwere Kavallerie.
- **Flanken und Rücken der Infanterie**: 23 in die Flanke eines [Waffenknechts](pikeman.md), 28 in den Rücken.

## Schwach gegen <!-- #weak-against -->

- **Piken und Speere von vorn.** Ein [Waffenknecht](pikeman.md) richtet bei ihm 23 an, ein [Imperialer Pikenier](man-at-arms.md) 26, ein [Krieger der Sonne](pagan-pikeman.md) 28, und von vorn dreht er nach einem Schlag ab, wenn er nicht im Keil angreift. Das Spiel stuft Piken, Speere und Miliz als gut gegen schwere Kavallerie ein.
- **Leichte Kavallerie**: Speerwerfer und berittene Bogenschützen gelten als gut gegen ihn, und er holt sie nicht ein.
- **Im Handgemenge festsitzen**: Seine hintere Rüstung beträgt 1.

## Tipps <!-- #tips -->

- Stürme gegen Bogenschützen, Belagerungsgeräte und die Flanken der Infanterie; meide die Vorderseite einer Pikenlinie.
- Bilde vor dem Sturm einen Keil: Der erste Schlag richtet dreifachen Schaden an.
- Seine hintere Rüstung beträgt 1: Steckt er im Handgemenge fest, zieh ihn heraus und stürme erneut.
