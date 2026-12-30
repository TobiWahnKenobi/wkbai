---
title: Salve aus Brandpfeilen
order: 10
translation-of: 9333fc3271ea
---

# Salve aus Brandpfeilen

## Rolle <!-- #role -->

Die Salve des [Korsaren](../units/arrow-boat.md) (Ballistenbolzen) und des [Branders](../units/fire-boat.md) (Brandpfeile). Die Schiffe schießen von selbst auf feindliche Einheiten, die sie sehen; mit einem Rechtsklick auf ein Ziel nehmen sie nur dieses unter Feuer.

## So funktioniert es <!-- #how-it-works -->

- **Von selbst:** Sieht das Schiff Feinde und schießt nicht schon, feuert es alle 4 s 3 Schüsse ab (Brander alle 2 s), verteilt auf die 3 nächsten feindlichen Einheiten in Reichweite, zuerst auf die, die am wenigsten beschossen werden.
- **Rechtsklick:** Das Schiff fährt auf Schussweite an das Ziel heran (Einheit oder Gebäude) und schickt ihm alle 5 s alle 3 Schüsse, bis es tot oder außer Reichweite ist.
- **Reichweite:** 70 m beim Korsaren, 35 m beim Brander (Sichtweite × 5 m).
- **Schaden:** Korsar 26, Brander 30 pro Schuss, abzüglich der Rüstung des Ziels auf der getroffenen Seite; mindestens 1. Gebäude verlieren 0,1 (Korsar) oder 5 (Brander) Festigkeit pro Schuss. Pfeilfeste Ziele nehmen von einem Bolzen des Korsaren nur ein Viertel; die Pfeile des Branders kümmert das nicht.
- **Brandpfeile:** Trotz des Feuers richten die Pfeile des Branders gewöhnlichen Schaden an. Gebäude setzen sie nicht in Brand.
- **Zielen:** Jeder Schuss fällt mit einer zufälligen Verzögerung von bis zu 2 s. Die Streuung wächst mit der Entfernung, bis auf etwa 4 m nach jeder Seite bei voller Reichweite; mit [Erfahrung](../mechanics/experience.md) sinkt sie auf bis zu 1 m.
- **Munition:** Keine nötig: Den Schiffen gehen die Geschosse nie aus.
- **Nicht schießen:** [Nicht schießen](hold-fire.md) beendet die Salven, auch die auf ein mit Rechtsklick gewähltes Ziel. Dieser Befehl hier schaltet „Nicht schießen“ aus.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Brander](../units/fire-boat.md), [Korsar](../units/arrow-boat.md)
- Keine eigene Schaltfläche: Du gibst den Befehl mit einem Rechtsklick auf das Ziel (siehe [Befehle geben](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

