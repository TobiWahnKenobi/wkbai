---
title: Kantenglättung
order: 80
translation-of: 1a9266bccc36
---

# Kantenglättung <!-- #anti-aliasing -->

Glatte Kanten, Zeichnen in niedrigerer Auflösung mit anschließendem Vergrößern für mehr Tempo, Schärfen und die Schärfe von Texturen, die du in flachem Winkel siehst.

![Grafik > Kantenglättung](shot:options-quality)

## Kantenglättung <!-- #anti-aliasing -->

Wie gezackte Kanten geglättet werden:

- **Aus:** keine Glättung; Kanten und dünne Linien flimmern, wenn sich die Kamera bewegt.
- **FXAA** (Standard): ein schneller Durchgang, der die Kanten im fertigen Bild weicher macht.
- **TAA:** Die Kamera verschiebt sich in jedem Bild um den Bruchteil eines Pixels, und die Bilder werden überblendet; glattere Kanten ohne Flimmern, etwas weicher (das gleicht „Schärfen“ aus).
- **AMD FSR 3.1:** AMDs zeitliche Kantenglättung in voller Auflösung, die auch verfolgt, wie sich Dinge bewegen: die saubersten Kanten und das geringste Verwischen.

Ausgegraut, solange die Hochskalierung mit dem Upscaler FSR 3.1 oder FSR 4 läuft, der die Kanten selbst glättet. **Kosten:** FXAA und TAA fast nichts; FSR 3.1 in voller Auflösung etwa 0,5 ms.

## Hochskalierung (AMD FSR) <!-- #upscaling-amd-fsr -->

Zeichnet die 3D-Szene in niedrigerer Auflösung und vergrößert sie auf das Fenster; so wird jedes Bild schneller fertig. Die Oberfläche bleibt scharf, in der Auflösung des Fensters.

- **Aus** (Standard): die Auflösung des Fensters.
- **Ultra-Qualität:** 77 % der Breite und Höhe.
- **Qualität:** 67 %.
- **Ausgewogen:** 59 %.
- **Leistung:** 50 %.

**Kosten:** Sie spart stattdessen Zeit. In einer Messung brauchte FSR 3.1 bei Qualität 2,2 ms pro Bild gegenüber 2,6 ms mit TAA in voller Auflösung, bei Leistung 2,1 ms. Am meisten bringt es bei einer langsamen Grafikkarte oder einem großen Fenster.

## Upscaler <!-- #upscaler -->

Mit Hochskalierung: welches AMD FSR das Vergrößern übernimmt.

- **FSR 1:** vergrößert das fertige, geglättete Bild; schnell, etwas weicher.
- **FSR 3.1** (Standard): glättet Kanten und vergrößert in einem Schritt und nutzt dazu die vorigen Bilder; schärfer und ruhiger. Es tritt an die Stelle der Einstellung „Kantenglättung“.
- **FSR 4.1** (mit seiner Version angezeigt, etwa *FSR 4.1.2*): AMDs Upscaler, der aus Bildern gelernt hat; die feinsten Details und die ruhigsten Kanten, auch in Bewegung. Steht erst in der Liste, wenn du [die FSR-4-Dateien von AMD hinzugefügt](#amd-fsr-4) hast und deine Grafikkarte es ausführen kann. Wie FSR 3.1 tritt es an die Stelle der Einstellung „Kantenglättung“.

**Kosten** des Upscalers selbst, gemessen auf einer Radeon RX 6900 XT beim Vergrößern von 1280 × 720 auf 1920 × 1080 (Qualität): FSR 3.1 etwa 0,5 ms pro Bild, FSR 4.1 etwa 1,9 ms mit Direct3D 12 und etwa 5 ms mit Vulkan.

## AMD FSR 4 <!-- #amd-fsr-4 -->

FSR 4 läuft nur über AMDs eigene signierte Dateien. AMD gibt sie unter einer anderen Lizenz heraus als wkbai seine, deshalb kann wkbai sie nicht mitliefern. Du fügst sie selbst hinzu:

1. Lade das FSR SDK von AMD, Version 2.4.0 oder neuer, von [seiner Download-Seite](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases) herunter.
2. Kopiere aus seinem Ordner `Kits\FidelityFX\signedbin` diese vier Dateien nach `plugins\fsr4` im Ordner von wkbai, neben `wkbai_fsr4.dll`:
   - `amd_fidelityfx_loader_dx12.dll` und `amd_fidelityfx_upscaler_dx12.dll` (für Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` und `amd_fidelityfx_upscaler_vk.dll` (für [Vulkan](../system.md#renderer))
3. Starte wkbai, stelle eine Stufe der **Hochskalierung** ein und wähle **FSR 4.1** als **Upscaler**.

**Was es braucht:**

- **Radeon RX 9000** (RDNA 4): führt AMDs volles Modell aus.
- **Radeon RX 7000** (RDNA 3): ein leichteres Modell desselben Upscalers.
- **Radeon RX 6000** (RDNA 2): dasselbe leichtere Modell, aber nur mit **AMD Software: Adrenalin Edition 26.10.1** (Oktober 2026) oder neuer.
- **Vulkan** und Ryzen-Prozessoren mit Radeon-Grafik brauchen ebenfalls Adrenalin 26.10.1 oder neuer.
- Windows 10 oder 11.

Auf jeder anderen Grafikkarte bieten AMDs Dateien nur FSR 3.1 an; FSR 4.1 erscheint dann nicht, und es bleibt bei wkbais eigenem FSR 3.1.

**Wenn FSR 4.1 nicht erscheint:** Eine Datei fehlt oder ist nicht von AMD signiert, der Treiber ist zu alt oder die Karte kann es nicht ausführen. wkbai bleibt dann bei FSR 3.1, und wenn FSR 4 während einer Partie aussetzt, wechselt es von selbst zu FSR 3.1. Willst du den Grund wissen, starte `wkbai.exe` aus einer Eingabeaufforderung: Die Ausgabe sagt, was das FSR-4-Plugin gefunden hat.

## Schärfen <!-- #sharpening -->

Mit Hochskalierung oder mit „Kantenglättung“ auf TAA oder FSR 3.1: wie stark das Bild danach geschärft wird, 0 (weich) bis 1 (am schärfsten). Standard 0,8.

## Anisotrope Filterung <!-- #anisotropic-filtering -->

Hält die Texturen des Bodens, des Wassers und der Modelle scharf, wo du sie in flachem Winkel siehst, etwa auf fernem Boden: **Aus**, **2x**, **4x**, **8x** oder **16x** (Standard). Gilt nach einem Neustart (oder ab der nächsten Karte). **Kosten:** auf heutigen Grafikkarten sehr gering.

> wkbai: Das Original hat weder Kantenglättung noch Hochskalierung; beides gibt es nur in wkbai. AMD FidelityFX Super Resolution (FSR) ist eine Technik von AMD; FSR 1 und 3.1 werden unter ihrer Open-Source-Lizenz genutzt. Das FSR-4-Plugin von wkbai ist eigener Code von wkbai unter der MIT-Lizenz; die FSR-4-Dateien von AMD gehören AMD und sind nicht Teil von wkbai.
