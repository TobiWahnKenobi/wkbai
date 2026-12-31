---
title: Reiter „Jahreszeiten & Wetter“
order: 30
translation-of: 80b6e5be6239
---

# Reiter „Jahreszeiten & Wetter“ <!-- #seasons--weather-tab -->

Nur in wkbai: ein Tag, der vergeht, Jahreszeiten, die wechseln, und Wetter, das etwas ausmacht. Am Anfang ist alles aus, ein Spiel läuft also wie im Original, bis du es einschaltest. Links stellst du den Tag und die Jahreszeiten ein, rechts das Wetter jeder Jahreszeit.

![Der Reiter „Jahreszeiten & Wetter“, beides eingeschaltet](shot:frontend-skirmish-weather)

## Tag und Nacht <!-- #day-and-night -->

An: Die Sonne zieht über den Himmel, und die Schatten wandern mit; nachts ist es dunkel. Dann rücken Sichtweite und Kriegsnebel näher heran, außer bei beleuchteten Gebäuden und Feuern. Die folgenden Einstellungen erscheinen, wenn der Schalter an ist.

## Tag (Min.) <!-- #day-min -->

Wie lange ein ganzer Tag mit seiner Nacht dauert, in Spielminuten: 2 bis 240, am Anfang 20.

## Startstunde <!-- #start-hour -->

Die Stunde, zu der das Spiel beginnt, 0 bis 23; am Anfang 8 Uhr morgens. Die Uhr wartet, bis die Karte bei allen Spielern geladen ist, damit langes Laden nicht den Morgen kostet.

## Mond <!-- #moon -->

