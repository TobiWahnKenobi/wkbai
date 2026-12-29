---
title: Sprengmine
order: 10
translation-of: 01e0bf5c06d0
---

# Sprengmine

<!-- gen:icon -->
![Sprengmine](game:interface/icons/SIC_Detonate.tga)
<!-- /gen:icon -->

## Rolle <!-- #role -->

Zündet die [Sprengmine](../buildings/explosive-mine.md), die dein [Sappeur](../units/sapper.md) gelegt hat.

## So funktioniert es <!-- #how-it-works -->

- **Schaltfläche:** Sie erscheint, sobald die Mine des Sappeurs liegt. Jeder Sappeur hat nur eine Mine zugleich.
- **Was geschieht:** Der Sappeur steckt eine Lunte an. Nach 1 Sekunde erscheint 2 m vor ihm die brennende Lunte und läuft am Boden entlang zur Mine. Kommt sie näher als 10 m an der Mine zum Stehen, geht die Mine hoch.
- **Schaden:** Alle Einheiten und Gebäude im Umkreis von 30 m, auch deine eigenen und die deiner Verbündeten. Je näher, desto schlimmer: direkt an der Mine etwa 480 Schaden bei Einheiten und 300 bei Gebäuden, bei 30 m nichts mehr.
- **Sicht:** Die Explosion deckt 5 Sekunden lang 40 m im Umkreis auf.
- **Fehlschlag:** Kommt die Lunte nicht näher als 10 m an die Mine heran, geht sie aus, und die Schaltfläche erscheint wieder.
- **Danach:** Der Sappeur kann eine neue Mine legen.
- **Gegenmittel:** Ein feindlicher Sappeur kann die Mine vorher [entschärfen](defuse-mine.md). Wird die Mine entfernt, während die Lunte läuft, geht auch die Lunte aus.

## Angeboten von <!-- #offered-by -->

<!-- gen:trained -->
- **Angeboten von:** [Sappeur](../units/sapper.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts: Der Befehl ist da, sobald die Einheit oder das Gebäude da ist.
<!-- /gen:needs -->

## Tipps <!-- #tips -->

- Halte den Sappeur und deine eigenen Truppen mehr als 30 m von der Mine entfernt, wenn du sie zündest.
