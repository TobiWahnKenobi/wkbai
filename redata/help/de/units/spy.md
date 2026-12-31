---
title: Spion
order: 10
translation-of: 878aab0f2c28
---

# Spion

<!-- gen:icon -->
![Spion](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 100 Nahrung, 50 Gold |
| Nahrungsverbrauch | 1 |
| Trefferpunkte | 120 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Tempo | 3 |
| Sichtweite | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Spion arbeitet hinter den feindlichen Linien. Er ist als Bauer verkleidet unterwegs, versteckt sich in Karren, zündet Gebäude an, sprengt Tore auf und lockt feindliche Bauern auf deine Seite. Er kostet 100 Nahrung und 50 Gold in der [Taverne](../buildings/tavern-wood.md), hat 120 Trefferpunkte und sieht 50 m weit, kämpft aber nicht besser als ein Bauer (Schlag mit 15 Schaden, Rüstung 5).

## Fähigkeiten <!-- #abilities -->

- **Verkleidung:** Für den Feind sieht ein Spion immer wie ein Bauer aus, und feindliche Soldaten greifen ihn nicht von selbst an. Er wird entlarvt, wenn ihn ein feindlicher [Priester](priest.md) oder Bischof (25 m), Inquisitor (70 m), eine Hohepriesterin (30 m), ein Erzdruide (35 m) oder ein Spion (50 m) sieht; dann greifen ihn alle an. Sieht er keinen von ihnen mehr, verkleidet er sich wieder. Späher und Türme durchschauen ihn nicht. Mehr dazu unter [Verkleidungen und Spione](../mechanics/disguises-and-spies.md).
- **[Karren besteigen](../commands/enter-cart.md):** Der Spion versteckt sich in einem Karren, ein Spion pro Karren, und fährt ungesehen mit. Er steigt aus, wenn der Karren seine Ladung abliefert oder zerstört wird. Alle 4 Sekunden siehst du kurz, wo der Karren gerade ist.
- **[Tore aufsprengen](../commands/blow-open-gates.md):** 10 Sekunden an einem feindlichen Torhaus zerstören es vollständig.
- **[Infanterie ausspionieren](../commands/spy-on-infantry.md):** 5 Sekunden an einer feindlichen Kaserne oder Halle der Krieger zeigen dir für kurze Zeit alle Fußsoldaten dieses Spielers auf der Karte.
- **[Brandstiftung](../commands/arson.md):** 15 Sekunden an einem feindlichen Gebäude setzen es in Brand.
- **[Heilige Mission](../commands/start-mission.md):** Hast du ein [Kloster](../buildings/monastery.md) gebaut, kommt alle 20 Sekunden der nächste feindliche Bauer im Umkreis von 25 m, um mit dem Spion zu beten, geht dann zu deinem Kloster und wird dein [Bogenschütze](archer.md), [Knappe](mounted-spearman.md) oder [Speerkämpfer](spearman.md) (solange du unter deiner Bevölkerungsgrenze liegst). [Feindliche Bauern nicht mehr bekehren](../commands/stop-mission.md) beendet das.

## Stark gegen <!-- #strong-against -->

- **Torhäuser und Gebäude**, durch seine Tricks, nicht durch seine Klinge.
- **Feindliche Bauern**, die seine Mission zu deinen Soldaten macht.

## Schwach gegen <!-- #weak-against -->

- **Geistliche und Zauberkundige**, die ihn entlarven, und danach jeder Soldat.
- Im offenen Kampf verliert er gegen fast alles.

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
- **Kann werden zu oder herbeirufen:** [Bogenschütze](archer.md), [Knappe](mounted-spearman.md), [Speerkämpfer](spearman.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Karren nehmen](../commands/take-cart.md)
- [Karren besteigen](../commands/enter-cart.md)
- [Halt](../commands/halt.md)
- [Tore aufsprengen](../commands/blow-open-gates.md)
- [Infanterie ausspionieren](../commands/spy-on-infantry.md)
- [Verhören](../commands/interrogate.md)
- [Brandstiftung](../commands/arson.md)
- [Angreifen](../commands/attack.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Besetzen](../commands/garrison.md)
- [Munition auffüllen](../commands/resupply.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
- [Heilige Mission](../commands/start-mission.md)
- [Feindliche Bauern nicht mehr bekehren](../commands/stop-mission.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Öffne ein feindliches Tor mit [Tore aufsprengen](../commands/blow-open-gates.md), genau wenn deine Armee eintrifft.
- Fahr in einem Karren in eine feindliche Stadt und schlüpf hinaus, wenn er abliefert.
- Achte auf feindliche Priester, bevor du einen Spion hineinschickst: Ein einziger in Sichtweite lässt ihn auffliegen.
- Deine eigenen Priester und Spione entlarven feindliche Spione; halte einen nahe deiner Kaserne und deinen Toren.