Die Mondphase. Sie bestimmt, wie hell die Nächte sind, wie weit Einheiten dann sehen ([Sicht bei Nacht](../../../mechanics/day-night.md#night-sight)) und wie deutliche Schatten das Mondlicht wirft. **Natürlich** (am Anfang) beginnt mit dem Mond, wie er im Jahr 1000 am ersten Tag der Startjahreszeit stand, und lässt ihn Tag für Tag zu- und abnehmen; die acht anderen Möglichkeiten (Neumond bis Abnehmende Sichel) behalten das ganze Spiel über eine Phase. Ein Klick nimmt die nächste.

## Jahreszeiten und Wetter <!-- #seasons-and-weather -->

An: Das Jahr geht durch Frühling, Sommer, Herbst und Winter, mit ihren Temperaturen und ihrem Wetter: Regen, Stürme, Nebel, Schnee, Hitzewellen und Dürren. Das Wetter wirkt auf das Spiel:

- Einheiten im Freien leiden unter der Kälte (beim Marsch durch Schnee noch mehr) und können bei großer Hitze verdursten. In eigenen oder verbündeten Dörfern und Gutshöfen sind sie sicher.
- Nebel, Regen und Schnee verkürzen für alle die Sicht, bei Tag und bei Nacht.
- Nasser und verschneiter Boden bremst Einheiten.
- Blitze treffen Einheiten und setzen Gebäude in Brand. Regen löscht brennende Gebäude, und Schnee auf dem Dach bremst ein Feuer.
- Flüsse steigen im Frühling und gefrieren im Winter unter null Grad; Fluten beschädigen Gebäude und ertränken Einheiten in tiefem Wasser.

Die Regeln stehen unter [Jahreszeiten und Wetter](help:mechanic/seasons-weather). Der Wind hat einen eigenen Reiter ([Wind & Gezeiten](wind.md)).

## Jahreszeit (Min.) <!-- #season-min -->

Wie lange jede Jahreszeit dauert, in Minuten: bis zu 600, am Anfang 30. Sind Tag und Nacht an, dauert eine Jahreszeit mindestens einen Tag.

## Beginn <!-- #first-season -->

Die Jahreszeit, in der das Spiel beginnt: **Frühling** (am Anfang), **Sommer**, **Herbst** oder **Winter**.

## Temperatur <!-- #temperature -->

Die Einheit, in der das Spiel Temperaturen anzeigt: **Celsius** (am Anfang), **Fahrenheit** oder **Kelvin**.

## Wechsel <!-- #weather-changes -->

Wie oft das Wetter wechselt:

- **Häufig:** alle 1 bis 4 Minuten neues Wetter.
- **Normal:** alle 3 bis 10 Minuten.
- **Selten:** alle 8 bis 20 Minuten.
- **Zufällig** (am Anfang): Jedes Wetter dauert 10 bis 35 % einer Jahreszeit, zwischen 45 Sekunden und 10 Minuten.
- **Eigene:** Du legst fest, wie viel Zeit mindestens und höchstens zwischen zwei Wechseln liegt, **Min. (Min.)** und **Max. (Min.)**, je 1 bis 120 Minuten (am Anfang 3 und 10). Die kürzeste Zeit kann nicht länger sein als die längste. Mit „Eigene“ kannst du außerdem auswählen, welches Wetter überhaupt vorkommen darf (siehe unten).

Mit einem anderen [Klima](#climate) als „Klassisch“ gibt das Klima das Tempo vor ([wie schnell das Wetter wechselt](../../../mechanics/climate.md#how-fast-the-weather-changes)), und diese Einstellung verändert es: Bei **Häufig** dauert jede Wetterlage nur 0,4-mal so lange, bei **Selten** doppelt so lange, **Normal** und **Zufällig** behalten das Tempo des Klimas. **Eigene** behält die eigenen Minuten.

## Mögliches Wetter <!-- #weather-that-may-come -->

Nur mit „Eigene“: ein Schalter für jedes der zehn Wetter (Klar, Bewölkt, Regen, Starkregen, Gewitter, Nebel, Schnee, Schneesturm, Hitzewelle, Dürre). Das besondere Wetter der Klimata gehört dazu: Schauer zu Regen, Schneeregen zu Schnee, Sturm zu Gewitter. Wann etwas vorkommen kann, bestimmen weiter die Jahreszeiten: Schnee nur im Winter, Hitzewellen nur im Sommer und so weiter. Kann in einer Jahreszeit keines der gewählten Wetter vorkommen, bleibt sie klar, und der Reiter sagt dir, welche das ist.

## Wolken <!-- #clouds -->

Ohne Jahreszeiten: die Wolken am Himmel, die das ganze Spiel über so bleiben wie gewählt. **Nach der Bedeckung** (am Anfang) zeigt Schönwetterwolken auf so viel vom Himmel, wie **Bedeckung** angibt; die anderen Möglichkeiten zeigen den Himmel eines bestimmten Wetters (Klar, Bewölkt, Regen und so weiter). Das betrifft nur das Aussehen des Himmels; Regen und Schnee und ihre Wirkung gibt es nur mit den Jahreszeiten.

## Bedeckung <!-- #cover -->

Wenn „Wolken“ auf „Nach der Bedeckung“ steht: wie viel vom Himmel bedeckt ist, 0 bis 100 %, am Anfang 45 %.

## Klima <!-- #climate -->

Mit Jahreszeiten. Das Klima, dem die Jahreszeiten folgen: ihre Länge, ihre Temperaturen und ihr Wetter ([das Klima der Karte](../../../mechanics/climate.md)). Ein Klick nimmt die nächste Möglichkeit.

- **Wie die Karte** (am Anfang): das Klima, das die Karte nennt; bei einer Karte des Originals oder einem Kartenordner von wkbai ohne Klima das, das sich aus Breitengrad und Feldern der Karte ergibt; jede andere Karte ohne Klima spielt „Klassisch“.
- **Nach Breitengrad und Karte:** aus dem Breitengrad und den Feldern der Karte berechnet, auf jeder Karte.
- **Klassisch (das des Spiels):** vier gleich lange Jahreszeiten und das Wetter, das auf dieser Seite beschrieben ist.
- **Gemäßigt ozeanisch**, **Kontinental**, **Mediterran**, **Steppe**, **Heiße Wüste**, **Flussoase (jährliche Flut)**, **Monsun (trocken und nass)**, **Tropischer Regenwald**, **Subarktisch**, **Maritim subarktisch:** dieses Klima, auf jeder Karte.

## Breitengrad <!-- #latitude -->

Mit Jahreszeiten. Wie weit nördlich oder südlich die Karte liegt. Davon hängen die Bahn der Sonne und die Länge der Tage ab und, wenn das Klima berechnet wird, auch das Klima. **Wie die Karte** (am Anfang): der Breitengrad der Karte selbst ([Sonne und Breitengrad](../../editor/latitude.md)). **−** und **+** stellen einen von 75 S bis 75 N ein, in Schritten von 1 Grad oder mit der Umschalttaste von 10; unter 75 S geht es zurück zu „Wie die Karte“.

## Das Wetter jeder Jahreszeit <!-- #each-seasons-weather -->

Mit Jahreszeiten gibt es für jede eine Schaltfläche: wie rau ihr Wetter ist.

- **Mild:** mildere Jahreszeiten, seltene Stürme.
- **Normal.**
- **Rau:** kältere Winter, heißere Sommer, mehr Stürme, Fluten und Dürren.
- **Zufällig** (am Anfang): jedes Jahr neu gewählt.

Unter jeder Jahreszeit steht, was sie bringt: der Winter Schnee, Schneestürme und Frost; der Frühling Regen, Stürme und steigende Flüsse; der Sommer Hitzewellen, Dürren und Gewitter; der Herbst Regen, Starkregen und Nebel. Mit einem Klima bringen die Jahreszeiten stattdessen dessen Wetter.

## Bauern schlafen nachts <!-- #peasants-sleep-at-night -->

Mit Tag und Nacht; am Anfang an. Bauern gehen nachts heim in ihre Häuser, Dörfer, Gutshöfe und Burgen und kommen am Morgen wieder heraus. Ein Feind in der Nähe eines Gebäudes weckt alle, die darin schlafen, aber vor Tagesanbruch arbeitet niemand ([Bauern bei Nacht](../../../mechanics/peasant-lodging.md#woken-by-the-enemy)).

## Feldarbeiter überwintern im Haus <!-- #farmers-winter-indoors -->

Mit Jahreszeiten; am Anfang an. Feldarbeiter bleiben im Winter, wenn nichts wächst, im Haus.

## Flussströmung <!-- #river-currents -->

Mit Jahreszeiten; am Anfang an. Fließendes Wasser trägt Einheiten flussabwärts und verletzt sie, wo es tief oder schnell ist. Sie schwimmen ans Ufer. Regen und Fluten machen das Wasser schneller. Siehe [Wasser, Strömung und Schwimmen](help:mechanic/river-currents).

## Nebelarten <!-- #kinds-of-fog -->

Neben dem Schalter „Jahreszeiten und Wetter“, wenn die Jahreszeiten an sind; am Anfang aus. Aus: Es gibt nur eine Art Nebel, das Nebelwetter, immer gleich dicht und überall auf der Karte gleich. An: Das Nebelwetter reicht von dünnem Dunst bis zu dichtem Nebel, und dazu kommen drei Nebel, die nur an bestimmten Stellen liegen: Morgennebel in den Tälern, Seenebel an den Küsten und Wolken auf den Bergkuppen. Wo sie liegen, verkürzen sie die Sicht. Der Morgennebel braucht außerdem Tag und Nacht. Die drei kommen auch dann, wenn „Nebel“ unter [Mögliches Wetter](#weather-that-may-come) ausgeschaltet ist, denn dort geht es nur um das Nebelwetter. Im Mehrspielermodus gilt die Wahl des Hosts für alle. Siehe [die Nebelarten](../../../mechanics/seasons-weather.md#the-kinds-of-fog).

## Cheat-Modus <!-- #cheat-mode -->

Nur im Gefecht, nie im Mehrspielermodus; am Anfang aus. An: **F9** öffnet im Spiel ein Fenster, in dem du Tageszeit, Jahreszeit und Wetter nach Belieben einstellst. Schaltet auch die anderen [Cheat-Tasten](help:key/serverWindow) ein.

> wkbai: Nichts davon gibt es im Originalspiel, dort ändern sich Licht und Wetter nie. Ist hier alles aus, spielt sich wkbai wie das Original.
