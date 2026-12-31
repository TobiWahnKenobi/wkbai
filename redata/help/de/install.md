---
title: wkbai installieren und starten
order: 2
translation-of: b524ee2ffbae
---

# wkbai installieren und starten <!-- #installing-and-starting-wkbai -->

wkbai ist eine neue Engine für *Warrior Kings: Battles*. Ein eigenes Spiel bringt es nicht mit: Karten, Modelle, Klänge und Regeln liest es aus deinem Exemplar des Spiels.

## Was du brauchst <!-- #what-you-need -->

- **Ein eigenes Exemplar von *Warrior Kings: Battles*.** wkbai braucht dessen Datei `data.bcp`. Den Ordner des Spiels verändert wkbai nie; es liest nur daraus.
- **64-Bit-Windows.** wkbai läuft vorerst nur unter Windows.
- **Eine Grafikkarte und einen Treiber für Direct3D 12 oder Vulkan.** Mit einem von beiden zeichnet wkbai (siehe [Renderer](options/system.md#renderer)).
- **Für Raytracing (nicht nötig):** eine Grafikkarte, die Strahlen aus ihren Shadern verfolgen kann. Ohne eine solche Karte benutzen die Raytracing-Einstellungen das gewöhnliche Verfahren ([Raytracing](options/graphics/index.md#ray-tracing)).

## Was im Paket ist <!-- #whats-in-the-package -->

wkbai kommt mit einem Installationsprogramm. Es fragt, wo dein Spiel liegt, und schlägt die Steam-Fassung vor, wenn es eine findet. Es installiert wkbai nur für deinen Windows-Benutzer, ohne Administratorrechte, normalerweise nach `%LOCALAPPDATA%\Programs\wkbai`; den Ordner des Spiels selbst lehnt es ab. Im Startmenü stehen danach **wkbai** und **wkbai-Hilfe** (diese Seiten in deinem Webbrowser).

wkbais Ordner enthält:

- `wkbai.exe`, das Programm, und die DLL-Dateien, die es braucht;
- den Ordner `redata`: die Menüs, die Skripte der Oberfläche, die Lua-KIs und diese Hilfe;
- `LICENSE`, `README.md`, `THIRD-PARTY-NOTICES.md`, den Ordner `licenses` und `SOURCE.txt`: die Lizenzen und wo du den Quellcode findest ([über wkbai](about.md)).

Hast du wkbai stattdessen als ZIP-Datei bekommen, entpacke sie in einen eigenen Ordner, in den du schreiben darfst, zum Beispiel in deinen Dokumenten, und starte wkbai von dort. So oder so: Lass alle diese Dateien zusammen.

## Der erste Start <!-- #the-first-start -->

Starte **wkbai** aus dem Startmenü oder `wkbai.exe` in seinem Ordner. Beim ersten Start macht wkbai Folgendes:

1. **Es sucht das Spiel.** Liegt in dem Ordner aus seinen Einstellungen keine `data.bcp`, sucht es die Steam-Installation von *Warrior Kings: Battles*, in Steams eigenem Ordner und in jedem Steam-Bibliotheksordner. Wird es fündig, merkt es sich den Ordner.
2. **Es stellt fest, welches Spiel es ist.** Ein Ordner mit dem Programm von *Battles* oder dessen `WKB_Plus.bcp` gilt als *Warrior Kings: Battles*.
3. **Es schreibt seine Einstellungsdatei** `wkconfig.json` in den Ordner, aus dem es gestartet wurde ([Einstellungen ohne Menü](options/config-file.md)).
4. **Es legt deinen eigenen Ordner an,** `%APPDATA%\wkbai`, für Spielstände, Aufzeichnungen, Kampagnen und Absturzberichte ([Dateien und Ordner](files.md)).
5. **Es spielt das Startvideo des Spiels ab**, falls es im Spielordner liegt, und zeigt dann das [Hauptmenü](ui/frontend/main.md). Esc, Leertaste, Eingabe oder ein Linksklick überspringt das Video.

### Die Sprache <!-- #the-language -->

Enthält dein wkbai mehr als eine Sprache, nimmt es bei einer neuen Installation die Sprache von Windows, sofern deren Übersetzung vollständig ist. Sonst erscheint vor dem Hauptmenü **Sprache wählen**: Klicke eine an. Sprachen mit dem Vermerk „Unvollständig: Teile sind auf Englisch“ werden noch übersetzt. Ändern kannst du die Sprache jederzeit unter [Optionen > System > Sprache](options/system.md#language).

### Grafik und Shader <!-- #graphics-and-shaders -->

Beim ersten Start wählt wkbai auch eine [Grafikqualität](options/graphics/quality.md#on-the-first-start) für deine Grafikkarte; der [Benchmark](options/graphics/quality.md#benchmark) in den Optionen findet die beste durch Messen.

Der erste Start und das erste Laden einer Karte dauern länger: wkbai bereitet seine Shader für deine Grafikkarte vor. Es behält sie, darum gehen spätere Starts viel schneller. Nach einem Treiber-Update bereitet es sie noch einmal vor.

Zusammen mit dem Spielfenster öffnet sich ein Textfenster. Es zeigt, was wkbai gerade tut (sein Protokoll). Lass es offen; wenn du es schließt, beendest du wkbai.

Stelle das Spiel danach in den [Optionen](options/index.md) so ein, wie du es magst, oder beginne gleich mit [deinem ersten Gefecht](getting-started.md).

## Wenn wkbai das Spiel nicht findet <!-- #when-wkbai-cant-find-the-game -->

Liegt das Spiel nicht in einem Steam-Ordner, meldet wkbai, dass es `data.bcp` nicht finden kann, und beendet sich. Sag ihm dann, wo das Spiel ist:

1. Beende wkbai.
2. Öffne `wkconfig.json` (in wkbais Ordner) mit einem Texteditor, zum Beispiel dem Windows-Editor.
3. Setze `gamePath` auf den Ordner des Spiels, also den mit `data.bcp`. Schreibe jeden umgekehrten Schrägstrich doppelt: `"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. Speichere die Datei und starte wkbai neu.

Du kannst auch `data.bcp` (mit dem Rest des Spielordners) in wkbais eigenen Ordner kopieren: `gamePath` zeigt von Haus aus auf wkbais Ordner selbst.

## wkbai aktualisieren <!-- #updating-wkbai -->

Zu jeder Version von wkbai gibt es zwei Installationsprogramme:

- **Das Update** (`…-update-x64.exe`) ist klein: Es lässt die Sounds weg, die du schon hast. Es findet dein installiertes wkbai selbst. Kann es dieses nicht aktualisieren, sagt es, warum, und ändert nichts.
- **Das vollständige** (`…-setup-x64.exe`) geht bei allen. Behalte den Ordner bei, den es vorschlägt.

Beende wkbai vorher. In beiden Fällen bleiben deine Einstellungen und der Ordner des Spiels, wie sie sind.

wkbai kann [nach neuen Versionen sehen](options/system.md#look-for-new-versions-once-a-day) und es dir im Hauptmenü sagen.

Hast du wkbai als ZIP-Datei, geht das Update nicht: Entpacke die neue Version über die alte oder in einen neuen Ordner. Deine Spielstände, Aufzeichnungen, Kampagnen und Armeen bleiben in deinem eigenen Ordner, und jede Version findet sie dort. Kopiere `wkconfig.json` mit, wenn du in einen neuen Ordner entpackst und deine Einstellungen behalten willst.

> wkbai: Zum Originalspiel gehört ein Startprogramm, „Game Starter.exe“. wkbai braucht es nicht: In seinem Hauptmenü findest du alle Optionen und die [Mod-Verwaltung](ui/frontend/mods.md).
