---
title: Tag und Nacht
order: 130
translation-of: 9f27cdafb18e
---

# Tag und Nacht <!-- #day-and-night -->

> **wkbai.** Tag und Nacht gibt es nur in wkbai. Im Originalspiel ist immer Mittag. Sie sind aus, solange du sie nicht in der Lobby im Reiter *Jahreszeiten & Wetter* einschaltest ([der Reiter für das Wetter](../ui/frontend/skirmish/weather.md)), und in der Kampagne gibt es sie nie.

![Ein Tag und eine Nacht: Sichtweite und der Tag der Bauern](../../img/mechanics/day-night.svg)

## Die Uhr <!-- #the-clock -->

- **Tageslänge:** Ein ganzer Tag mit Nacht dauert 2 bis 240 Minuten Spielzeit (standardmäßig 20).
- **Startstunde:** 0 bis 23 (standardmäßig 8 Uhr morgens). Die Uhr steht, bis die Karte auf deinem Bildschirm vollständig geladen ist, egal wie lange das dauert; ein neues Spiel beginnt also zu seiner Startstunde an Tag 1. Eine Pause, die du während des Ladens verlangst, bleibt bestehen. Ein geladener Spielstand geht zu seiner gespeicherten Uhrzeit weiter.
- **Die Sonne** geht im Osten auf und im Westen unter, so hoch, wie es der Breitengrad der Karte vorgibt: ihr eigener ([Sonne und Breitengrad](../ui/editor/latitude.md)), bei einer ursprünglichen Karte der aus der Tabelle von wkbai ([die ursprünglichen Karten](climate.md#the-original-maps)), sonst 47° Nord; in der Lobby kannst du einen anderen einstellen ([Breitengrad](../ui/frontend/skirmish/weather.md#latitude)). Ohne Jahreszeiten steht sie wie zur Tagundnachtgleiche (12 Stunden Tageslicht). Mit Jahreszeiten ist ein Sommertag länger (etwa 16 von 24 Stunden) und ein Wintertag kürzer (etwa 8): bei einem 20-Minuten-Tag etwa 13 und 7 Minuten Tageslicht.
- **Schatten** folgen der Sonne den ganzen Tag. Nach Einbruch der Dunkelheit leuchten Fenster in den Häusern nahe der Kamera.
- Die Uhrzeit steht auf dem Spielbildschirm ([die obere Leiste](../ui/hud/top-bar.md)).

## Sicht bei Nacht <!-- #night-sight -->

Nachts sehen Einheiten schlechter, es sei denn, der Ort, auf den sie schauen, ist beleuchtet. Die Regel gilt für alle Spieler gleich, auch für die KI.

- **Fern vom Licht** schrumpft die Sichtweite in der Abenddämmerung und wächst im Morgengrauen wieder. Wie weit, hängt vom [Mond](#the-moon) ab: auf **0,40** ihrer Länge am Tag in einer Nacht ohne Mondlicht und bis **0,70** unter einem Vollmond hoch am klaren Himmel.
- **Wolken** verdecken den Mond: Bei Vollmond sind es in einer bewölkten Nacht etwa 0,55, unter einer geschlossenen Decke weniger.
- **Nebel, Regen und Schnee** verkürzen sie weiter, nachts wie tags ([Sicht bei schlechtem Wetter](seasons-weather.md#sight-in-bad-weather)), ebenso Morgennebel, Seenebel und Wolken an den Hügeln, wo sie liegen, wenn die [Nebelarten](seasons-weather.md#the-kinds-of-fog) der Lobby an sind. Unter 0,3 fällt sie nie, bei eingeschalteten Nebelarten in einem Nebel nie unter 0,25. Sind sie aus, sinkt sie in einer Nebelnacht ohne Mond bis auf 0,3, mit Vollmond auf etwa 0,35.
- **Licht:** Ein Ziel im Umkreis von 20 m um ein fertiges Gebäude oder von 40 m um ein brennendes wird auf volle Weite gesehen.
- **Die Schussweite** wird nicht verkürzt: Ein Bogenschütze schießt nachts genauso weit, aber nur auf das, was er sieht.
- Der Kriegsnebel auf deinem Bildschirm folgt derselben Regel ([Kriegsnebel](fog-of-war.md)).

## Der Mond <!-- #the-moon -->

- **Natürlich** (Standard): Der Mond durchläuft seine Phasen in einem Monat von 29,5 Spieltagen, beginnend mit der Phase, die er am ersten Tag der Startjahreszeit hatte.
- **Eine feste Phase:** das ganze Spiel lang eine der acht Phasen.
- **Sein Licht** fällt auf das Land und verlängert die [Sicht bei Nacht](#night-sight): Je mehr von seiner Scheibe beleuchtet ist und je höher er steht, desto weiter sehen alle. Ein Neumond, ein Mond, der noch nicht auf- oder schon untergegangen ist, und ein Mond hinter dicken Wolken bringen fast nichts.

## Was die Nacht im Spiel bewirkt <!-- #what-night-does-to-play -->

- **Bauern schlafen** nachts im Haus, wenn dieser Schalter an ist, und bringen bis zum Morgengrauen nichts ein: siehe [Bauern bei Nacht und im Winter](peasant-lodging.md).
- **Überfälle** sind leichter: Feinde sehen weniger von dem, was kommt, am meisten in einer mondlosen oder nebligen Nacht, und die Felder einer schlafenden Stadt sind leer.
- **Die KI** kennt die Nacht: Die KI von wkbai kann ihre Angriffswellen bis zur Dunkelheit zurückhalten oder dann losschicken.

![Dieselbe Stadt am Mittag und um Mitternacht bei Vollmond](shot:mech-night-town)
