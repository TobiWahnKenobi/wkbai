---
title: Erfahrung
order: 80
translation-of: 9a70a898a59f
---

# Erfahrung <!-- #experience -->

Einheiten werden durch Kämpfen besser. Jede Einheit hat einen Wert für **Erfahrung**, der bei 0 beginnt und bis zum Höchstwert ihres Typs wächst. Die Auswahlanzeige zeigt ihn als Bogen aus 16 Abschnitten um das Porträt der Einheit ([Auswahlanzeige](../ui/hud/selection-panel.md)).

## Wie man sie sammelt <!-- #how-it-is-gained -->

| Handlung | Gewonnene Erfahrung |
|---|---|
| ein Treffer im Nahkampf | 0,008 |
| ein abgeschossener Pfeil oder geworfener Speer | 0,016 |
| eine abgefeuerte Kugel | 0,008 |
| ein Schuss eines Belagerungsgeräts, ein Brandpfeil, Kartätschen, eine Rakete | 0,02 |
| ein Schlag gegen eine [Übungspuppe](../buildings/training-dummy.md) | 0,0025 |

Der **Höchstwert** ist 0,75 bei den einfachen frühen Truppen (Speerkämpfer, Bogenschützen, Speerwerfer, Späher, Söldner und Ähnliche), 1 bei den meisten anderen und 1,15 bei einigen großen Einheiten und Helden. Beim Höchstwert kommt nichts mehr dazu.

## Was es bewirkt <!-- #what-it-does -->

- **Nahkampf:** Erfahrung fügt jedem Schlag diesen Anteil des Angriffs der Einheit hinzu. Bei 0,75 richtet ein Schlag vor Abzug der Rüstung 75 % mehr an, bei 1 das Doppelte.
- **Geschosse:** Erfahrung lässt Schüsse näher am Ziel landen. Die Streuung eines voll erfahrenen Bogenschützen sinkt auf volle Reichweite von 3 m auf 2,25 m, die eines Mangonels oder Triboks halbiert sich. Den Schaden des Geschosses erhöht sie nicht.
- **In einer Formation** kämpft jedes Mitglied mit seiner eigenen Erfahrung oder dem Durchschnitt der Formation, je nachdem, was höher ist ([Formationen](formations.md)).

## Übungspuppe <!-- #training-dummy -->

An einer [Übungspuppe](../buildings/training-dummy.md) (sobald du eine Kaserne hast) sammeln Soldaten Erfahrung ohne Kampf:

- **Vier auf einmal.** Eine Puppe hat vier Plätze, zwei vorn und zwei hinten. Eine fünfte Einheit, die du hinschickst, geht zur nächsten Puppe mit freiem Platz im Umkreis von 350 m oder wartet.
- **Nur bis zur Hälfte.** Das Üben endet bei der Hälfte des Höchstwerts der Einheit; den Rest muss sie sich in der Schlacht verdienen.
- Benutze [Üben](../commands/train.md) oder lege den Sammelpunkt einer Kaserne auf eine Puppe, dann üben neue Rekruten sofort.

![Der Erfahrungsbogen in der Auswahlanzeige bei einem altgedienten Ritter](shot:mech-experience-arc)

> **wkbai.** wkbai zählt außerdem Tötungen und Alter jeder Einheit, gibt ihr einen Namen und macht die besten Kämpfer zu Helden: siehe [Einheitengeschichte und Helden](unit-history.md). Auf ihren Kampf hat das keinen Einfluss.
