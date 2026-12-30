---
title: Reparieren
order: 10
translation-of: 32c791aae526
---

# Reparieren

<!-- gen:icon -->
![Reparieren](game:interface/icons/sic_repair.tga)
<!-- /gen:icon -->

## Rolle <!-- #role -->

Bauern setzen ein beschädigtes Gebäude instand, bezahlt wird aus deinem Vorrat. Wähle sie aus und klicke mit der rechten Maustaste auf ein beschädigtes Gebäude; der Mauszeiger zeigt das Reparatursymbol. Auch [König Artos](../units/hero-technological.md) kann reparieren.

## So funktioniert es <!-- #how-it-works -->

- **Ziel:** ein fertiges, beschädigtes Gebäude von dir oder einem Verbündeten, das nicht brennt (auch Mauern und Torhäuser). Einheiten und unfertige Fundamente lassen sich so nicht reparieren.
- **Reichweite:** Repariert wird aus bis zu 6,5 m Entfernung.
- **Tempo:** Jeder Arbeiter bringt 3 Festigkeit pro Sekunde. Bei Gutshöfen, Bergfrieden, Burgen und Palästen sind es 2 pro Sekunde, beim [Fort](../buildings/fort-wood.md) und bei der [Heiligen Festung](../buildings/fort-stone.md) 1 pro Sekunde. Mehrere Arbeiter ergänzen sich.
- **Kosten:** Eine volle Reparatur von null an kostet die Hälfte des Reparaturpreises des Gebäudes, und jede Sekunde wird der passende Anteil fällig. Der Reparaturpreis besteht aus Holz (Material); einige Gebäude verlangen auch Nahrung. Ein Goldanteil wird nicht berechnet. Beispiel: Ein [Dorf](../buildings/village-wood.md) hat einen Reparaturpreis von 300, es vom Trümmerhaufen ganz wiederherzustellen kostet also etwa 150 Material.
- **Keine Rohstoffe mehr:** Kann ein Arbeiter den nächsten Schritt nicht bezahlen, hält er inne und sieht alle 3 Sekunden wieder nach.
- **Feuer:** Brennt das Gebäude, bricht der Arbeiter die Reparatur ab und geht das [Feuer löschen](extinguish.md).
- **Danach:** Ist das Gebäude heil, geht der Arbeiter zu deinem nächsten beschädigten Gebäude im Umkreis von 50 m, an dem höchstens zwei andere reparieren. Gibt es keines mehr, hört er auf.
- **Grenzen:** Eine Einheit unter [Besessenheit](possess.md) kann nicht reparieren.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Bauer](../units/peasant.md), [König Artos](../units/hero-technological.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

## Tipps <!-- #tips -->

- Drei Arbeiter reparieren ein Gebäude dreimal so schnell und zahlen zusammen denselben Preis. Schicke also mehrere zu einem wichtigen Gebäude, das angegriffen wird.
