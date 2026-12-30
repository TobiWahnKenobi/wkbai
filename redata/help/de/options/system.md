---
title: System
order: 50
translation-of: d8e0cf03733d
---

# System <!-- #system -->

Die Sprache, das Fenster, die Grafikschnittstelle und die Größe der Oberfläche.

![Die Seite „System“](shot:options-system)

## Renderer <!-- #renderer -->

Die Grafikschnittstelle, mit der wkbai zeichnet: **Direct3D 12** (Standard) oder **Vulkan**. Beide sehen gleich aus; probiere die andere, wenn eine mit deinem Grafiktreiber Ärger macht. Gilt nach einem Neustart.

## Sprache <!-- #language -->

Die Sprache der Menüs, Fenster und Meldungen von wkbai, jede in ihrem eigenen Namen geschrieben. Ein Klick wählt die nächste, und du siehst sie sofort. Hier stehen nur die Sprachen, die dein wkbai mitbringt.

- **Die Texte des Originalspiels** (Namen, Tooltips, Meldungen) werden ebenfalls übersetzt, wenn deine Kopie des Spiels englisch ist. Die Texte einer Kopie in einer anderen Sprache und die von Mods bleiben, wie sie sind.
- **Die [Zeitleiste](../ui/hud/chronicle.md#timeline)**, ihr Export, die Ansagen, das Ereignisprotokoll der Aufzeichnung, die Namen der KI-Generäle und die [Namen, das Alter und die Zahl der besiegten Gegner](../mechanics/unit-history.md) der Einheiten richten sich auch nach der Sprache.
- **„Unvollständig: Teile sind auf Englisch“:** Einige Texte sind noch nicht übersetzt und erscheinen auf Englisch.
- **„Maschinell übersetzt“:** Einige der Übersetzungen hat noch niemand geprüft. Wie du helfen kannst, steht in der Datei `redata\lang\TRANSLATING.md` im Ordner von wkbai.
- **Im Mehrspielermodus** hat jeder Spieler seine eigene Sprache. Was Spieler im Chat schreiben, bleibt so, wie sie es geschrieben haben.

Bei einer neuen Installation [wählt wkbai die Sprache selbst oder fragt nach](../install.md#the-language). Danach ändert sie sich nur, wenn du sie änderst, nicht durch ein Update. Einstellungen aus einem früheren wkbai, das noch keine Sprachen hatte, bleiben auf Englisch, bis du eine andere Sprache wählst.

Diese Hilfe hat ihre eigene Auswahl, die [Sprache der Hilfe](../using-help.md#the-help-window).

## Anzeigemodus <!-- #display-mode -->

- **Fenster** (Standard): ein Fenster, das du verschieben und in der Größe ändern kannst.
- **Randloses Vollbild:** ein Fenster ohne Rahmen, so groß wie der Desktop; der Wechsel zu anderen Programmen geht schnell.
- **Vollbild:** Der Bildschirm gehört ganz dem Spiel, in der Auflösung des Desktops.

Gilt sofort.

## V-Sync <!-- #v-sync -->

An (Standard): Jedes Bild wartet auf den Bildschirm; so zerreißt das Bild nie, und das Spiel läuft höchstens mit der Bildwiederholrate des Bildschirms. Aus: Die Bilder gehen hinaus, sobald sie fertig sind. Das ist nützlich, um das Tempo zu messen, aber das Bild kann zerreißen.

## Bildratenbegrenzung <!-- #frame-rate-limit -->

**Aus** (Standard): Das Spiel zeichnet so viele Bilder pro Sekunde, wie V-Sync und dein Computer zulassen. **30** bis **240**: höchstens so viele. Eine niedrigere Grenze hält die Grafikkarte kühler und leiser und spart Strom, zum Beispiel auf einem Laptop. Ist auch V-Sync an, gilt der niedrigere der beiden Werte. Gilt sofort.

`"fpsLimit"` in wkconfig.json nimmt jeden Wert von 10 bis 1000 und 0 für aus. Der Benchmark in den Optionen läuft ohne die Begrenzung.

## FPS anzeigen <!-- #show-fps -->

Standardmäßig aus. An: Die Bilder pro Sekunde und die Bildzeiten stehen in der linken oberen Ecke.

## Volle Bildschirmauflösung (hohe DPI) <!-- #full-display-resolution-high-dpi -->

Standardmäßig aus. Auf einem Bildschirm, den Windows vergrößert darstellt (125 %, 150 % und so weiter):

- **Aus:** Windows streckt das Fenster von wkbai; das Spiel zeichnet also in der niedrigeren Auflösung und sieht weicher aus.
- **An:** Das Spiel zeichnet in der echten Auflösung des Bildschirms, und stattdessen wird die Oberfläche vergrößert (siehe „Größe der Oberfläche“).

Gilt nach einem Neustart.

## Größe der Oberfläche <!-- #interface-size -->

Wie groß die Oberfläche im Spiel (Leisten, Schaltflächen, Text) gezeichnet wird: **Automatisch** (Standard) oder **100 %** bis **200 %**. Automatisch ist die Vergrößerung des Bildschirms, wenn „Volle Bildschirmauflösung“ an ist, sonst 100 %. Die Menüs richten sich immer nach der Höhe des Fensters. Gilt nach einem Neustart.

## Einmal am Tag nach neuen Versionen sehen <!-- #look-for-new-versions-once-a-day -->

Aus, bis du Ja sagst: wkbai fragt einmal vor dem Hauptmenü. An: Einmal am Tag, wenn das Hauptmenü erscheint, liest wkbai eine kleine Datei von GitHub, die die neueste Version nennt. Ist deine älter, [steht das im Hauptmenü](../ui/frontend/main.md#new-versions).

- **Es wird nichts heruntergeladen oder installiert.** Die neue Version holst du dir selbst von ihrer Seite.
- **Was GitHub sieht:** die IP-Adresse deines Computers und den Namen „wkbai“, sonst nichts über dich.
- **Ohne Verbindung** passiert nichts, und wkbai versucht es beim nächsten Start wieder.
- **Grau:** Dein wkbai kam ohne diese Funktion, zum Beispiel von Nexus Mods, dessen Regeln sie nicht ohne Weiteres erlauben. Dann fragt es nie und sieht nie nach.

> wkbai: Alle diese Einstellungen gibt es nur in wkbai.
