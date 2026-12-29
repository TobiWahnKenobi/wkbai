---
title: Im Laden handeln
order: 10
translation-of: 7fc8b2089f16
---

# Im Laden handeln

<!-- gen:icon -->
![Im Laden handeln](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| Kosten | 2 Holz |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Lässt einen [Bauern](../units/peasant.md) oder [Händler](../units/merchant.md) einen [Laden](../buildings/shop-stone.md) führen, der dein Material zu Gold macht. Klicke mit der rechten Maustaste auf einen deiner Läden, in dem noch niemand arbeitet; der Mauszeiger zeigt das Ladensymbol.

## So funktioniert es <!-- #how-it-works -->

- **Ziel:** ein eigener Laden, in dem niemand arbeitet. Für jeden Laden gibt es nur einen Betreiber: Ist er vergeben, geht die Einheit zu deinem nächsten freien Laden und gibt auf, wenn es keinen gibt.
- **Handel:** Alle 2,75 Sekunden nimmt der Betreiber 1 Material aus deinem Vorrat und macht daraus 0,28 Gold (ein Händler 0,42 Gold).
- **Ladung:** Ein Bauer ist mit 10 Gold voll beladen, nach etwa 36 Runden (100 Sekunden); ein Händler trägt 20. Dann bringt er das Gold zu deinem nächsten Gebäude vom Typ Gutshof oder [Lagerhaus](../buildings/warehouse-stone.md) oder in ein eigenes [Dorf](../buildings/village-wood.md) auf dem Weg und kommt zurück.
- **Bank:** Steht eine [Bank](../buildings/bank.md) von dir oder einem Verbündeten im Umkreis von 60 m (oder näher als das nächste Dorf), geht er zuerst dorthin, und sein Gold zählt 1,5-mal.
- **Kein Material:** Geht dir das Material aus, wartet der Betreiber im Laden und sieht alle 5 Sekunden nach.
- **Angehalten:** Solange der [Handel angehalten](pause-shopping.md) ist, wartet der Betreiber und verbraucht nichts.
- **Grenzen:** Eine Einheit unter [Besessenheit](possess.md) kann den Befehl nicht annehmen.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Bauer](../units/peasant.md), [Händler](../units/merchant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

## Tipps <!-- #tips -->

- Ist ein Laden fertig, übernimmt ihn einer seiner Erbauer von selbst.
- Ein Händler verdient mit demselben Material anderthalbmal so viel wie ein Bauer; eine Bank neben dem Laden vervielfacht das noch einmal.
