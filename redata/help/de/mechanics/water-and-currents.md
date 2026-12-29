---
title: Flussströmung und Schwimmen
order: 105
translation-of: ede9609d5bc0
---

# Flussströmung und Schwimmen <!-- #river-currents-and-swimming -->

> **wkbai.** Die Flussströmung gibt es nur in wkbai; im Original hält Wasser Einheiten nur auf oder lässt sie waten. Sie gehört zu den Jahreszeiten: Der Schalter **Flussströmung** im [Reiter Jahreszeiten & Wetter](../ui/frontend/skirmish/weather.md#river-currents) der Lobby (anfangs an) erscheint, sobald Jahreszeiten und Wetter an sind. Der Host entscheidet, und das Spiel berechnet sie für jeden Spieler gleich, unabhängig von seinen Grafikeinstellungen.

Fließendes Wasser schiebt die Einheiten, die darin stehen. Wo es tief oder schnell ist, verletzt es sie, und sie schwimmen ans Ufer. Die Strömung ist die, die du siehst: Flüsse fließen in ihrem Lauf, bei Regen und Hochwasser schneller. Gefrorenes Wasser hat keine Strömung.

## Wie tief das Wasser ist <!-- #how-deep-the-water-is -->

- **Flach:** bis 0,75 m. Einheiten gehen einfach hindurch; nur schnelles Wasser schiebt sie.
- **Normal:** 0,75 bis 1,5 m, so tief, wie Landeinheiten gehen können.
- **Hochwasser:** alles Wasser und das überflutete Land, solange die Flüsse um 0,3 m oder mehr gestiegen sind ([Überschwemmungen](seasons-weather.md#floods)).

## Wie schnell das Wasser fließt <!-- #how-fast-the-water-flows -->

- **Langsam:** das meiste durchwatbare Wasser bei schönem Wetter.
- **Normal:** dasselbe Wasser bei Regen und Starkregen, die es beschleunigen, umso mehr, je höher es steigt.
- **Schnell:** die schnellsten Abschnitte eines Flusses bei Regen und Hochwasser.

Der Erbauer einer Karte kann auch die Geschwindigkeit eines Flusses festlegen (siehe [Fließgeschwindigkeiten](../ui/editor/water.md#waterway-speeds)); das Wetter beschleunigt ihn dann genauso.

## Was es bewirkt <!-- #what-it-does -->

Einmal pro Sekunde wird jede Einheit in fließendem Wasser mit der Strömung geschoben und kann einen Teil ihrer Trefferpunkte verlieren:

| Wasser | Langsam | Normal | Schnell |
|---|---|---|---|
| Flach | nichts | nichts | 0,4 m pro Sekunde geschoben |
| Normal | 0,5 m/s geschoben | 1 m/s geschoben, 0,5 % pro Sekunde | 1,8 m/s geschoben, 1,5 % pro Sekunde |
| Hochwasser | 0,6 m/s geschoben, 3 % pro Sekunde | 1,2 m/s geschoben, 3 % pro Sekunde | 2 m/s geschoben, 3 % pro Sekunde |

- 0,5 % pro Sekunde töten eine Einheit in etwa 3 Minuten, 1,5 % in etwa einer Minute, 3 % in etwa 30 Sekunden. Untote verlieren doppelt so viel.
- Überflutetes Land, das tief genug zum Ertrinken ist, ertränkt Einheiten wie bisher ([Überschwemmungen](seasons-weather.md#floods)); die Strömung kommt nicht noch obendrauf.

## Schwimmen <!-- #swimming -->

- **Einheiten schwimmen hinaus.** Eine vom Wasser mitgerissene Einheit schwimmt mit halbem Tempo, zusammen mit der Strömung: weiter in Richtung ihres Ziels oder, wenn sie keinen Befehl hatte, zum nächsten Ufer. Auf trockenem Land macht sie weiter.
- **In flachem Wasser** reißt es Einheiten nicht von den Füßen; sie gehen weiter.
- **Formationen, Schiffe und Gebäude** werden nicht mitgerissen. Mitglieder einer Formation werden trotzdem verletzt.
- **Schwimmende werden an der Wasseroberfläche gezeichnet**, mit Schwimmbewegungen: der Körper nach vorn geneigt und der Kopf oben, die Beine schlagen, und die Arme ziehen. Einheiten in Roben neigen sich weniger; berittene schwimmen waagerecht, und die Beine des Pferdes paddeln; die Schnatternde Horde versinkt bis zu den Köpfen. wkbai macht diese Bewegungen aus dem Gang jeder Einheit (der Späher hat eine eigene in den Dateien des Spiels, und hat ein Mod oder ein HD-Modell eine eigene Schwimmbewegung, wird sie benutzt).

## Wem es anders ergeht <!-- #who-fares-differently -->

- **Kriegsmaschinen** (Rammböcke, Bombarden, Triboke, Mangonels, Belagerungstürme, Karren, der Todeswurm und Ähnliches) können nicht schwimmen. Wo das Wasser tief oder hoch genug ist, um sie mitzureißen, versinken sie, verlieren 15 % pro Sekunde und werden dabei mit einem Drittel der Strömung mitgeschleift. In flachem Wasser werden sie nur ein wenig mitgezogen.
- **Riesige Kreaturen** (der Behemoth, die großen Elementare, der Spinnendämon) treiben mit der Strömung, können aber nicht hinausschwimmen und werden verletzt wie alle.
- **Der Erzengel Michael und Abaddon** gehen unberührt auf dem Flussbett: Das Wasser reißt sie weder mit noch verletzt es sie. Sie ertrinken auch nicht mehr bei Überschwemmungen und brechen nicht durch tauendes Eis, egal ob die Strömung an oder aus ist.

## Wege und die KI <!-- #paths-and-the-ai -->

- **Wege** führen nach Möglichkeit um das gefährliche Wasser herum: Der Weg einer Landeinheit meidet Wasser, das sie mitreißen oder verletzen würde, umso mehr, je gefährlicher es ist. Ein zugefrorener Fluss hat keine Strömung, Wege führen also geradewegs über sein Eis.
- **Die Computergeneräle** führen ihre Einheiten aus Wasser, das ihnen schadet, und Kriegsmaschinen aus Wasser, das sie mitreißen würde, auf das nächste trockene Land.

## Einstellungen <!-- #settings -->

- **Flussströmung** (Lobby): Ist sie aus oder gibt es keine Jahreszeiten, geschieht nichts davon.
- **Schwimmbewegungen:** `"madeSwimAnimations": false` in `wkconfig.json` ([Einstellungen ohne Menü](../options/config-file.md#madeswimanimations)) hindert wkbai daran, die Bewegungen zu erzeugen; ein Schwimmender spielt dann seinen Gang ab, verlangsamt.
