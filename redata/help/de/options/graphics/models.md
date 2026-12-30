---
title: Modelle
order: 60
translation-of: 76b73a577845
---

# Modelle <!-- #models -->

Wie Gebäude, Einheiten, Bäume und Gegenstände beleuchtet werden.

![Grafik > Modelle](shot:options-models)

## Glanzlichter auf Modellen <!-- #model-highlights -->

Standardmäßig aus. An: Modelle werden Punkt für Punkt beleuchtet statt wie im Original nur an den Ecken, und die Sonne setzt Glanzlichter auf glänzende Teile: Metall, nassen Stein, Glas. Modelle und Texturen, die eigene Oberflächenkarten mitbringen (etwa HD-Mods), zeigen nur damit alle ihre Details. **Kosten:** einige Texturzugriffe mehr pro Pixel eines Modells; gering.

## Spiegelungen auf Gebäuden und Einheiten <!-- #reflections-on-buildings-and-units -->

Mit „Glanzlichter auf Modellen“: was glänzende Flächen spiegeln.

- **Niedrig** (Standard): den Himmel und den Boden.
- **Hoch (Screen-Space):** auch das, was um sie herum auf dem Bildschirm zu sehen ist.
- **Ultra (+ Raytracing):** Screen-Space wie bei Hoch und durch Strahlenverfolgung auch das, was außerhalb des Bildschirms liegt. Braucht eine Grafikkarte mit Raytracing; ohne sieht es aus wie Hoch.

**Kosten:** gering bei Niedrig; Hoch und Ultra brauchen einen Durchgang über den Bildschirm, Ultra zusätzlich Strahlen.

## Oberflächendetails der Modelle <!-- #model-surface-detail -->

Mit „Glanzlichter auf Modellen“: wie stark bei Texturen ohne eigene Oberflächenkarte die hellen und dunklen Stellen als kleine Unebenheiten erscheinen: 0 (flach) bis 8, Standard 2.

## Parallax Occlusion Mapping (Modelle) <!-- #parallax-occlusion-mapping-models -->

Mit „Glanzlichter auf Modellen“: gibt den Texturen der HD-Modelle echtes Relief, etwa den Fugen zwischen Ziegeln und der Maserung von Brettern, mit eigenen kleinen Schatten. Es braucht Texturen mit Höhenkarten, wie die HD-Modelle sie haben ([Materialkarten](../../mechanics/mods.md)).

- **Aus**.
- **Niedrig:** weniger Schritte pro Strahl.
- **Hoch** (Standard): das Aussehen der Modelle, bevor es diese Einstellung gab.

**Kosten:** gering: etwa 0,05 ms bei Hoch mit mehreren HD-Gebäuden im Blick.

## Parallaxentiefe (Modelle) <!-- #parallax-depth-models -->

Mit „Parallax Occlusion Mapping (Modelle)“: wie tief das Relief ist, das 0- bis 4-Fache seiner echten Tiefe (Standard 1, bis zu 6 cm; mit 4 werden daraus 24 cm). Beim üblichen Zoom des Spiels verschiebt die echte Tiefe die Oberfläche um weniger als ein Pixel, also siehst du vor allem die Schatten des Reliefs; erhöhe den Wert, um mehr davon zu sehen. **Kosten:** keine.

## Umgebungslicht der Modelle <!-- #model-ambient-light -->

Das Licht, das die Modelle von allen Seiten erreicht, 0 bis 1. Standard 0,38, wie im Original. Höhere Werte hellen die Schattenseiten auf.

## Sonnenlicht der Modelle <!-- #model-sunlight -->

Wie stark die Sonne die Modelle beleuchtet, 0 bis 1,5. Standard 0,78, wie im Original.

> wkbai: Das Original beleuchtet Modelle an ihren Ecken, mit den beiden Werten „Umgebungslicht der Modelle“ und „Sonnenlicht der Modelle“. Glanzlichter, Spiegelungen und Oberflächendetails gibt es nur in wkbai.
