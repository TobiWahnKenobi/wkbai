---
title: Grafik
order: 10
translation-of: 878012fd0942
---

# Grafik <!-- #graphics -->

Der Reiter „Grafik“ hat zehn Seiten. Zusammen bestimmen sie, wie weit du siehst, wie Himmel, Licht, Wasser und Boden aussehen und wie das Bild am Ende bearbeitet wird. Die erste, „Qualität“, stellt die meisten anderen auf einmal ein.

| Seite | Was sie einstellt |
|---|---|
| [Qualität](quality.md) | Die Grafikqualität insgesamt (Original, Niedrig, Mittel, Hoch, Sehr hoch, Ultra) und der Benchmark, der die höchste findet, die auf deinem Computer flüssig läuft |
| [Sicht und Nebel](view-fog.md) | Wie weit du siehst, der Entfernungsnebel, der Nebel am Kartenrand, das Sichtfeld |
| [Himmel und Wetter](sky-weather.md) | Der Himmel, die Wolken, wie viel Regen und Schnee gezeichnet wird, Schnee und Eis, Regenbögen |
| [Schatten und Licht](shadows-light.md) | Schatten von Gebäuden und Einheiten, Raytracing-Schatten, Licht von Feuern und vom Himmel, indirektes Licht, Umgebungsverdeckung |
| [Wasser](water.md) | Das Aussehen des Wassers, fließende Flüsse, Wasserfälle, Spiegelungen |
| [Gelände und Gras](terrain-grass.md) | Form und Glanz des Bodens, das Land jenseits des Kartenrands, Gras |
| [Modelle](models.md) | Wie Gebäude und Einheiten beleuchtet werden |
| [Bild](picture.md) | Belichtung, Helligkeit, Kontrast, Sättigung |
| [Kantenglättung](anti-aliasing.md) | Glatte Kanten, Hochskalierung, Schärfen, Texturfilterung |
| [Effekte](effects.md) | Bloom, Bewegungsunschärfe, Tilt-Shift |

## Der erweiterte Renderer <!-- #the-enhanced-renderer -->

Die meisten eigenen Effekte von wkbai (volumetrische Wolken, das neue Wasser, Gras, Tessellation, das Licht vom Himmel und von Feuern, Raytracing, Nachbearbeitung) brauchen den erweiterten Renderer, der standardmäßig an ist (`enhancedGraphics` in der [Einstellungsdatei](../config-file.md#enhancedgraphics)). Ohne ihn wird das Spiel so gezeichnet, wie das Original es zeichnet, und diese Einstellungen bewirken nichts.

## Was am meisten kostet <!-- #what-costs-the-most -->

Die folgenden Bildzeiten wurden bei 1920 x 1080 auf einer Radeon RX 6900 XT gemessen; eine langsamere Grafikkarte braucht länger, aber im selben Verhältnis.

- **Wolkenqualität** Hoch oder Ultra: Mit vielen Wolken im Blick brauchen der Himmel und seine Wolken etwa 3 ms pro Bild auf Hoch und 4 ms auf Ultra, gegenüber 1 ms auf Niedrig (gemessen bei 1280 x 720; ein größeres Bild kostet mehr). Einer der größten Posten.
- **Wasser** und **Wasserfälle:** etwa 0,6 ms pro Bild bei Hoch und 0,9 ms bei Ultra mehr als Original, bei Blick auf einen großen Fluss und einen Wasserfall.
- **Kantenglättung** AMD FSR 3.1 in voller Auflösung: etwa 0,5 ms; mit Hochskalierung durch FSR 3.1 wird das Bild stattdessen schneller fertig.
- **Spiegelungen mit Raytracing:** etwa 0,3 bis 0,4 ms. Raytracing-Schatten kosten etwa 5 bis 6 ms mehr als die Schattenkarte, die sie ersetzen, machen dem Prozessor aber weniger Arbeit ([Raytracing-Schatten](shadows-light.md#ray-traced-shadows)).
- **Indirektes Licht** (dynamische GI) Niedrig oder Hoch: 0,1 bis 0,3 ms.
- **Karte erweitern:** fast nichts pro Bild, aber der Aufbau des fernen Landes dauert beim Laden einer Karte: einige Sekunden bei Mittel und Hoch, bis zu etwa 12 Sekunden bei Ultra (weniger, sobald es auf der Festplatte liegt).
- Die meisten anderen Einstellungen (Gras, Nebel, Regenbögen, die Bildregler, die Beleuchtung der Modelle) kosten zu wenig, um es zu messen.

## Auf einem langsameren Computer <!-- #on-a-slower-computer -->

Der schnellste Weg: eine niedrigere [Grafikqualität](quality.md#graphics-quality), oder lass den [Benchmark](quality.md#benchmark) eine wählen. Willst du deine eigene Mischung behalten, stell zuerst diese herunter, in dieser Reihenfolge:

1. **Hochskalierung** auf Qualität oder Ausgewogen ([Kantenglättung](anti-aliasing.md#upscaling-amd-fsr)): der größte Gewinn für den kleinsten Verlust.
2. **Wolkenqualität** auf Niedrig oder **Wolken** auf Lichtstrahlen ([Himmel und Wetter](sky-weather.md)).
3. **Wasser** auf Mittel oder Niedrig ([Wasser](water.md#water)).
4. **Indirektes Licht** aus, **Wetter- und Jahreszeiteneffekte** auf Niedrig.
5. **Grasentfernung** und **Grasdichte** herunter ([Gelände und Gras](terrain-grass.md)).

Bist du von Sehr hoch oder Ultra ausgegangen, probiere auch eine kürzere [Sichtweite](view-fog.md#view-distance) und [Karte erweitern](terrain-grass.md#extend-map) auf Nah oder Aus: Diese beiden Stufen zeigen das Land weit über die Karte hinaus.

## Raytracing <!-- #ray-tracing -->

**Raytracing-Schatten**, **Wasserspiegelungen (Raytracing)** und die Stufe Ultra bei **Spiegelungen auf Gebäuden und Einheiten** brauchen eine Grafikkarte, die Strahlen aus ihren Shadern verfolgen kann (DirectX 12 Raytracing 1.1 oder das Gleiche in Vulkan). Ohne eine solche Karte gilt das gewöhnliche Verfahren, und sie kosten nichts.
