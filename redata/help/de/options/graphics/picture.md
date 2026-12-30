---
title: Bild
order: 70
translation-of: e0ecfa935d24
---

# Bild <!-- #picture -->

Die Farben der 3D-Szene, wie an einem Fernseher. Die Oberfläche (Menüs, Leisten, Text) verändern sie nicht. **Kosten:** keine, bis auf die geringen des HDR-Looks.

![Grafik > Bild](shot:options-picture)

## Belichtung <!-- #exposure -->

Wie viel Licht das Bild aufnimmt, wie bei einer Kamera: 0,25 bis 4, Standard 1. Werte unter 1 machen die Szene dunkler, Werte über 1 heller.

## Helligkeit <!-- #brightness -->

Hebt oder senkt alle Farben um denselben Betrag: -0,5 bis 0,5, Standard 0.

## Kontrast <!-- #contrast -->

Spreizt die Farben vom mittleren Grau weg oder zieht sie zusammen: 0,25 bis 2, Standard 1.

## Sättigung <!-- #saturation -->

Wie kräftig die Farben sind: 0 (schwarz-weiß) bis 2 (doppelt so kräftig), Standard 1.

## HDR-Look <!-- #hdr-look -->

An (Standard): Tagsüber bekommt das Bild etwas mehr Kontrast („Filmischer Kontrast“) und Farbe („Lebendigkeit“), und seine Helligkeit richtet sich danach, wohin du schaust („Augenanpassung“). Nachts ändert er nichts. Aus: nichts von den dreien, egal wie sie selbst eingestellt sind. **Kosten:** sehr gering.

Ob an oder aus: Kräftige Farben behalten nahe am Weiß ihren Ton, statt auszubleichen, und die hellsten Stellen gehen weich in Weiß über.

## Lebendigkeit <!-- #vibrance -->

Mit HDR-Look: verstärkt schwache Farben mehr als kräftige, 0 bis 1, Standard 0,35.

## Filmischer Kontrast <!-- #filmic-contrast -->

Mit HDR-Look: der Kontrast des Bildes bei hellem Tageslicht, 0 (keiner) bis 2, Standard 1. Unter Wolken und im Regen ist er geringer, nachts ganz weg, damit dunkle Szenen nicht im Schwarz versinken; ist ein großer Teil des Bildes fast weiß (ein bewölkter Himmel, die Sonne), lässt er ebenfalls nach.

## Augenanpassung <!-- #eye-adaptation -->

Mit HDR-Look (anfangs an): Wie beim Auge wird das Bild etwas heller, wenn du auf etwas Dunkles schaust (einen Wald), und dunkler, wenn du auf etwas Helles schaust, über ein bis zwei Sekunden und nur tagsüber. Sie hält sich zurück, wenn ein großer Teil des Bildes fast weiß ist, damit der Himmel nicht ausbrennt.

## Farbtemperatur und Farbton <!-- #colour-temperature-and-tint -->

Der Weißabgleich, wie an einer Kamera; die Helligkeit des Bildes bleibt gleich. **Farbtemperatur (kühl – warm):** -1 blauer bis 1 wärmer (mehr Rot und Gelb), Standard 0. **Farbton (grün – magenta):** -1 grüner bis 1 mehr Magenta, Standard 0.

## Schatten, Mitteltöne und Lichter <!-- #shadows-midtones-and-highlights -->

Jeweils -1 bis 1, Standard 0. **Schatten:** Über 0 werden die dunkelsten Stellen aufgehellt, unter 0 vertieft. **Mitteltöne:** die Mitte des Bildes heller oder dunkler, Schwarz und Weiß bleiben. **Lichter:** die hellsten Stellen heller oder dunkler.

## Vignette <!-- #vignette -->

Dunklere Bildecken, wie durch ein altes Objektiv: 0 (keine, Standard) bis 1.

## Filmkorn <!-- #film-grain -->

Ein feines Korn, das über das Bild läuft, am stärksten in den mittleren Tönen, wie auf Film: 0 (keines, Standard) bis 1.

## Lichtstrahlen <!-- #light-shafts -->

Wie hell die Sonnenstrahlen zwischen den Wolkenschatten sind, wenn [Wolken](sky-weather.md#clouds) auf Lichtstrahlen oder Volumetrisch steht: 0 (keine) bis 4, Standard 1.

## Bild zurücksetzen <!-- #reset-picture -->

Setzt die Feineinstellung des Bildes auf den Standard zurück: Belichtung, Helligkeit, Kontrast, Sättigung, Lebendigkeit, Filmischer Kontrast, Farbtemperatur und Farbton, Schatten, Mitteltöne und Lichter, Vignette, Filmkorn und Lichtstrahlen sowie [Bloom-Schwelle und Bloom-Stärke](effects.md#bloom-threshold). Die Schalter (HDR-Look, Augenanpassung, HDR-Ausgabe) bleiben, wie sie sind; die Schaltfläche [Standard](../index.md#default) der Seite setzt auch sie zurück. Abbrechen macht es rückgängig wie jede Änderung.

## HDR-Ausgabe (HDR10) <!-- #hdr-output-hdr10 -->

Aus (Standard). An: Das Bild geht als HDR10 an den Bildschirm, und die Sonne auf dem Wasser, Feuer und die hellsten Stellen des Himmels leuchten heller als das Weiß der Oberfläche, bis zur Spitze des Bildschirms. Das braucht den [Renderer Direct3D 12](../system.md#renderer) und einen Bildschirm, den Windows in HDR betreibt (in den Anzeigeeinstellungen von Windows: **HDR verwenden**); sonst bleibt sie aus, und das [Protokoll](../../troubleshooting.md#the-log) nennt den Grund. Gilt nach einem Neustart.

## HDR-Papierweiß und HDR-Spitze <!-- #hdr-paper-white-and-hdr-peak -->

Mit HDR-Ausgabe. **HDR-Papierweiß (Nits):** wie hell Weiß ist, das der Oberfläche und das gewöhnliche Weiß der Szene: 80 bis 500, Standard 200. Erhöhe es in einem hellen Zimmer. **HDR-Spitze (Nits, 0: Bildschirm):** wie hell die hellsten Stellen höchstens werden, bis 4000; 0 (Standard) nimmt die Spitze, die der Bildschirm meldet, oder 1000, wenn er keine meldet.

> wkbai: Das Original hat keine Bildregler; diese gibt es nur in wkbai. Auch ohne HDR-Look sind sehr helle Stellen weicher als im Original, das sie bei Weiß abschneidet.
