---
title: Feuer (Kugel)
order: 10
translation-of: 1fbf67c3212c
---

# Feuer (Kugel)

## Rolle <!-- #role -->

Der Schuss des [Musketiers](../units/gunner.md), des [Musketiers mit Bajonett](../units/gunner-bayonet.md) und des [Dragoners](../units/mounted-hand-gunner.md). Rechtsklicke auf einen Feind. Sie feuern auch von selbst auf Feinde, die sie sehen, außer du hast ihnen [Nicht schießen](hold-fire.md) befohlen.

## So funktioniert es <!-- #how-it-works -->

- **Ziel:** Jede feindliche Einheit, jedes Gebäude, jede Formation.
- **Reichweite:** 70 m bei den Musketieren, 75 m beim Dragoner (Sichtweite × 5 m), von erhöhtem Gelände etwas mehr. Ist das Ziel weiter weg, geht der Schütze erst auf Schussweite heran. Bei [Stellung halten](hold-ground.md) oder in einer Formation gibt er stattdessen auf.
- **Freie Schusslinie:** Musketiere schießen nie im Bogen. Ist eine Mauer, ein Gebäude oder eine Hügelkuppe im Weg, fällt der Schuss nicht (ein Zeichen zeigt, dass der Schütze das Ziel nicht sehen kann), und es wird keine Munition verbraucht.
- **Schussfolge:** Etwa alle 4,2 s ein Schuss (Dragoner 4 s), mit zufälligen Abweichungen von bis zu 20 %.
- **Schaden:** 20, abzüglich der Rüstung des Ziels auf der Seite, die die Kugel trifft; mindestens 1 kommt immer durch. +5 % für jeden Meter, den der Schütze höher steht als das Ziel, höchstens das Doppelte. Pfeilfeste Rüstung hilft nicht gegen Kugeln. Ein Gebäude verliert 1 pro Schuss eines Musketiers, 0,1 pro Schuss eines Dragoners.
- **Zielen:** Ob ein Schuss trifft, wird nicht ausgewürfelt: Die Kugel trifft, was ihr auf ihrer fast flachen Bahn begegnet, fliegt aber durch deine eigenen Einheiten und die deiner Verbündeten hindurch. Sie streut stärker als ein Pfeil, bis auf etwa 5 m nach jeder Seite bei voller Reichweite, weniger mit [Erfahrung](../mechanics/experience.md).
- **Munition:** 15 pro Schuss aus einem Balken von 250 (16 Schüsse; Dragoner 200, 13 Schüsse). Er füllt sich von selbst auf, etwa alle 2 s um 2 Punkte, und alle 5 s um 10 im Umkreis von 25 m um einen [Vorratswagen](../units/supply-wagon.md), eine Kaserne, eine Waffenkammer, ein Fort, einen Wachturm, einen Bergfried, eine Burg oder einen Palast (50 m mit [Nachschubwesen](../upgrades/logistics.md)).
- **Zurückweichen:** Beim Schießen achtet der Schütze alle 2 s auf feindliche schwere Infanterie oder schwere Kavallerie innerhalb seiner halben Reichweite. Entdeckt er welche, zieht er sich auf ihre abgewandte Seite zurück. Er bleibt stehen bei [Stellung halten](hold-ground.md), in einer Formation, hinter einem Pfahlzaun, hinter deiner eigenen schweren Infanterie oder wenn der Feind jenseits einer Klippe steht (siehe [Plänkeln](skirmish-mode.md)).
- Dieser Befehl schaltet [Nicht schießen](hold-fire.md) aus.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Dragoner](../units/mounted-hand-gunner.md), [Musketier mit Bajonett](../units/gunner-bayonet.md), [Musketier](../units/gunner.md)
- Keine eigene Schaltfläche: Du gibst den Befehl mit einem Rechtsklick auf das Ziel (siehe [Befehle geben](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

