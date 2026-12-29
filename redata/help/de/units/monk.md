---
title: Mönch
order: 10
translation-of: e32dd917e806
---

# Mönch

<!-- gen:icon -->
![Mönch](game:interface/icons/characters/celestial_monk.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monk
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 10 Nahrung |
| Trefferpunkte | 80 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 8 alle 2 s |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Mönch ist ein Heiler. Ein fertiges [Kloster](../buildings/monastery.md) oder [Heiliges Kapitel](../buildings/holy-chapter.md) bringt einen Mönch mit; eine Schaltfläche, um weitere auszubilden, gibt es nicht, ein toter Mönch wird also nicht ersetzt. Mönche nehmen überhaupt keine Befehle an: Sie arbeiten von selbst.

## Fähigkeiten <!-- #abilities -->

- **Heilen:** Alle 4 Sekunden suchen die Mönche eines Klosters nach verwundeten Verbündeten im Umkreis von 50 m, gehen zu ihnen und heilen sie schnell (15 Trefferpunkte jede halbe Sekunde, 25 mit [Chirurgie](../upgrades/surgery.md)), ohne Kosten. Sind alle gesund, gehen sie ins Kloster zurück.
- **Verstecken:** Kommt ein feindlicher Soldat auf 50 m heran, schließen sich die Mönche im Kloster ein, bis die Gefahr vorüber ist.
- **Heiliger Schutz:** Bei deinen Einheiten im Umkreis von 50 m um einen Mönch schlagen feindliche Zauber (Bezaubern, Besessenheit, Berserkerwut) fehl.

## Stark gegen <!-- #strong-against -->

- Im Kampf nichts (ein Schlag mit 8 Schaden).

## Schwach gegen <!-- #weak-against -->

- **Jeder Angreifer.** Er hat 80 Trefferpunkte.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Heiliges Kapitel](../buildings/holy-chapter.md), [Kloster](../buildings/monastery.md)
- **Entsteht aus:** Bau: [Heiliges Kapitel](../buildings/holy-chapter.md), Bau: [Kloster](../buildings/monastery.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kloster](../buildings/monastery.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- Nur die Grundbefehle.
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Mönche sind keine Kämpfer: Sie bleiben in der Nähe ihres Klosters. Bring verwundete Truppen dorthin zurück, dann werden sie umsonst geheilt.
- Ein Kloster nahe der Front ist ein kostenloses Feldlazarett, aber sein Mönch versteckt sich, sobald Feinde nahe kommen.
