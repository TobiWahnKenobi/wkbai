---
title: Observatorium
order: 10
translation-of: 6ec4afb247fb
---

# Observatorium

<!-- gen:icon -->
![Observatorium](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 300 Holz, 300 Gold |
| Bauzeit | 140 s |
| Festigkeit (Zustand des Gebäudes) | 1000 |
| Reparaturkosten | 300 Holz, 300 Gold |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Observatorium blickt weit und plant große Werke: Es erforscht den [Tribok](../upgrades/trebuchet.md) und das [Fernrohr](../upgrades/telescope.md) und kann Aussichtspunkte setzen, die fernes Gebiet aufdecken. Es macht aus deinem Bergfried die Renaissance-Burg und schaltet viele späte Gebäude und Einheiten frei.

## Was es bewirkt <!-- #what-it-does -->

- **Forschung:** der [Tribok](../upgrades/trebuchet.md) und das [Fernrohr](../upgrades/telescope.md).
- **Aussichtspunkte:** Seine Aufladung steigt alle 1,9 Sekunden um 2, bis 100 (etwa 95 Sekunden). Ist es voll aufgeladen, wählst du mit der Schaltfläche für den Aussichtspunkt eine beliebige Stelle der Karte: Du siehst dort etwa 20 Sekunden lang rund 40 m weit, wobei das Sichtfeld schrumpft. Dann beginnt das Aufladen von vorn. Während einer Forschung geht das nicht.
- **Renaissance-Burg:** Ist das Observatorium fertig, wird dein Bergfried zur Renaissance-Burg.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 1000.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Feuer:** Jeder Brandpfeil, der trifft, setzt das Gebäude mit 5 % Wahrscheinlichkeit in Brand. Kümmert sich niemand darum, wächst das Feuer, bis das Gebäude niedergebrannt ist, und es kann auf Gebäude im Umkreis von 25 m überspringen. Lass Bauern das [Feuer löschen](../commands/extinguish.md).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Sägewerk](sawmill.md) oder Bau: [Der Weidenmann](wickerman.md) oder Bau: [Windmühle](windmill.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Forschung hier:** [Tribok](../upgrades/trebuchet.md), [Fernrohr](../upgrades/telescope.md)
- **Der Bau schaltet frei:** [Behemoth](../units/behemoth.md), [Sprengkarren](../units/explosive-cart.md), [Spinnendämon](../units/horde-spewer.md), [Inquisitor](../units/inquisitor.md), [Arkanum](arcanum.md), [Bank](bank.md), [Statue des Erzengels](michael-statue.md), [Skriptorium](scriptorium.md), [Universität](university.md), [Der Weidenmann](wickerman.md), [Ausbau zur Zinnenmauer](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Bauen](../commands/build.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Sieh dir die feindliche Stadt vor dem Angriff an: Ein [Aussichtspunkt](observation-point.md) zeigt, was dort steht.
- Mit einem Observatorium werden Bank, Universität, Skriptorium (mit einer Kathedrale) und Arkanum (mit einem Mondtempel) möglich.
