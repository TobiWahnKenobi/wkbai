---
title: Hohepriesterin
order: 10
translation-of: efb143ebc49c
---

# Hohepriesterin

<!-- gen:icon -->
![Hohepriesterin](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 50 Gold |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 10 alle 2 s |
| Tempo | 3,6 |
| Sichtweite | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Die Hohepriesterin ist die heidnische Geistliche aus dem [Heiligen Hain](../buildings/temple.md). Sie baut den [Steinkreis](../buildings/henge.md), verwandelt feindliche Soldaten in Schnatternde Horden, verflucht den Feind, öffnet dunkle Portale und kann eine Geisterarmee heraufbeschwören. Eine Kämpferin ist sie nicht: 100 Trefferpunkte und ein Schlag mit 10 Schaden.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Heiliger Hain](../buildings/temple.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](../buildings/church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Baut:** [Steinkreis](../buildings/henge.md)
- **Kann werden zu oder herbeirufen:** [Schnatternde Horde](gibbering-horde.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Bauen](../commands/build.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal erschaffen](../commands/dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Ungläubigen verbrennen](../commands/burn-unbeliever.md)
- [Reparieren (Hohepriesterin)](../commands/high-priestess-repair.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [In Schnatternde Horde verwandeln](../commands/summon-gibbering-horde.md)
- [Fluch](../commands/curse.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Geisterarmee](../commands/ghost-army.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

Ihre Zauber zehren von einem Aufladebalken mit 60 Punkten, der leer beginnt und sich von selbst um etwa 1 Punkt pro Sekunde füllt; von leer bis voll dauert es also rund eine Minute. Vorratswagen füllen ihn nicht. Der Fluch reicht 50 m weit, die Verwandlung 60 m.

- **[Bauen](../commands/build.md):** Sie baut den [Steinkreis](../buildings/henge.md). Mit [Reparieren (Hohepriesterin)](../commands/high-priestess-repair.md) hilft sie, einen Steinkreis im Bau fertigzustellen, mit 7,5 Punkten pro Sekunde; einen fertigen Steinkreis repariert der Befehl nicht.
- **[In Schnatternde Horde verwandeln](../commands/summon-gibbering-horde.md):** ein voller Balken (60), 60 m. Die feindliche Zieleinheit stirbt sofort, und an ihrer Stelle erscheint ein Rudel eigener [Schnatternder Horden](gibbering-horde.md), eine für je 10 Trefferpunkte, die sie hatte. Dafür müssen in deiner Bevölkerung 3 Plätze frei sein. Der Zauber wirkt auf Bauern, Bogenschützen, Speerkämpfer, Pikeniere, Ritter, Späher, Miliz, Mönche und die meisten anderen gewöhnlichen Soldaten.
- **[Fluch](../commands/curse.md):** 45 Punkte. Das Ziel und seine 7 nächsten Kameraden im Umkreis von 10 m richten 30 s lang nur halben Schaden an und verlieren jeden Segen.
- **[Dunkles Portal erschaffen](../commands/dark-portal.md):** 60 Punkte. Ein Durchgang zu einem deiner besessenen Bauern, der etwa 120 s offen bleibt oder so lange, bis Einheiten mit zusammen 1200 Trefferpunkten hindurchgegangen sind. Benötigt ein [Arkanum](../buildings/arcanum.md).
- **[Geisterarmee](../commands/ghost-army.md)** und **[Ungläubigen verbrennen](../commands/burn-unbeliever.md)** (verbrennt einen Bauern, der Ketzerei predigt).
- **Pfeilschutz:** Pfeile und Wurfspeere richten nur ein Viertel ihres Schadens an.
- **Zauber verpuffen:** Feindliche Zauber gegen Einheiten im Umkreis von 50 m um sie schlagen fehl.

## Stark gegen <!-- #strong-against -->

- **Große einzelne Einheiten.** Die Verwandlung tötet einen Ritter oder Pikenier auf der Stelle und gibt dir dafür Horden: Je größer das Opfer, desto mehr Horden.
- **Bogenschützen**: Dank Pfeilschutz und vorderer Rüstung 5 richtet ein Pfeil von vorn nichts bei ihr aus.

## Schwach gegen <!-- #weak-against -->

- **Musketiere und Kavallerie.** Eine Kugel richtet 15 an, ein Ritter 24 pro Schlag: Sie stirbt schnell.
- **Feindliche Geistliche.** Ein [Priester](priest.md), ein [Mönch](monk.md), ein [Bischof](bishop.md), ein [Inquisitor](inquisitor.md), ein [Heiliger Krieger](monastic-knight.md), ein [Erzdruide](arch-druid.md), eine andere Hohepriesterin, eine Königsfigur, eine Kirche, ein Kloster, eine Kathedrale oder ein Tempel im Umkreis von 50 m um ihr Ziel lässt ihre Zauber fehlschlagen, und die Punkte sind verloren. [Inquisitoren](inquisitor.md) verbrennen sie mit doppeltem Schaden und können sie austreiben.

## Tipps <!-- #tips -->

- Bilde auf dem heidnischen Weg früh eine aus: Du brauchst sie für den Steinkreis.
- Heb dir einen vollen Balken für die beste Einheit des Feindes auf, einen Ritter oder schweren Pikenier.
- Halte sie hinter deiner Linie; sie ist langsam (3,6) und leicht einzuholen.
