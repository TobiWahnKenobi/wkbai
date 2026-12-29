---
title: Feuer löschen
order: 10
translation-of: 18debb2faf1c
---

# Feuer löschen

<!-- gen:icon -->
![Feuer löschen](game:interface/icons/sic_Extinguish.tga)
<!-- /gen:icon -->

## Rolle <!-- #role -->

Schickt [Bauern](../units/peasant.md) los, um ein brennendes Gebäude zu löschen. Rechtsklicke auf ein Gebäude in Flammen; der Mauszeiger wird zum Löschzeiger.

## So funktioniert es <!-- #how-it-works -->

- **Ziel:** Ein brennendes Gebäude von dir oder einem Verbündeten.
- **Das Feuer:** Es beginnt klein und frisst etwa alle 3 Sekunden 3 Festigkeit. Jedes Mal kann es um 1,5 wachsen, bis auf 27; je besser der Brandschutz des Gebäudes, desto seltener wächst es ([Feuer](../mechanics/buildings-and-construction.md#fire)).
- **Wirkung:** Jeder Wasserguss eines Bauern nimmt dem Feuer 1 von seiner Stärke. Bei null ist das Feuer aus.
- **Mehrere Bauern:** Ihre Wassergüsse zählen zusammen; ein großes Feuer braucht also viele Bauern.
- **Danach:** Alle Bauern, die dieses Feuer bekämpft haben, gehen zum nächsten brennenden Gebäude von dir oder einem Verbündeten im Umkreis von 70 m, an dem weniger als zwei Bauern löschen. Brennt nichts mehr, fangen sie an, dein nächstes beschädigtes Gebäude im Umkreis von 50 m zu [reparieren](repair.md).
- **Grenzen:** Eine besessene Einheit (siehe [Besessenheit](possess.md)) kann den Befehl nicht ausführen.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

## Tipps <!-- #tips -->

- Handle früh: Ein junges Feuer braucht nur ein paar Wassergüsse, ein ausgewachsenes 27.
