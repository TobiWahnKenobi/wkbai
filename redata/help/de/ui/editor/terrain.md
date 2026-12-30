---
title: Gelände
order: 10
translation-of: 0eb738fafb71
---

# Gelände <!-- #terrain -->

Der Modus **Gelände** formt den Boden: Hügel, Täler, Rampen, Plateaus und die Mulden, die sich mit Seen füllen.

Wähle ein Werkzeug, dann halte die linke Maustaste auf dem Boden und bewege die Maus. Der Pinsel ist rund. In der Mitte wirkt er am stärksten und zum Rand hin immer schwächer, so werden Hügel rund.

## Anheben <!-- #raise -->

Hebt den Boden unter dem Pinsel an, ein wenig mehr mit jedem Moment, den du die Maustaste hältst.

## Absenken <!-- #lower -->

Senkt den Boden unter dem Pinsel ab. So entsteht die Mulde für einen See ([Wasser](water.md)).

## Glätten <!-- #smooth -->

Bewegt jeden Punkt des Bodens zur Höhe seiner Nachbarn hin. Damit rundest du scharfe Kanten ab, machst einen Hang sanfter, den Einheiten erklimmen sollen, oder lässt eine Erhebung in das Land ringsum übergehen.

## Einebnen <!-- #flatten -->

Bringt den Boden unter dem Pinsel auf die Höhe, bei der du den Strich begonnen hast. Beginne auf einer Hügelkuppe und male nach außen, um ein Plateau zu bauen, oder beginne in einem Tal, um einen ebenen Weg zu schneiden. Gebäude und Bauernhöfe brauchen ebenen Boden.

## Radius (m) <!-- #radius-m -->

Die Größe des Pinsels: von 5 bis 100 Metern (am Anfang 20). Ein Feld ist 5 m breit, ein Radius von 20 m deckt also etwa 8 Felder in der Breite ab.

## Stärke <!-- #strength -->

Wie schnell der Pinsel arbeitet: 1 bis 100 (am Anfang 20). Bei **Anheben** und **Absenken** ist es die Zahl der Höhenstufen pro Sekunde in der Mitte des Pinsels. Bei **Glätten** und **Einebnen** ist es, wie schnell sich der Boden seinem Ziel nähert.

## Feine Höhen <!-- #fine-heights -->

Am Anfang an. Der Boden kann dann jede Höhe zwischen den Stufen der Karte annehmen, das ergibt sanfte Hänge.

- **Aus:** Der Pinsel arbeitet in ganzen Stufen, wie bei den Karten des Originalspiels.
- **Wo sie gespeichert sind:** Der feine Teil jeder Höhe kommt in eine eigene Datei von wkbai neben der Karte (`.wkbmap`). Das Originalspiel liest nur die ganzen Stufen der Karte und sieht deine Hügel daher leicht abgerundet.

## Was nach einem Strich geschieht <!-- #what-happens-after-a-stroke -->

- **Das Wasser füllt sich neu:** Die Seen fluten den neuen Boden. Eine Mulde, die du neben einem See gräbst, füllt sich, wenn sie tiefer liegt als das Wasser.
- **Objekte stehen auf dem neuen Boden:** Gebäude, Einheiten und Bäume im geänderten Gebiet rücken mit ihm nach oben oder unten.
- **Rückgängig** nimmt den ganzen Strich zurück ([Rückgängig und Wiederholen](index.md#undo-and-redo)).

## Tipps <!-- #tips -->

- **Höhen sind Stufen:** Die Karte hat 256 ganze Stufen. Der Maßstab einer Karte bestimmt, wie hoch eine Stufe ist, daher ergibt dieselbe Stärke auf manchen Karten höhere Hügel als auf anderen.
- **Steile Hänge halten Einheiten auf:** Auf sehr steilem Boden bleiben Einheiten stecken. Lass zu jedem Plateau, das Armeen erreichen sollen, eine Rampe und starte [Prüfen](saving.md#check), um sicherzugehen, dass jeder Start die anderen auf dem Landweg erreichen kann.
- **Höhe zählt in der Schlacht:** Einheiten auf höherem Boden sehen weiter, das gibt Bogenschützen mehr Reichweite. Um einen Hügel nahe der Mitte lohnt sich der Kampf.
- **Der Randstreifen:** Die Pinsel erreichen auch den Landstreifen rund um das bespielbare Gebiet. Dort spielt niemand; er ist die Kulisse. Ist [Karte erweitern](help:option/extendMap) an, setzt wkbai das Land von diesem Streifen aus fort.
