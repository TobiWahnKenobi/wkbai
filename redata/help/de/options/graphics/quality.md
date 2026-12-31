---
title: Qualität
order: 5
translation-of: 0b266d7eb5c8
---

# Qualität <!-- #quality -->

Die erste Grafikseite. Eine Wahl stellt die Grafik als Ganzes ein, vom Aussehen des Originalspiels bis zu allem, was wkbai zeichnen kann; der Benchmark findet die höchste Stufe, die auf deinem Computer flüssig läuft.

![Grafik > Qualität](shot:options-preset)

## Grafikqualität <!-- #graphics-quality -->

Sechs Stufen. Jede stimmt die Einstellungen der anderen Grafikseiten aufeinander ab (Sichtweite und Nebel, Wasser, Wolken, Licht, Schatten, Gras, Gelände, Effekte und Kantenglättung):

| | Original | Niedrig | Mittel | Hoch | Sehr hoch | Ultra |
|---|---|---|---|---|---|---|
| [Sichtweite](view-fog.md#view-distance) | 350 (wie im Original) | 500 | 700 | 1000 | 5000 | Ganze Karte |
| [Nebel](view-fog.md) | Wie im Original | Ab halbem Weg | Ab halbem Weg | Ab 60 % | Ab 70 % | Keiner auf der Karte |
| [Wetterdunst](shadows-light.md#weather-haze-air-fog) | Aus | An | An | An | An | An |
| [Nebelbänke](shadows-light.md#fog-banks-kinds-of-fog) | Aus | Aus | Aus | An | An | An |
| [Wasser](water.md#water) | Original | Niedrig | Mittel | Hoch | Sehr hoch | Ultra |
| [Wasserfälle](water.md) | Aus | Niedrig | Mittel | Hoch | Hoch | Ultra |
| [Wolken](sky-weather.md) | Original | Ziehende Schatten | Volumetrisch | Volumetrisch | Volumetrisch | Volumetrisch |
| Wolkenqualität / Wolkendetails | - | - | Niedrig / Mittel | Mittel / Hoch | Hoch / Sehr hoch | Ultra / Ultra |
| [Wolken in zwei Höhen](sky-weather.md#two-levels-of-cloud) | - | - | Aus | Aus | Ein | Ein |
| Feuer | Original | Niedrig | Niedrig | Hoch | Hoch | Hoch |
| Wetter- und Jahreszeiteneffekte | Niedrig | Niedrig | Mittel | Hoch | Hoch | Ultra |
| Schnee- / Eisqualität | Niedrig / Niedrig | Niedrig / Niedrig | Mittel / Mittel | Mittel / Mittel | Hoch / Hoch | Ultra / Hoch |
| Nasse Flächen bei Regen | Aus | Aus | Niedrig | Hoch | Hoch | Hoch |
| Beleuchtung der Modelle | Pro Ecke (Original) | Pro Pixel, Himmelslicht | Pro Pixel, Himmelslicht | Pro Pixel, Himmelslicht | Pro Pixel, Himmelslicht | Pro Pixel, Himmelslicht |
| Licht vom Himmel / indirektes Licht | Aus / Aus | Aus / Aus | An / Aus | An / Niedrig | An / Hoch | An / Ultra |
| Spiegelungen auf Gebäuden und Einheiten | Niedrig | Niedrig | Niedrig | Hoch | Hoch | Ultra (Raytracing) |
| Raytracing-Schatten und -Wasserspiegelungen | Aus | Aus | Aus | Aus | Aus | An |
| Details der Gebäudeschatten | Original | Original | Original | Hoch | Sehr hoch | Sehr hoch |
| Mauerschatten, echte Figurenschatten | Aus | Mauern | Beide | Beide | Beide | Beide |
| Kontaktschatten | Aus | Aus | Aus | An | An | An |
| Baumschatten am Boden | Aus | An | An | An | An | An |
| Gras (Dichte, Entfernung) | Aus | Aus | 1,5; 60 | 3; 80 | 4; 120 | 6; 200 |
| Bäume im Wind | Aus | Schwanken | Schwanken und Blätter | Schwanken und Blätter | Schwanken und Blätter | Schwanken und Blätter |
| Gelände-Tessellation | Aus | Aus | Niedrig | Mittel | Mittel | Hoch |
| Parallax (Gelände / Modelle) | Aus / Aus | Aus / Aus | Aus / Niedrig | Aus / Hoch | Mittel / Hoch | Hoch / Hoch |
| [Karte erweitern](terrain-grass.md) | Aus | Aus | Aus | Nah | Fern | Horizont, Details Ultra |
| Texturen, Bäume und Baumschatten im fernen Land | - | - | - | - | An | An |
| Umgebungsverdeckung, Bloom | Aus | Aus | An | An | An | An |
| [Kantenglättung](anti-aliasing.md#anti-aliasing) | Aus | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Anisotrope Filterung | Aus | 4x | 8x | 16x | 16x | 16x |
| Regenbögen, Licht von Feuern, Licht durch Blätter | Aus | An | An | An | An | An |
| Reichweite der Nachtlichter | 240 | 240 | 240 | 240 | 300 | 400 |
| [HDR-Look](picture.md#hdr-look), Boden-Fresnel | Aus | An | An | An | An | An |

Die Zeile „Nebel“ sagt, wo der Entfernungsnebel beginnt, als Anteil der Entfernung, in der er endet. In einer Partie, in der in der Lobby [Tag und Nacht oder Jahreszeiten](../../ui/frontend/skirmish/weather.md) an sind, tritt der Wetterdunst an seine Stelle, und der Entfernungsnebel ist nur ein kurzer Streifen vor dem Ende der Sicht.

**Original** ist das Aussehen des Originalspiels: seine Sichtweite und sein Nebel, sein Wasser, sein Feuer und seine Wolkenschatten, kein HDR-Look, Modelle wie im Original an den Ecken beleuchtet, kein Gras und keine nachträglichen Bildeffekte.

**Ultra** zeigt, was wkbai kann: fast jede Einstellung auf der höchsten Stufe, die ganze Karte im Blick und das Land bis zum Horizont, ohne Entfernungsnebel. Nur der [Dunst des Wetters](shadows-light.md#weather-haze-air-fog) bleibt: An einem klaren Tag siehst du bis zum Horizont, Regen, Schnee und Nebel verkürzen die Sicht. (Willst du auch durch sie hindurchsehen, schalte [Ohne Nebel](view-fog.md#fog-off) ein.) Beim ersten Laden einer Karte dauert der Aufbau ihres fernen Landes bis zu etwa 12 Sekunden länger; danach kommt es von der Festplatte. Ultra braucht für seine Raytracing-Schatten und -Spiegelungen eine Grafikkarte mit [Raytracing](index.md#ray-tracing); ohne behält es die Schatten und Spiegelungen von Sehr hoch und alles andere von Ultra.

Änderst du danach eine dieser Einstellungen auf einer anderen Seite, zeigt die Qualität **Eigene**: deine eigene Mischung. Wählst du wieder eine Stufe, stellt sie alles neu ein.

Sichtweite, Nebel, Wetterdunst, HDR-Look und Boden-Fresnel stellt eine Stufe ebenfalls ein, aber du kannst sie ändern, ohne die Stufe zu verlieren: Die Seite sagt dann zum Beispiel, dass du Hoch **mit eigener Sichtweite und eigenem Nebel** spielst. Auch die Nebelbänke kannst du ändern, ohne die Stufe zu verlieren; das erwähnt die Seite nicht.

Was Geschmackssache ist oder von deinem Bildschirm abhängt, lässt eine Stufe in Ruhe: die Regler der Seite [Bild](picture.md), das Sichtfeld, die Hochskalierung, Bewegungsunschärfe und Tilt-Shift, V-Sync und den Anzeigemodus.

**Wann sie gilt:** sofort, außer **Details der Gebäudeschatten** und **Anisotrope Filterung**, die ab der nächsten Karte gelten, und **Karte erweitern**, dessen Land aufgebaut wird, wenn du auf OK klickst (das dauert einige Sekunden).

**Nach einem Update** kann eine Stufe andere Einstellungen bedeuten als vorher. Einstellungen, die auf einer Stufe gespeichert sind, werden beim Start von wkbai auf ihren neuen Stand gebracht und bleiben auf dieser Stufe; deine eigene Sichtweite, dein eigener Nebel und dein HDR-Look bleiben erhalten. Deine eigene Mischung (Eigene) wird nie geändert. Macht ein Update Ultra aufwendiger, sagt dir diese Seite das einmal: Läuft es zu langsam, ist Sehr hoch die leichtere Wahl.

## Beim ersten Start <!-- #on-the-first-start -->

Wenn wkbai zum ersten Mal startet, mit einer neuen Einstellungsdatei, wählt es eine Stufe für deine Grafikkarte und schreibt sie in die Einstellungsdatei (`graphicsPresetChosen` hält fest, welche und warum). Einstellungen, die du schon vorgenommen hast, ändert es nie. Die Regeln:

- **Integrierte Grafik** (im Prozessor): Niedrig; die starken (etwa Radeon 780M und 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max und Ultra): Mittel.
- **Eine Grafikkarte** nach ihrem eigenen Speicher: unter 3 GB Niedrig, unter 6 GB Mittel, unter 10 GB Hoch, darüber Sehr hoch. Eine Karte ohne Raytracing (eine ältere Generation) bekommt höchstens Hoch.
- **Ultra** nur für die GeForce RTX 5090 (die Desktop-Karte; ihre Laptop-Version bekommt Sehr hoch). Jede andere Karte beginnt höchstens mit Sehr hoch: Ultra wählst du selbst.
- Eine Karte, die wkbai nicht erkennt: Mittel.

Die Regeln sind eine erste Schätzung; der Benchmark unten misst deinen eigenen Computer.

## Benchmark <!-- #benchmark -->

Findet die höchste Stufe, die auf deinem Computer flüssig läuft. Starte ihn in den Optionen des Hauptmenüs (im Spiel ist die Schaltfläche ausgegraut): Er verlässt den Optionenbildschirm, macht Änderungen rückgängig, die du nicht mit OK gespeichert hast, und spielt eine kurze Szene ab: das Level *4 Peaks* des Originals, pausiert, während sich die Kamera einmal im Kreis dreht.

Er probiert die Stufen der Reihe nach ab Niedrig aus, jede ein paar Sekunden lang, und ein Fenster zeigt, welche gerade läuft und wie weit er ist (**Abbrechen** beendet ihn). Vor Sehr hoch und Ultra kann das Bild einige Sekunden stillstehen, während ihr fernes Land aufgebaut wird. Er hört bei der ersten Stufe auf, die das Ziel verfehlt: **60 Bilder pro Sekunde bei 95 % der Bilder**, in der Auflösung deines Fensters und mit ausgeschaltetem V-Sync, solange er läuft. Verfehlt es schon Niedrig, probiert er Original. Dann zeigt er die Bildzeit jeder Stufe und schlägt die höchste vor, die das Ziel geschafft hat:

- **Übernehmen** stellt die Grafikqualität auf diese Stufe und speichert sie.
- **Abbrechen** lässt deine Einstellungen genau, wie sie waren. Während der Benchmark läuft, wird nichts gespeichert; auch wenn du wkbai schließt oder die Szene verlässt, bleiben sie also erhalten.

Danach öffnen sich die Optionen wieder auf dieser Seite.

Details der Gebäudeschatten und anisotrope Filterung ändern sich erst mit der nächsten Karte, deshalb misst der Benchmark sie so, wie du sie eingestellt hast. Auch die Hochskalierung bleibt deine Sache: Ist sie an, wird jede Stufe damit gemessen, und vielleicht hält dann eine höhere.

Ein anderes Ziel kannst du in der [Einstellungsdatei](../config-file.md) festlegen: `"benchmarkTargetFps": 30` (20 bis 360) für 30 Bilder pro Sekunde oder 144 für einen schnellen Bildschirm.
