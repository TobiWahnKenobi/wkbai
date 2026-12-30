---
title: Palisadentorhaus
order: 10
translation-of: ae471a0b742f
---

# Palisadentorhaus

<!-- gen:icon -->
![Palisadentorhaus](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 600 Holz |
| Bauzeit | 20 s |
| Festigkeit (Zustand des Gebäudes) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Das Palisadentorhaus ist das Tor in einer hölzernen Palisade. Ist es offen, kommen deine Einheiten hindurch; schließ es, um den Feind draußen zu halten.

## Was es bewirkt <!-- #what-it-does -->

- **Eine Tür in der Mauer.** Offen ([Öffnen (Palisadentorhaus)](../commands/open-stockade-gatehouse.md)) gehen deine Truppen hindurch; geschlossen ([Schließen (Palisadentorhaus)](../commands/close-stockade-gatehouse.md)) versperrt es den Weg wie die Mauer.
- **Es schießt nicht** und nimmt keine Besatzung auf. Bau die Mauerabschnitte daneben zu Türmen aus, um es zu decken.

## Verteidigung <!-- #defence -->

- **Festigkeit:** 50. Schwächer als der Zaun ringsum: Darauf gehen Angreifer zuerst los.
- **Was Schaden macht:** Soldaten richten kaum etwas aus (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](../mechanics/siege.md#structural-damage)).
- **Reparatur:** Bauern [reparieren](../commands/repair.md) das Gebäude und bezahlen dabei Schritt für Schritt ([Festigkeit und Reparatur](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Gebaut von <!-- #built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Bauer](../units/peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts Neues: Es bildet keine Einheiten aus und bietet keine Forschung.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Öffnen (Palisadentorhaus)](../commands/open-stockade-gatehouse.md)
- [Schließen (Palisadentorhaus)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- [Öffnen (Palisadentorhaus)](../commands/open-stockade-gatehouse.md) und [Schließen (Palisadentorhaus)](../commands/close-stockade-gatehouse.md) schalten es um.
