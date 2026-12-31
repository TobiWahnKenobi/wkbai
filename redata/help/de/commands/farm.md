---
title: Bauernhof
order: 10
translation-of: 2d881a4eab21
---

# Bauernhof

<!-- gen:icon -->
![Bauernhof](game:interface/icons/sic_farm.tga)
<!-- /gen:icon -->

## Rolle <!-- #role -->

Schickt einen [Bauern](../units/peasant.md) aufs Feld, um Nahrung zu erzeugen. Rechtsklicke auf einen Bauernhof; der Mauszeiger wird zum Nahrungszeiger. Ein Feldarbeiter erhöht außerdem deine ernährbare Bevölkerung, und die bestimmt, wie groß eine Armee sein darf, die du ernähren kannst.

## So funktioniert es <!-- #how-it-works -->

- **Ziel:** Ein Bauernhof von dir oder einem Verbündeten, auf dem niemand arbeitet. Ein Feldarbeiter pro Hof: Ist er besetzt, sucht der Bauer deinen nächsten freien Hof, den er erreichen kann, und gibt auf, wenn es keinen gibt.
- **Ertrag:** Jeder Hackenschlag bringt je nach Boden des Hofs Nahrung: 1,5 auf einem Fruchtbaren Bauernhof, 1 auf einem [Normalen Bauernhof](../buildings/standard-farm.md), 0,5 auf einem Kargen Bauernhof. Bei 10 ist er voll beladen.
- **Windmühle:** Steht auf dem Heimweg im Umkreis von 40 m eine [Windmühle](../buildings/windmill.md) von dir oder einem Verbündeten, hält er dort 6 Sekunden an, und seine Ladung zählt doppelt (×2,5 mit [Verbesserte Windmühle](../upgrades/advanced-windmill.md)).
- **Maibaum:** Tanzt ein Feldarbeiter an seinem Ruhetag (bei jedem siebten Gang) an einem [Maibaum](../buildings/maypole.md) im Umkreis von 50 m, arbeitet er von da an 1,5-mal so schnell (1,8-mal mit dem [Beltane-Fest](../upgrades/festival-of-beltane.md), 2,2-mal mit dem [Samhain-Fest](../upgrades/festival-of-samhain.md), 2,5-mal mit dem [Segen der Göttin](../upgrades/sacrifice-for-fertility.md)). Betet er stattdessen in einer Kirche, ist das wieder dahin ([Kirche und Maibaum](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Ernährbare Bevölkerung:** Solange er auf dem Feld arbeitet, deckt jeder Feldarbeiter 4 Nahrung vom Verbrauch der Armee (6 mit [Schwerer Pflug](../upgrades/heavy-plough.md), 10 mit [Pferdegeschirr](../upgrades/horse-harness.md), 15 mit [Fruchtfolge](../upgrades/crop-rotation.md)). Siehe [Nahrung, Bevölkerung und Verbrauch](../mechanics/population-and-food.md).
- **Abzug bei der Lieferung:** Ein Teil jeder Ladung geht an deine Armee, und zwar der Anteil, den ihr Verbrauch an deiner ernährbaren Bevölkerung ausmacht ([der Abzug für den Nahrungsverbrauch](../mechanics/population-and-food.md#the-upkeep-penalty)).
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

- Ist ein Bauernhof fertig, fängt einer seiner Erbauer von selbst an, ihn zu bestellen.
- Feldarbeiter sind wichtiger für die Bevölkerung, die sie ernähren, als für die Nahrung selbst: Lass genug von ihnen arbeiten, bevor du eine Armee aufbaust.
- Fruchtbarer Boden bringt dreimal so viel Nahrung wie karger; setze Bauernhöfe dorthin, wo der Boden gut ist ([Bauernhöfe und der Boden](../mechanics/resources.md#farms-and-the-ground)).
