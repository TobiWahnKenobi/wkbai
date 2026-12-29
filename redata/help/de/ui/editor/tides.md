---
title: Gezeiten
order: 87
translation-of: 78214bfd01bc
---

# Gezeiten <!-- #tides -->

Der Abschnitt **Gezeiten** legt fest, wie weit das offene Meer auf deiner Karte bei Niedrigwasser fällt, in Spielen mit [Ebbe und Flut](../frontend/skirmish/wind.md#ebb-and-tide) aus der Lobby. Er erscheint in jedem Modus des [Karteneditors](index.md), unter [Klima](climate.md); klicke auf seinen Titel, um ihn zu öffnen.

Die Wasserlinie der Karte ist das Springhochwasser: Die Gezeiten senken das Meer nur von dort aus ab, bei Springtide um den ganzen Tidenhub und bei Nipptide um 37 % davon ([Ebbe und Flut](../../mechanics/tides.md)). Seen und Flüsse haben keine Gezeiten.

## Der Tidenhub <!-- #the-range -->

- **Automatischer Tidenhub** (am Anfang an): Das Spiel berechnet den Tidenhub aus der Karte: 1,5 m an einer offenen Küste, weniger in einem Meer, das fast ganz von Land umschlossen ist, mehr über flachem Meeresboden und in Buchten (höchstens 3 m).
- **Springtidenhub (offene Küste):** wenn der automatische Tidenhub aus ist, der Tidenhub einer offenen Küste bei Springtide, 0 bis 3 m. Flacher Meeresboden und Buchten bekommen weiterhin mehr.

## Zeit des Hochwassers <!-- #time-of-high-water -->

Wann am Tag das Hochwasser kommt, als Anteil eines halben Tages (0 bis 0,99). Die beiden Hochwasser eines Tages verschieben sich um diesen Betrag.

## Der eigene Tidenhub jeder Region <!-- #each-regions-own-range -->

Hat die Karte mehr als eine Meeresregion ([Meeresregionen](water.md#sea-regions-wind)), gibt es für jede eine Zeile mit ihrem Buchstaben (A bis H) und Namen: Setze ein Häkchen bei **eigener Tidenhub**, um dieser Region mit dem Regler daneben einen eigenen zu geben. Ohne Häkchen gilt der Tidenhub der Karte.

## Hoch- und Niedrigwasser zeigen <!-- #preview-high-and-low-water -->

- **Hochwasser zeigen** und **Niedrigwasser zeigen** schalten die Gezeiten im Editor ein, bei Springtide, und stellen die Stunde auf dieses Hoch- oder Niedrigwasser. So siehst du, wo das Watt frei wird und wo Boote ihr Wasser verlieren.
- **Gezeiten aus** setzt das Meer auf die Linie der Karte zurück.

## Der Bericht <!-- #the-report -->

Unter den Schaltflächen steht für jede Meeresregion ihr Spring- und Nipptidenhub (und „(abgeschlossen)“ bei einem von Land umschlossenen Meer) und was das Springniedrigwasser auf der Karte bewirkt: wie viele Felder Watt es freigibt (bei Hochwasser zu tief zum Waten, bei Niedrigwasser zu durchwaten), wie viel Meeresboden trockenfällt und wo Boote ihr Wasser verlieren. Bei einer Karte ohne offenes Meer steht dort, dass sie keine Gezeiten hat.

## Speichern <!-- #saving -->

[Speichern](saving.md#save-map) schreibt die Gezeiten in die Datei `map.json` der Karte, als `environment.tides` ([wkbais Kartenformat](map-format.md)), sobald du sie geändert hast.

> wkbai: Das Originalspiel hat keine Gezeiten.
