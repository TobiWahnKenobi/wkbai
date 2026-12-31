---
title: Das Klima der Karte
order: 141
translation-of: 479e6f8bd754
---

# Das Klima der Karte <!-- #the-maps-climate -->

Sind die [Jahreszeiten](seasons-weather.md) an, kann eine Karte ein Klima haben: wie lang jede Jahreszeit dauert, wie warm sie ist, welches Wetter sie bringt und wie die Flüsse steigen. Das Klima einer Karte ergibt sich daraus, wo sie liegt (ihrem [Breitengrad](../ui/editor/latitude.md)) und was auf ihr ist. In der Lobby kannst du unter [Klima](../ui/frontend/skirmish/weather.md#climate) ein anderes wählen oder **Klassisch**: die vier gleich langen Jahreszeiten des Spiels (etwa 12, 24, 11 und −3 °C) und ihr Wetter, wie unter [Jahreszeiten und Wetter](seasons-weather.md) beschrieben.

## Die Klimate <!-- #the-climates -->

| Klima | Das Jahr (Frühling / Sommer / Herbst / Winter) | Mittel in °C | Wetter |
|---|---|---|---|
| **Gemäßigt ozeanisch** (Britannien) | gleichmäßig | 9 / 16 / 10 / 4 | das ganze Jahr Regen und Nebel, wenige Stürme, wenig Schnee |
| **Kontinental** | 20 / 30 / 20 / 30 % | 9 / 20 / 8 / −8 | kalte, trockene, schneereiche Winter; Sommergewitter; Hochwasser bei der Schneeschmelze im Frühling |
| **Mediterran** | 25 / 35 / 20 / 20 % | 15 / 26 / 18 / 10 | trockene, heiße Sommer mit Hitzewellen und Dürre; nasse, milde Winter, kaum Schnee |
| **Steppe** | 20 / 35 / 20 / 25 % | 10 / 24 / 9 / −6 | trocken; heiße Sommer, kalte, schneereiche Winter; niedrige Flüsse |
| **Heiße Wüste** | 25 / 40 / 20 / 15 % | 24 / 34 / 26 / 16 | klar, Hitzewellen und Dürre; seltene, heftige Stürme; bis zu 48 °C |
| **Flussoase** | wie die Wüste | wie die Wüste | wie die Wüste, dazu die [jährliche Flut](#the-annual-flood) des Flusses |
| **Monsun** | eine Trockenzeit (60 %) und eine Regenzeit (40 %) | 27 / 28 | die Trockenzeit klar und heiß; die Regenzeit Tag für Tag Starkregen und Gewitter |
| **Tropischer Regenwald** | eine trockenere Zeit (35 %) und eine Regenzeit (65 %) | 27 / 26 | das ganze Jahr Regen, Gewitter und Nebel |
| **Subarktisch** | 15 / 15 / 15 / 55 % | 0 / 13 / 0 / −18 | ein langer Winter mit Schnee und Schneestürmen; ein kurzer, milder Sommer |
| **Maritim subarktisch** (Island, die Färöer, Norwegens Küste) | 20 / 20 / 25 / 35 % | 2 / 10,5 / 5 / 0,5 | kühle Sommer; Winter um 0 °C, mit Regen, Schneeregen und Schnee im Wechsel; das ganze Jahr bewölkt, nass und windig, mit mehr Stürmen als irgendwo sonst; das Wetter wechselt alle ein bis zwei Minuten |

**Gebirge:** Auf einer Karte mit großen Höhenunterschieden ist jedes Klima außer Monsun und Regenwald zugleich ein Gebirgsklima: Der Winter ist länger, es ist 2 °C kälter, es gibt mehr Schnee und Nebel, und die Schneeschmelze lässt die Flüsse im Frühling stärker steigen.

Je höher die Karte über dem Meer liegt, desto kälter ist sie (0,65 °C je 100 m); je mehr Meer sie hat, desto milder ihre Jahreszeiten, desto mehr Nebel und Wind und desto wechselhafter ihr Wetter; Wälder bringen etwas mehr Regen und Nebel, Sand und Wüste weniger Regen. Beim maritim subarktischen Klima steckt das Meer schon in den Zahlen: Es macht dieses Klima weder milder noch wechselhafter.

**Das Meer auf der Luvseite** zählt ebenfalls: Die Luft über einer Karte ist über das Land oder Meer gezogen, aus dem der vorherrschende [Wind](seasons-weather.md#wind) kommt. Als Meeranteil einer Karte zählt der größere von zwei Werten: ihr gesamter Anteil an offenem Meer oder 60 % des Meeres auf dieser Seite (je näher am Rand, desto mehr zählt ein Feld). Meer entlang des Luvrandes zählt viel mehr als dasselbe Meer auf der Leeseite.

**Eine warme Strömung** vor der Küste (wie der Golfstrom), die eine Karte in ihrer `map.json` angeben kann ([das Kartenformat](../ui/editor/map-format.md)): Die Karte gilt bei der Berechnung ihres Klimas als Küste (mindestens 25 % Meer), ihre Jahreszeiten sind milder wie bei mehr Meer, und nördlich oder südlich von 40° sind Frühling, Herbst und Winter wärmer, ab 60° um 1, 1,5 und 3 °C.

## Schauer, Schneeregen und Sturm <!-- #showers-sleet-and-gales -->

Jedes Klima außer Klassisch hat drei eigene Wetterlagen:

- **Schauer:** Schauer mit sonnigen Abschnitten. Ein Teil des Regens fällt in jedem Klima als Schauer (30–50 %), am häufigsten nach dem Regen, wenn es aufklart.
- **Schneeregen:** Regen und Schnee zusammen, nahe 0 °C.
- **Sturm:** ein trockener Windsturm, am häufigsten im maritim subarktischen und ozeanischen Herbst und Winter, selten im Sommer.

Was jede davon im Spiel bewirkt, steht unter [Jahreszeiten und Wetter](seasons-weather.md#weather).

## Wie schnell das Wetter wechselt <!-- #how-fast-the-weather-changes -->

Mit einem Klima dauert eine Wetterlage so lang wie eine klassische (10–35 % einer Jahreszeit, zwischen 45 Sekunden und 10 Minuten) mal dem Takt des Klimas für diese Jahreszeit, mindestens aber 20 Sekunden und höchstens 30 Minuten. Auf einer Karte mit viel Meer wechselt es bis zu einem Viertel schneller. Die Einstellung [Wechsel](../ui/frontend/skirmish/weather.md#weather-changes) in der Lobby verändert das noch einmal.

| Klima | Takt (Frühling / Sommer / Herbst / Winter) | Wind (Frühling / Sommer / Herbst / Winter) | Fronten |
|---|---|---|---|
| **Gemäßigt ozeanisch** | 0,5 / 0,6 / 0,5 / 0,45 | 1,2 / 1 / 1,25 / 1,4 | stark |
| **Kontinental** | 0,9 / 1 / 1 / 2,2 | 1 / 0,85 / 0,95 / 1 | mittel |
| **Mediterran** | 0,9 / 1,8 / 0,8 / 0,7 | 1 / 0,9 / 0,95 / 1,1 | mittel |
| **Steppe** | 1 / 1,6 / 1,2 / 2 | 1,2 / 1 / 1,1 / 1,2 | schwach |
| **Heiße Wüste** | 2,2 / 2,8 / 2,2 / 2 | 1 / 1 / 0,9 / 0,9 | schwach |
| **Flussoase** | wie die Wüste | 0,8 | schwach |
| **Monsun** | trocken 1,6, nass 1,2 | trocken 0,8, nass 1,2 | schwach |
| **Tropischer Regenwald** | trockener 0,7, nass 0,6 | 0,6 | schwach |
| **Subarktisch** | 0,8 / 0,8 / 0,8 / 1,6 | 1 / 0,9 / 1,1 / 1,1 | mittel |
| **Maritim subarktisch** | 0,3 / 0,35 / 0,3 / 0,25 | 1,5 / 1,25 / 1,6 / 1,8 | am stärksten |

- **Takt** unter 1: kürzere Wetterlagen, das Wetter wechselt also öfter; über 1: längere, beständige (die Sonne einer Wüste, der Frost eines kontinentalen Winters).
- **Wind:** Die Windstärke nach dem Wetter wird damit malgenommen ([Wind](seasons-weather.md#wind)); das Meer gibt bis zu einem Viertel dazu.
- **Fronten:** wie stark das Wetter in Fronten abläuft (siehe unten).

## Wetter in Fronten <!-- #weather-in-fronts -->

Mit einem Klima folgt das nächste Wetter aus dem jetzigen. Wetterlagen, die einander ähneln, folgen am häufigsten aufeinander: Wolken kommen vor und nach fast allem, Regen, Starkregen und Schauer lösen einander ab, eine Hitzewelle weicht einem Gewitter oder einer Dürre; aus Nebel wird selten Sturm. Über eine Jahreszeit kommt jedes Wetter trotzdem so oft vor, wie die Mischung des Klimas es vorsieht.

Dazu läuft das Wetter in **Fronten** ab: klar, zuziehend, Regen, Schauer, wieder klar, öfter so als umgekehrt. Eine Hitzewelle entlädt sich in einem Gewitter, dann klart es auf. Wie streng sich das Wetter daran hält, hängt vom Klima ab (Tabelle oben): am stärksten im maritim subarktischen Klima und am Ozean, schwach in Wüsten und Tropen. Zieht eine Front durch, dreht der [Wind](seasons-weather.md#wind) und wird böig. Regen und Schnee kündigen sich einige Minuten vorher am Himmel an ([vor dem Regen](../options/graphics/sky-weather.md#clouds)).

## Trockenzeit und Regenzeit <!-- #the-dry-and-the-wet-season -->

Monsun und Regenwald haben weder Frühling noch Winter: Ihr Jahr besteht aus **Trockenzeit** und **Regenzeit**, und so nennt sie auch die [Wetterzeile](../ui/hud/top-bar.md#weather-line).

## Wie die Karte ihr Klima bestimmt <!-- #how-the-map-sets-its-climate -->

Eine Karte kann ihr Klima in der `map.json` angeben ([das Kartenformat](../ui/editor/map-format.md)) oder es vom Spiel ermitteln lassen (**Nach Breitengrad und Karte**):

- **Der Breitengrad** gibt die Grundlage: Regenwald nahe dem Äquator, dann Monsun, Wüste, mediterran (oder Steppe im Landesinneren), ozeanisch (oder kontinental im Landesinneren), und jenseits von 58° Nord oder Süd: ozeanisch an einer schneefreien Küste bis 64°, maritim subarktisch an einer Küste weiter nördlich oder mit etwas Schnee, und subarktisch im Landesinneren oder unter viel Schnee.
- **Die Felder** entscheiden dazwischen: Viel Sand oder Wüste macht eine Wüste, viel Schnee ein kontinentales Klima, trockenes Land fern vom Meer eine Steppe, und trockenes Land mit einem Fluss, der von jenseits des Kartenrands kommt, eine Flussoase. Im hohen Norden ist eine Küste eine Karte mit mindestens 20 % Meer, das Meer auf der Luvseite (oben) mitgezählt; mit einer warmen Strömung ist sie es immer.

Der [Abschnitt „Klima“ im Karteneditor](../ui/editor/climate.md) zeigt, was die Karte ergibt und warum.

## Die jährliche Flut <!-- #the-annual-flood -->

In einer Flussoase steigt der Fluss jedes Jahr im Spätsommer und Herbst vom Oberlauf her um bis zu 2,5 m, egal wie das Wetter auf der Karte ist, und fällt wieder. Er überschwemmt das tiefe Land am Fluss wie ein Regenhochwasser ([Überschwemmungen](seasons-weather.md#floods)). Das überflutete Ackerland bringt danach ein Jahr lang **25 % mehr** ein. Die KI-Generäle bauen außerhalb des Überschwemmungslands.

## Schneeschmelze und Wälder <!-- #snowmelt-and-forests -->

- **Schneeschmelze:** Nach einem schneereichen Winter steigen die Flüsse im Frühling, je mehr Schnee, desto höher (am meisten im kontinentalen, subarktischen und im Gebirgsklima).
- **Wälder halten den Regen zurück:** Auf einer waldreichen Karte steigen die Hochwasser niedriger und langsamer, bis hin zu halber Höhe.

## Die ursprünglichen Karten <!-- #the-original-maps -->

Die ursprünglichen Karten haben Breitengrade, die wkbai vergeben hat: die Provinzen der Kampagne von 37° N (Samnos) bis 52° N (Angland), je nachdem, wo sie auf der Kampagnenkarte liegen, die Mehrspielerkarten von 35° N (Schlacht von Abbasid) bis 62° N (Schneegipfel) nach Name und Aussehen. Steht „Klima“ in der Lobby auf **Wie die Karte**, spielen sie das Klima, das sich aus diesem Breitengrad und ihren Feldern ergibt (die meisten sind gemäßigt ozeanisch oder mediterran). Eigene Kartenordner von wkbai ohne Klima in ihrer `map.json` (aus dem Karteneditor oder den Kartenwerkzeugen) werden genauso aus Breitengrad und Feldern berechnet. Andere Karten ohne Klima und Spielstände aus der Zeit vor den Klimaten behalten die klassischen Jahreszeiten.

> wkbai: Das Originalspiel hat weder Jahreszeiten noch Klima. Wähle in der Lobby **Klassisch**, wenn du die Jahreszeiten so willst, wie sie vor den Klimaten waren.
