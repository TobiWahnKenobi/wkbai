---
title: Fehlerbehebung
order: 910
translation-of: 1d550d0ce6fb
---

# Fehlerbehebung <!-- #troubleshooting -->

Was du tun kannst, wenn wkbai nicht startet, falsch aussieht, langsam läuft oder abstürzt.

## wkbai startet nicht <!-- #wkbai-doesnt-start -->

- **„Could not find the file data.bcp“ (Datei nicht gefunden):** wkbai weiß nicht, wo das Spiel ist. Trage `gamePath` in `wkconfig.json` ein ([wkbai installieren](install.md#when-wkbai-cant-find-the-game)).
- **„Die Einstellungsdatei wkconfig.json ist nicht lesbar“:** In der Einstellungsdatei steckt ein Fehler, oft ein fehlendes Komma, Anführungszeichen oder eine fehlende Klammer, nachdem du sie bearbeitet hast. Die Meldung sagt, wo. Verbessere die Stelle oder lösche `wkconfig.json`: wkbai startet dann mit den Standardeinstellungen und schreibt eine neue Datei. Dabei verlierst du deine Einstellungen und Tasten, und wkbai sucht das Spiel neu.
- **Es schließt sich sofort ohne Meldung:** Sieh dir das [Protokoll](#the-log) im Textfenster an und suche in `wkconfig.json` nach Fehlern, wie oben beschrieben.
- **Es startet auf der falschen Grafikkarte** oder gar nicht mehr, seit du den [Renderer](options/system.md#renderer) geändert hast: Öffne `wkconfig.json` und lege mit `"diligentBackend": "d3d12"` (oder `"vulkan"`) den Renderer und mit `adapterIndex` die Karte fest ([Einstellungen ohne Menü](options/config-file.md#adapterindex)).

## Grafikprobleme <!-- #graphics-problems -->

- **„Grafikkarte ausgefallen“:** Die Grafikkarte hat aufgehört zu arbeiten (der Treiber wurde zurückgesetzt oder die Karte hängt), und wkbai kann nicht weiterzeichnen. Es sagt dir das und beendet sich, statt abzustürzen. Das Protokoll nennt den Grund, den Windows angegeben hat. Passiert es wieder, stelle die Grafik niedriger ein oder aktualisiere den Grafiktreiber. (Direct3D 12.)
- **Ärger mit einem Renderer** (schwarze Flächen, Flackern, ein Absturz beim Laden einer Karte): Wechsle unter [Optionen > System](options/system.md#renderer) zwischen Direct3D 12 und Vulkan und starte neu. Aktualisiere auch deinen Grafiktreiber.
- **Schwarzer oder falscher Boden:** Vielleicht hält wkbai das Spiel für das ursprüngliche *Warrior Kings*. Setze `"gameVersion": 2` in `wkconfig.json` ([gameVersion](options/config-file.md#gameversion)).
- **Ein unscharfes Bild auf einem hochauflösenden Bildschirm:** Schalte [Volle Bildschirmauflösung (hohe DPI)](options/system.md#full-display-resolution-high-dpi) ein und stelle die [Größe der Oberfläche](options/system.md#interface-size) nach, falls die Oberfläche dann zu klein ist.
- **Zerrissene Bilder:** Schalte [V-Sync](options/system.md#v-sync) ein.
- **Etwas sieht anders aus als im Original:** Mit [enhancedGraphics](options/config-file.md#enhancedgraphics) auf `false` zeichnet wkbai das Spiel wie das Original, ohne eigene Effekte.

## Das Spiel läuft langsam <!-- #the-game-runs-slowly -->

- Schalte [FPS anzeigen](options/system.md#show-fps) ein, um die Bildrate zu sehen.
- Stelle zuerst die teuersten Grafikeinstellungen herunter: [Auf einem langsameren Computer](options/graphics/index.md#on-a-slower-computer) nennt sie der Reihe nach. Die [Hochskalierung](options/graphics/anti-aliasing.md#upscaling-amd-fsr) bringt am meisten und kostet am wenigsten.
- **Der erste Start und das erste Laden einer Karte sind langsam:** wkbai bereitet seine Shader einmal für deine Grafikkarte vor, und noch einmal nach einem Treiber-Update oder einer neuen Version von wkbai; mit Wasser auf Ultra kann das mehrere Minuten dauern. Spätere Starts gehen viel schneller.
- **Eine Karte lädt lange:** [Karte erweitern](options/graphics/terrain-grass.md#extend-map) baut das Land jenseits des Kartenrands, auf Ultra bis zu etwa 12 Sekunden lang. Mit [Fernes Land auf der Festplatte behalten](options/graphics/terrain-grass.md#keep-the-far-land-on-disk) lädt dieselbe Karte beim nächsten Mal schneller.
- **Das Spiel selbst läuft langsam** (Einheiten bewegen sich träge, die Tempoanzeige nennt weniger als das gewählte Tempo): Der Computer kommt mit der Simulation nicht hinterher. Das ist selbst mit acht Spielern selten; weniger KI-Generäle helfen.

## Wenn wkbai abstürzt <!-- #when-wkbai-crashes -->

wkbai schreibt einen Absturzbericht und sagt dir, wo er liegt: eine Datei `crash-<date>-<time>.dmp` im Ordner `crashes` deines eigenen Ordners, `%APPDATA%\wkbai\crashes` ([Dateien und Ordner](files.md#your-own-folder)).

So meldest du einen Absturz:

1. Schreib auf, was du gerade getan hast: die Karte, den Bildschirm, den letzten Befehl.
2. Hänge die `.dmp`-Datei und das [Protokoll](#the-log) an.
3. Schicke beides an das wkbai-Projekt; `SOURCE.txt` neben `wkbai.exe` sagt, wo du es findest.

Der Bericht enthält den Zustand des Programms beim Absturz, für den Debugger eines Programmierers. Spieldateien enthält er nicht.

## Das Protokoll <!-- #the-log -->

Das Textfenster, das sich mit wkbai öffnet, zeigt sein Protokoll: was es lädt, welchen Spielordner und welche Mods es benutzt, die Meldungen der Spielvermittlung und Fehler. Schließt du dieses Fenster, beendest du wkbai.

Willst du das ganze Protokoll in einer Datei behalten, starte wkbai in seinem Ordner von der Eingabeaufforderung aus:

```
wkbai.exe > wkbai-log.txt
```

Das Protokoll landet dann in `wkbai-log.txt` statt im Fenster, bis hin zu einem Absturz.

## Andere Probleme <!-- #other-problems -->

- **Ein Mod macht Ärger:** Schalte ihn auf dem [Bildschirm „Mods“](ui/frontend/mods.md) aus oder kehre zur **Originalreihenfolge** zurück.
- **Tasten tun nicht, was sie sollen:** [Alle zurücksetzen](options/controls/keyboard.md#reset-all-to-defaults) auf der Seite „Tastatur“.
- **Du kannst während einer Szene in der Kampagne nicht klicken oder die Kamera bewegen:** Das Level hat die Oberfläche für seine Szene gesperrt ([wenn die Oberfläche gesperrt ist](ui/hud/index.md#when-the-interface-is-locked)). Die Schaltfläche in ihrem Fenster gibt sie wieder frei; Esc öffnet weiterhin das Menü.
- **Gäste können deinem Spiel nicht beitreten:** Ein eröffnetes Spiel benutzt den Netzwerkport 1234, UDP ([hostPort](options/config-file.md#hostport)). Deine Firewall muss wkbai durchlassen. Über das Internet ohne Vermittlungsdienst muss der Port deinen Computer erreichen; dafür musst du ihn vielleicht in deinem Router weiterleiten. Siehe [Mehrspieler](ui/frontend/multiplayer/index.md) und die Optionen unter [Online](options/online.md).
- **Ein Gast verschwindet aus der Lobby:** Der Host sieht nur, dass die Verbindung des Gastes endet. Warum, steht im [Protokoll](#the-log) auf dem Computer des Gastes, in einer Zeile, die mit `Lobby: left it:` beginnt (die Schaltfläche „Zurück“, die Karte des Hosts nicht heruntergeladen, abgewiesen).
- **Die Hilfe zeigt Rahmen statt Bilder:** Sie sind auf deinem Computer noch nicht aufgenommen worden ([die Hilfe benutzen](using-help.md#the-help-window)).
