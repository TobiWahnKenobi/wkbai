---
title: Söldner
order: 10
translation-of: 8ab09b0dc874
---

# Söldner

<!-- gen:icon -->
![Söldner](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 20 Gold |
| Trefferpunkte | 120 |
| Rüstung | 8 (vorn 10, Seiten 5, hinten 2) |
| Nahkampfangriff | 25 alle 3 s |
| Tempo | 3 |
| Sichtweite | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Söldner wird nur mit Gold bezahlt (20 Gold in der [Taverne](../buildings/tavern-wood.md)) und isst nichts; das macht ihn nützlich, wenn die Nahrung knapp ist. Er ist schwere Infanterie mit 120 Trefferpunkten, einem Schlag mit 25 Schaden alle 3 Sekunden und Rüstung 10 vorn, 5 an den Seiten und 2 hinten. Außerdem kann er Gebäude in Brand setzen.

## Fähigkeiten <!-- #abilities -->

- **[Brandstiftung](../commands/arson.md):** Der Söldner steht 15 Sekunden lang an einem feindlichen Gebäude und zündet es an. Wird er dabei gestört, brennt nichts. Ein frisches Feuer kostet sofort 5 Festigkeit und brennt dann weiter, wird stärker und greift auf Gebäude im Umkreis von 25 m über, bis Bauern es löschen. Bekommt eine Formation den Befehl, löst sie sich auf, und jedes Mitglied legt ein Feuer.

## Stark gegen <!-- #strong-against -->

- **Gebäude**, durch Brandstiftung: Feuer richtet weit mehr an als seine 0,1 Schaden an Gebäuden pro Schlag.
- **Leichte Fußtruppen**: 23 pro Schlag bei einem [Bogenschützen](archer.md) oder [Musketier](gunner.md).

## Schwach gegen <!-- #weak-against -->

- **Reguläre schwere Infanterie.** Er richtet bei einem [Speerkämpfer](spearman.md) alle 3 Sekunden 17 an; der Speerkämpfer teilt alle 2,5 Sekunden 20 aus.
- **Kavallerie**: Ein [Ritter](knight.md) richtet 19 pro Schlag an und der Söldner bei ihm nur 13.
- **Der [Erzengel](michael.md), [Abaddon](abaddon.md) und der [Behemoth](behemoth.md)**: Untätige Söldner fliehen vor ihnen.
- Er sieht nicht weit (Sichtweite 3) und ist langsam (Tempo 3).

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Taverne](../buildings/tavern-wood.md)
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
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Karren nehmen](../commands/take-cart.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Belagerungsturm erklimmen](../commands/scale-siege-tower.md)
- [Verhören](../commands/interrogate.md)
- [Brandstiftung](../commands/arson.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Heuere Söldner an, wenn deine Bauernhöfe keine weiteren Soldaten mehr ernähren können.
- Lass sie abgelegene feindliche Gebäude niederbrennen, während deine Armee den Feind beschäftigt.
- Stell ihnen schnellere Einheiten zur Seite, die für sie Ausschau halten.
