---
title: Material sammeln
order: 10
translation-of: 1f10e4cf3e27
---

# Material sammeln

<!-- gen:icon -->
![Material sammeln](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## Rolle <!-- #role -->

Schickt [Bauern](../units/peasant.md) zum Holzfällen; aus dem Holz wird dein Material. Rechtsklicke auf einen Baum; der Mauszeiger wird zum Holzfällerzeiger.

## So funktioniert es <!-- #how-it-works -->

- **Ziel:** Ein Baum, der noch Holz hat und an dem weniger als fünf Holzfäller arbeiten.
- **Tempo:** 1 Holz pro Hieb, ein Hieb alle 2 Sekunden. Seine Traglast von 10 hat ein Bauer nach etwa 20 Sekunden beisammen.
- **Bäume gehen zur Neige:** Ein Baum ohne Holz verschwindet. Der Holzfäller nimmt sich dann den nächsten Baum vor, an dem noch Platz ist, im Umkreis von 25 m um seinen letzten.
- **Heimweg:** Voll beladen geht er zum nächsten [Gutshof](../buildings/manor.md) (auch als Bergfried, Burg oder Palast), [Lagerhaus](../buildings/warehouse-stone.md) oder [Dorf](../buildings/village-wood.md) von dir und kommt dann zurück, um mehr zu holen ([Rohstoffe abliefern](deliver-resources-to-deliverable-building.md)).
- **Sägewerk:** Steht auf dem Weg im Umkreis von 40 m ein [Sägewerk](../buildings/sawmill.md) von dir oder einem Verbündeten, hält er dort 6 Sekunden an, und seine Ladung zählt doppelt (×2,5 mit [Verbessertes Sägewerk](../upgrades/advanced-sawmill.md)).
- **Ruhetag:** Bei jedem siebten Gang besucht er eine Kirche oder einen Maibaum in der Nähe, falls es dort so etwas gibt ([Kirche und Maibaum](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Grenzen:** Höchstens fünf Holzfäller an einem Baum. Eine besessene Einheit (siehe [Besessenheit](possess.md)) kann den Befehl nicht ausführen.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

## Tipps <!-- #tips -->

- Wälder nahe an einem Dorf oder am Gutshof sparen Laufzeit; ein Sägewerk am Waldrand verdoppelt jede Ladung.
- Setzt du den Sammelpunkt eines Gebäudes auf einen Baum, gehen neue Bauern von dort direkt zum Holzfällen.
