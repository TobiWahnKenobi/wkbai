---
title: Todeswurm
order: 10
translation-of: 17a0e17d8cab
---

# Todeswurm

<!-- gen:icon -->
![Todeswurm](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 400 Nahrung, 50 Gold |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 500 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 20 alle 2 s |
| Fernkampfangriff | 70 alle 5 s, Reichweite 60 m |
| Schaden an Gebäuden | 60 pro Geschoss |
| Tempo | 3,5 |
| Sichtweite | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Todeswurm ist die heidnische Kriegsmaschine aus dem [Steinkreis](../buildings/henge.md): 500 Trefferpunkte und drei Fernangriffe, nämlich ein Stein mit 70 Schaden (60 an Gebäuden), eine Giftwolke und eine Schleimlache. Er kostet 400 Nahrung und 50 Gold. Er ist langsam (Tempo 3,5), hat Rüstung 5 vorn und hinten fast keine, und von sich aus schießt er erst, wenn du es ihm befiehlst.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Steinkreis](../buildings/henge.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Todeswurm](../upgrades/infernal-engine.md) oder Bau: [Universität](../buildings/university.md) oder Bau: [Der Weidenmann](../buildings/wickerman.md)
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](../buildings/church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Gallenstein spucken](../commands/spit-projectile.md)
- [Giftgalle verspritzen](../commands/poison-bile.md)
- [Schleim verspritzen](../commands/squirt-ichor.md)
- [Munition auffüllen](../commands/resupply.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

Alle drei Angriffe reichen 60 m weit und zehren von einem Aufladebalken mit 60 Punkten, der leer beginnt und sich von selbst um etwa 1 Punkt pro Sekunde füllt.

- **[Gallenstein spucken](../commands/spit-projectile.md):** 2 Punkte pro Schuss. 70 Schaden und 60 Schaden an Gebäuden, abzüglich der Rüstung. Jede Einheit im Umkreis von 8 m um den Einschlag, auch deine eigenen, erleidet ein Zehntel davon.
- **[Giftgalle verspritzen](../commands/poison-bile.md):** 30 Punkte. Jede Einheit im Umkreis von 15 m um den Einschlag, gleich welcher Seite, verliert 8-mal alle 3 s 10 Trefferpunkte (bis zu 80 in etwa 24 s).
- **[Schleim verspritzen](../commands/squirt-ichor.md):** 50 Punkte. Eine Lache von 15 m, in der etwa 31 s lang alle 2 Trefferpunkte pro Sekunde verlieren und nur noch kriechen (Tempo 1).
- **Dämonisch:** Heiliges Feuer richtet doppelten Schaden an, und [Dämonen austreiben](../commands/exorcism.md) wirkt.

## Stark gegen <!-- #strong-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Alles auf Entfernung.** 70 pro Stein: 58 gegen einen Ritter, 55 gegen einen [Imperialen Pikenier](man-at-arms.md).
- **Truppenklumpen.** Giftgalle und Schleim treffen ganze Formationen, durch jede Rüstung hindurch, und der Schleim hält sie für deine übrigen Waffen fest.
- **Gebäude**: 60 Schaden an Gebäuden pro Stein.

## Schwach gegen <!-- #weak-against -->

- **Kavallerie und schnelle Truppen.** Jede Art von Kavallerie gilt als sehr gut gegen ihn; ein Ritter richtet von vorn 24 pro Schlag an und von hinten 28.
- **Bogenschützen und Musketiere**: Er hat keinen Pfeilschutz, ein Pfeil richtet also 10 an und eine Kugel 15.
- **Eigene Truppen im Weg**: Galle und Schleim schaden deinen Einheiten genauso wie denen des Feindes.

## Tipps <!-- #tips -->

- Halte ihn hinter deiner Linie und gib ihm den Befehl zum Schießen; er wartet auf Befehle.
- Überzieh eine Formation mit Schleim und beschieße sie dann mit Steinen, während sie kriecht.
- Halte deine eigenen Truppen aus Galle und Schleim heraus.
