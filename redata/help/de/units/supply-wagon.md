---
title: Vorratswagen
order: 10
translation-of: 69f1cf69dbd0
---

# Vorratswagen

<!-- gen:icon -->
![Vorratswagen](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 150 Holz |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 5 alle 2 s |
| Tempo | 3,3 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Vorratswagen ist Feldlazarett und Munitionskarren. Er heilt mit deiner Nahrung verwundete Truppen in seiner Umgebung, füllt ihre Aufladebalken und kann Rohstoffsäcke einsammeln. Er kostet 100 Nahrung und 150 Holz, hat 100 Trefferpunkte und ist langsam (Tempo 3,3); wie andere Wagen kann er nicht in Wald und felsiges Gelände fahren. Pfeile schaden ihm wenig: Er erleidet nur ein Viertel ihres Schadens.

## Fähigkeiten <!-- #abilities -->

- **[Nahrungsrationen verteilen (Vorratswagen)](../commands/supply.md):** Der Wagen fährt zu einem verwundeten Verbündeten und heilt dann jede Sekunde alle verwundeten Verbündeten im Umkreis von 30 m um 5 Trefferpunkte (etwa 8 mit [Chirurgie](../upgrades/surgery.md)). Jede Heilung kostet dich 1 Nahrung. Er hört auf, wenn in der Nähe niemand mehr verletzt ist oder dir die Nahrung ausgeht. Belagerungsgeräte, Elementare und andere Einheiten, die nicht geheilt werden können, übergeht er.
- **[Nahrungsrationen verteilen (Formation)](../commands/formation-supply.md):** das Gleiche für alle verwundeten Mitglieder einer deiner Formationen.
- **Nachschub:** Deine Einheiten im Umkreis von 25 m (50 m mit [Nachschubwesen](../upgrades/logistics.md)) erhalten alle 5 Sekunden 10 Punkte zusätzlich in ihren Aufladebalken; damit füllt sich die Munition von Bogenschützen, Musketieren und Belagerungsgeräten viel schneller. Eine Einheit mit dem Befehl [Munition auffüllen](../commands/resupply.md) geht bis auf 10 m an den Wagen heran und wird dort geheilt.
- **[Rohstoffsack aufheben](../commands/supply-wagon-pick-up-sack.md):** Er lädt Güter aus Säcken auf (bis zu 800) und bringt sie in ein Lager.
- **Beim Bewachen** heilt er verwundete Verbündete im Umkreis von 15 m um die Einheit, die er bewacht.

## Stark gegen <!-- #strong-against -->

- Im Kampf nichts (ein Schlag mit 5 Schaden).

## Schwach gegen <!-- #weak-against -->

- **Jeder Soldat**, vor allem Kavallerie. Er ist leichte Beute: Für schwere Kavallerie gehört er zu den besten Zielen.
- Auch für **Belagerungsgeräte** ist er das beste Ziel.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Lagerhaus](../buildings/warehouse-stone.md)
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
- [Halt](../commands/halt.md)
- [Verhören](../commands/interrogate.md)
- [Nahrungsrationen verteilen (Formation)](../commands/formation-supply.md)
- [Nahrungsrationen verteilen (Vorratswagen)](../commands/supply.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Rohstoffsack aufheben (Vorratswagen)](../commands/supply-wagon-pick-up-sack.md)
- [Munition auffüllen](../commands/resupply.md)
- [Rohstoffe abliefern (an ein Gebäude)](../commands/deliver-resources-to-deliverable-building.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Stell auf einem langen Kriegszug einen Vorratswagen dicht hinter eine Formation, dann müssen die Soldaten weder zum Heilen nach Hause laufen, noch gehen ihnen die Pfeile aus.
- Behalte deine Nahrung im Auge: Jeder geheilte Trefferpunkt kostet welche.
- Bewache ihn mit ein paar Speerkämpfern; geht er fern der Heimat verloren, bleibt die Armee ohne Heilung.
