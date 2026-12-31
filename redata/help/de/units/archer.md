---
title: Bogenschütze
order: 10
translation-of: ece76fd146b8
---

# Bogenschütze

<!-- gen:icon -->
![Bogenschütze](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 60 Nahrung, 20 Holz |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 50 |
| Rüstung | 6 (vorn 2, Seiten 1, hinten 0) |
| Nahkampfangriff | 15 alle 1,5 s |
| Fernkampfangriff | 15 alle 3,2 s, Reichweite 70 m |
| Tempo | 5,5 |
| Sichtweite | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Bogenschütze ist der einfache Fernkämpfer: 60 Nahrung und 20 Holz in der [Kaserne](../buildings/barracks-stone.md), ganz ohne Forschung. Er schießt alle 3,2 Sekunden einen Pfeil mit 15 Schaden bis zu 70 m weit, hat aber nur 50 Trefferpunkte und Rüstung 2 vorn und 0 hinten.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kaserne](../buildings/barracks-stone.md)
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
- [Erobern](../commands/capture.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Stellung halten (Formation)](../commands/hold-ground.md)
- [Plänkeln](../commands/skirmish-mode.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Munition auffüllen](../commands/resupply.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Karren nehmen](../commands/take-cart.md)
- [Pfeil schießen](../commands/fire-arrow.md)
- [Aas fressen](../commands/eat-carrion.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

- **[Pfeil schießen](../commands/fire-arrow.md):** 15 Schaden, etwa alle 3,2 s ein Pfeil, Reichweite 70 m. Sieht er sein Ziel nicht direkt, schießt er im hohen Bogen über Mauern und Hügel, dann aber weniger genau.
- **Munition:** 6 Pfeile. Munition füllt sich von selbst um etwa 1 Punkt pro Sekunde auf, schneller im Umkreis von 25 m um einen [Vorratswagen](supply-wagon.md) (50 m mit [Nachschubwesen](../upgrades/logistics.md)). Von allein ist ein Pfeil nach etwa 14 s wieder da.
- **Brandpfeile.** Sind die [Brandpfeile](../upgrades/flaming-arrow.md) erforscht (im [Gildenhaus](../buildings/guildhall-stone.md)), schießen Bogenschützen auf Gebäude, Schiffe und Sprengkarren von selbst mit brennenden Pfeilen. Ein Brandpfeil verbraucht Munition für zwei Pfeile. Ein getroffenes Gebäude kann je nach Brandschutz Feuer fangen, und das Feuer greift auf Gebäude im Umkreis von 25 m über.
- **[Plänkeln](../commands/skirmish-mode.md):** weicht vor näher kommenden Feinden auf 30 m zurück und schießt dabei weiter.
- **[Karren nehmen](../commands/take-cart.md)** und **[Aas fressen](../commands/eat-carrion.md)** (ein verletzter Bogenschütze kann Hammelfleisch essen).

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Ungepanzerte Truppen.** Ein Pfeil richtet bei einem Bauern oder Speerwerfer 14 Schaden an, bei einem Bogenschützen oder Musketier 13, bei einer Berittenen Jägerin 13.
- **Musketiere**: Das Spiel stuft Bogenschützen gegen Musketiere besser ein als umgekehrt, und Bogenschützen können über Deckung hinwegschießen, Musketiere nicht.
- **Kavallerie von der Seite oder von hinten**: 10 in die Flanke eines Ritters, 14 in den Rücken, gegenüber 3 von vorn.

## Schwach gegen <!-- #weak-against -->

- **Rüstung von vorn.** Ein Ritter steckt von vorn 3 ein, ein [Waffenknecht](pikeman.md) 3, ein [Imperialer Pikenier](man-at-arms.md) 1.
- **Alles mit Pfeilschutz.** Belagerungsgeräte, Geistliche, Vorratswagen, Elementare, der Behemoth, Abaddon und der Erzengel erleiden nur ein Viertel des Pfeilschadens: Gegen die Vorderseite eines Mangonels ist das gar nichts.
- **Schwere Kavallerie.** Ein Ritter tötet einen Bogenschützen mit zwei Schlägen (je 27); jede Art schwerer Kavallerie gilt als gut gegen Bogenschützen.

## Tipps <!-- #tips -->

- Stell Bogenschützen hinter Speerkämpfer oder Pikeniere und lass sie über die Linie hinwegschießen.
- Ziele auf Flanken und Rücken; von vorn spüren gepanzerte Truppen Pfeile kaum.
- Halte in langen Kämpfen einen Vorratswagen in ihrer Nähe; 6 Pfeile sind schnell verschossen.
- Setze gegen Belagerungsgeräte Musketiere oder eigene Geräte ein, keine Bogenschützen.
