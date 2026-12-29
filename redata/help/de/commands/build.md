---
title: Bauen
order: 10
translation-of: de00c4b31f3e
---

# Bauen

<!-- gen:icon -->
![Bauen](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Rolle <!-- #role -->

Bauen ist die Arbeit, mit der ein Gebäude aus seinem Fundament emporwächst. In wkbai klickst du nicht auf eine Schaltfläche namens „Bauen“: Das Baumenü zeigt für jedes Gebäude, das die Einheit errichten kann, eine eigene Schaltfläche. Wähle eines, setze es ([Gebäude platzieren](../controls/building-placement.md)), und die ausgewählten Bauleute gehen hin und fangen an.

## So funktioniert es <!-- #how-it-works -->

- **Wer was baut:** [Bauern](../units/peasant.md) errichten die Gebäude deiner Stadt. Nur der [Sappeur](../units/sapper.md) darf Belagerungsgeräte und [Sprengminen](../buildings/explosive-mine.md) bauen; nur die [Hohepriesterin](../units/high-priestess.md) darf den [Steinkreis](../buildings/henge.md) errichten.
- **Abstand:** Gebaut wird aus bis zu 6,5 m Entfernung von der Baustelle.
- **Fortschritt:** Jeder Schlag in der Arbeitsbewegung fügt den gleichen Anteil der Festigkeit hinzu. Wie groß er ist, bestimmt die Bauzeit des Gebäudes; große Gebäude brauchen also viel mehr Schläge als kleine (eine [Kathedrale](../buildings/cathedral-stone.md) macht zehnmal so viel Arbeit wie ein [Hafen](../buildings/dock-wood.md)).
- **Mehrere Bauleute:** Ihre Schläge zählen einfach zusammen. Zu zweit geht es doppelt so schnell, zu dritt dreimal; eine Obergrenze gibt es nicht.
- **Kosten:** Den Preis bezahlst du, wenn du das Fundament setzt. Das Bauen selbst kostet nichts mehr.
- **Schäden während des Baus:** Wurde die Baustelle getroffen, während sie wuchs, fehlt ihr am Ende der Arbeit noch Festigkeit. Sie gilt dann als beschädigtes Gebäude, und die Bauleute gehen zum [Reparieren](repair.md) über, das Rohstoffe kostet.
- **Wenn es fertig ist:** Aus dem Gerüst wird das fertige Gebäude, und alle Bauleute hören auf. Jeder geht dann zum nächsten unfertigen Fundament im Umkreis von 50 m weiter; wer an einer Mauer baut, geht zum nächsten Mauerstück ([Mauer bauen](build-wall.md)).
- **Grenzen:** Eine besessene Einheit (siehe [Besessenheit](possess.md)) kann nicht bauen.

> **wkbai.** In den Spieldaten gibt es auch eine einfache Schaltfläche „Bauen“; das Befehlsfeld von wkbai lässt sie weg und zeigt nur die Schaltflächen „<Gebäude> bauen“.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Bauer](../units/peasant.md), [Hohepriesterin](../units/high-priestess.md), [Observatorium](../buildings/observatory.md), [Sappeur](../units/sapper.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

