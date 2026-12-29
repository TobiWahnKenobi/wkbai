---
title: Sicht und Nebel
order: 10
translation-of: be9c88d402b3
---

# Sicht und Nebel <!-- #view-and-fog -->

Wie weit du sehen kannst, der Dunst in der Ferne und wie weit der Blickwinkel der Kamera ist. Entfernungen stehen in den Einheiten des Spiels (ein Feld der Karte ist 5 Einheiten breit).

Die [Grafikqualität](quality.md) stellt Sichtweite und Nebel ein; du kannst sie danach hier ändern, ohne die Stufe zu verlieren.

![Grafik > Sicht und Nebel](shot:options-view)

## Sichtweite: ganze Karte <!-- #view-distance-whole-map -->

An: Alles auf der Karte wird gezeichnet, wie weit es auch weg ist. Aus (Standard): Es gilt die Sichtweite darunter.

- **Kosten:** Steht die Kamera hoch über einer großen Karte, wird viel mehr gezeichnet. Auf heutigen Computern meist wenig.

## Sichtweite <!-- #view-distance -->

Bis zu welcher Entfernung von der Kamera die Landschaft und alles darauf gezeichnet wird: 100 bis 50.000, Standard 350 (wie im Original). Der Entfernungsnebel wächst mit, sodass der ferne Rand verblasst, statt scharf abzubrechen. Ausgegraut, solange „Sichtweite: ganze Karte“ an ist.

- **Kosten:** Je weiter sie reicht, desto mehr ist zu zeichnen; spürbar nur, wenn die Kamera hoch oben steht.

## Ohne Nebel <!-- #fog-off -->

An: gar kein Entfernungsnebel; die Landschaft bleibt bis zur Sichtweite klar, und auch Regen, Schnee und Nebel verkürzen die Sicht nicht ([Wetterdunst](shadows-light.md#weather-haze-air-fog)). Aus als Standard und bei jeder Qualität; Ultra hat auch ohne diese Einstellung keinen Entfernungsnebel auf der Karte, nur den Dunst des Wetters.

## Eigene Nebelentfernungen <!-- #own-fog-distances -->

An: Der Nebel nutzt die beiden Entfernungen darunter, statt der Sichtweite zu folgen. Standardmäßig aus. Ausgegraut, solange „Ohne Nebel“ an ist.

## Nebel beginnt <!-- #fog-near -->

Mit „Eigene Nebelentfernungen“: wo der Nebel beginnt, 1 bis 50.000. Standard 166.

## Nebel endet (undurchsichtig) <!-- #fog-far-opaque -->

Mit „Eigene Nebelentfernungen“: wo der Nebel alles verdeckt, 1 bis 50.000. Standard 332. Bleib damit innerhalb der Sichtweite, sonst endet die Landschaft vor dem Nebel.

## Nebelbeginn (Anteil des Endes) <!-- #fog-start-of-fog-end -->

Ohne „Eigene Nebelentfernungen“: wo der Nebel beginnt, als Anteil der Entfernung, in der er endet: 0 bis 0,99, Standard 0,5 (auf halbem Weg). Kleinere Werte ergeben einen langen, weichen Dunst, größere einen kurzen Streifen kurz vor dem Ende. In einer Partie, in der in der Lobby [Tag und Nacht oder Jahreszeiten](../../ui/frontend/skirmish/weather.md) an sind, tritt der [Wetterdunst](shadows-light.md#weather-haze-air-fog) an die Stelle dieses Nebels: Der Entfernungsnebel ist dann nur ein kurzer Streifen vor dem Ende der Sicht, und diese Einstellung bewirkt nichts und ist ausgegraut.

## Eigene Nebelfarbe <!-- #own-fog-colour -->

An: Der Nebel hat die unten eingestellte Farbe statt der Farbe der Karte. Standardmäßig aus.

## Nebelfarbe: Rot <!-- #fog-colour-red -->

Mit „Eigene Nebelfarbe“: der Rotanteil der Nebelfarbe, 0 bis 1. Standard 0,62.

## Nebelfarbe: Grün <!-- #fog-colour-green -->

Mit „Eigene Nebelfarbe“: der Grünanteil, 0 bis 1. Standard 0,77.

## Nebelfarbe: Blau <!-- #fog-colour-blue -->

Mit „Eigene Nebelfarbe“: der Blauanteil, 0 bis 1. Standard 0,90. Ein Farbfeld hinter diesem Regler zeigt die Farbe, die die drei ergeben.

## Nebel am Kartenrand <!-- #map-edge-fog -->

An (Standard): Das Land außerhalb des spielbaren Bereichs verschwindet im Nebel, bevor das Gitter der Karte endet, sodass du nie siehst, wie ihr Rand abbricht. Mit [Karte erweitern](terrain-grass.md#extend-map) reicht das gezeichnete Land weiter über die Karte hinaus.

## Randnebel beginnt <!-- #edge-fog-starts -->

Mit „Nebel am Kartenrand“: wo der Nebel beginnt, gemessen über den Streifen zwischen dem Rand des spielbaren Bereichs (0) und dem Ende des Kartengitters (1). -1 bis 0,95, Standard -0,25: ein wenig innerhalb des spielbaren Bereichs.

## Randnebel undurchsichtig ab <!-- #edge-fog-opaque-at -->

Mit „Nebel am Kartenrand“: wo er alles verdeckt, auf derselben Skala, 0 bis 0,95. Standard 0,5, auf halbem Weg nach draußen.

## Sichtfeld <!-- #field-of-view -->

Wie weit der Blick der Kamera ist, von oben nach unten, in Grad: 20 bis 100, Standard 52. Kleine Werte wirken wie ein Teleobjektiv, große zeigen mehr um dich herum.

> wkbai: Das Original hat eine feste Sichtweite und festen Nebel. Alle diese Einstellungen gibt es nur in wkbai; die Standardwerte und die Qualität Original entsprechen dem Original.
