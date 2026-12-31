---
title: Heiliger Krieger
order: 10
translation-of: 37a2c303dee1
---

# Heiliger Krieger

<!-- gen:icon -->
![Heiliger Krieger](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 20 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 180 |
| Rüstung | 12 (vorn 16, Seiten 9, hinten 6) |
| Nahkampfangriff | 37 alle 2,5 s |
| Tempo | 8,5 |
| Sichtweite | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Heilige Krieger ist ein Gottesritter aus dem [Heiligen Kapitel](../buildings/holy-chapter.md): 180 Trefferpunkte, alle 2,5 Sekunden ein Schlag mit 37 Schaden, Tempo 8,5 und gute Rüstung rundum (16 vorn, 9 an den Seiten, 6 hinten), für 100 Nahrung und 20 Gold. Er ist schwere Kavallerie, die auch heilt und Dämonen bekämpft.

## Fähigkeiten <!-- #abilities -->

- **[Heilen](../commands/monastic-knight-heal.md):** Kostet 10 Punkte pro Sekunde und heilt einen Verbündeten im Umkreis von 5 m um 15 Trefferpunkte pro Sekunde (25 mit [Chirurgie](../upgrades/surgery.md)). Ein voller Aufladebalken (30) reicht für drei Durchgänge, also 45 Trefferpunkte. Ist der Patient gesund, geht es mit dem nächsten verwundeten Verbündeten im Umkreis von 30 m weiter. Belagerungsgeräte und andere Einheiten, die man repariert, lassen sich so nicht heilen.
- **Heilt sich selbst**, wenn er untätig und verletzt ist und kein Feind im Umkreis von 30 m steht, solange er Punkte hat.
- **[Dämonen austreiben](../commands/exorcism.md):** 20 Schaden bei einer dämonischen Einheit im Umkreis von 70 m, verteilt mit ihren dämonischen Kameraden im Umkreis von 10 m. Es kostet 15 Punkte.
- **Heiliger Schutz:** Bei deinen Einheiten im Umkreis von 50 m um einen Heiligen Krieger schlagen feindliche Zauber fehl (Bezaubern, Besessenheit, Berserkerwut). Er selbst kann nicht bezaubert werden.
- Der Aufladebalken füllt sich um etwa 1 pro Sekunde.

## Stark gegen <!-- #strong-against -->

- **Bogenschützen und Musketiere**: 35 pro Schlag bei einem [Bogenschützen](archer.md).
- **Belagerungsgeräte**: 32 pro Schlag bei einem [Mangonel](mangonel.md).
- **Geschosse**: Pfeile richten gegen Rüstung 16 wenig aus (ein [Bogenschütze](archer.md) 1, eine [Jägerin der Morgenröte](pagan-archer.md) 4).
- **Heidnische Zauberkundige und Dämonen** wie der [Sukkubus](succubus.md), die er hart trifft und deren Zauber er abwehrt.

## Schwach gegen <!-- #weak-against -->

- **Formierte Piken von vorn**: Ein [Krieger der Sonne](pagan-pikeman.md) richtet 24 pro Schlag an, und vor einer formierten Linie dreht er nach einem Schlag ab, wenn er nicht im Keil reitet.
- **Ungeheuer und Riesen**: Ein [Steinelementar](stone-elemental-large.md) oder der [Imperiale Kriegselefant](war-elephant.md) ist ihm überlegen.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Heiliges Kapitel](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Heiliges Kapitel](../buildings/holy-chapter.md)
- Nur imperiale oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Maibaum](../buildings/maypole.md) (der heidnische Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Karren nehmen](../commands/take-cart.md)
- [In Formation gehen](../commands/join-formation.md)
- [Halt](../commands/halt.md)
- [Nach Belieben angreifen](../commands/aggression.md)
- [Stellung halten](../commands/passivity.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Nahrungsrationen verteilen (Baron Artos, Formation)](../commands/artos-formation-supply.md)
- [Heilen](../commands/monastic-knight-heal.md)
- [Dämonen austreiben](../commands/exorcism.md)
- [Formieren](../commands/formation.md)
- [Üben](../commands/train.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Flicke zwischen den Kämpfen mit [Heilen](../commands/monastic-knight-heal.md) deine Armee zusammen; lass ihn außer Reichweite des Feindes untätig stehen, dann heilt er sich selbst.
- Lass ihn gegen Heiden mit deiner Armee reiten: In seiner Nähe schlagen die Zauber feindlicher Sukkuben fehl.
- Stürme im [Keil](../commands/formation.md) gegen Bogenschützen und Belagerungsgeräte, dann wirkt der erste Schlag dreifach.
