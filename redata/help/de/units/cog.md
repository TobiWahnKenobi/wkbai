---
title: Kogge
order: 10
translation-of: 11258b803fbc
---

# Kogge

<!-- gen:icon -->
![Kogge](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 25 Nahrung, 150 Holz, 10 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 700 |
| Rüstung | 5 (vorn 25, Seiten 10, hinten 5) |
| Nahkampfangriff | 20 alle 2 s |
| Tempo | 6 |
| Sichtweite | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Kogge ist das Transportschiff: Sie bringt Truppen, Karren und Belagerungsgeräte übers Wasser und kann Güter zwischen Häfen befördern. Sie hat 700 Trefferpunkte und Rüstung 25 am Bug, 10 an den Seiten und 5 am Heck, aber keine Waffe. Sie kostet 25 Nahrung, 150 Holz und 10 Gold im [Hafen](../buildings/dock-wood.md).

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Hafen](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Ausbildungsgebäude und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Halt](../commands/halt.md)
- [Rohstoffe abliefern (Kogge, Zielhafen)](../commands/cog-set-up-drop-off-dock.md)
- [Reparieren (im Hafen)](../commands/docking.md)
- [Die nächste gewählte Einheit einschiffen](../commands/pick-up-passenger.md)
- [An Land gehen](../commands/unload-passengers.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **Passagiere.** Sie fasst 40: Ein Soldat oder Reiter zählt 1, ein Karren 3, ein Rammbock, eine Bombarde oder ein Sprengkarren 5. Andere Schiffe, der Erzengel und Abaddon können nicht an Bord.
  - **[An Bord gehen](../commands/board-vessel.md)** (bei der Einheit) oder **[Die nächste gewählte Einheit einschiffen](../commands/pick-up-passenger.md)** (bei der Kogge): Einheiten steigen aus bis zu 6 m Entfernung ein; die Kogge wartet auf Einheiten, die bis zu 40 m entfernt sind.
  - **[An Land gehen](../commands/unload-passengers.md):** Jeder Passagier wird am nächstgelegenen Land abgesetzt. Die Kogge muss an Land liegen, das Truppen betreten können.
  - **Untergang.** Sinkt die Kogge auf See, ertrinken alle an Bord; in Ufernähe werden sie an Land gesetzt.
- **[Rohstoffe abliefern (Kogge, Zielhafen)](../commands/cog-set-up-drop-off-dock.md):** eine Nachschublinie übers Meer. Die Kogge wartet in deinem Hafen, bis dort mindestens 50 Güter liegen, lädt bis zu 500, bringt sie zum Zielhafen dieses Hafens in Übersee (oder zu deinem nächsten Hafen mit einer Straße zum Palast) und beginnt von vorn.
- **[Reparieren (im Hafen)](../commands/docking.md):** Im Umkreis von 25 m um deinen Hafen wird das Schiff um 10 Trefferpunkte pro Sekunde repariert, für 1 Holz pro Sekunde.

## Stark gegen <!-- #strong-against -->

- Nichts: Sie kann nicht angreifen.

## Schwach gegen <!-- #weak-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Kriegsschiffe.** Die Kugel einer [Galeasse](bombard-boat.md) richtet am Bug 25 und an der Seite 40 an; ein [Brander](fire-boat.md) an der Seite 20 pro Pfeil, drei Pfeile alle 2 s.
- **Sprengkarren an Bord**: Explodiert einer, ist die Kogge zerstört.

## Tipps <!-- #tips -->

- Räum das Wasser mit Kriegsschiffen frei, bevor du eine beladene Kogge losschickst.
- Dreh ihren Bug zum Feind: Rüstung 25 vorn gegenüber 10 an den Seiten.
- Setz Truppen dort an Land, wo das Ufer flach und offen ist, sonst kommen sie nicht von Bord.
