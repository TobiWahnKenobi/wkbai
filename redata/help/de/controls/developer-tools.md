---
title: Entwickler- und Cheat-Werkzeuge
order: 90
translation-of: dbccd16ab578
---

# Entwickler- und Cheat-Werkzeuge <!-- #developer-and-cheat-tools -->

Diese Fenster sind für Mod-Bauer, Tester und Neugierige. Sie zeigen den Zustand des ganzen Spiels und können ihn ändern. Darum sind sie **Cheat-Tasten** und funktionieren nur

- im **Einzelspieler**,
- nicht in einer Aufzeichnung,
- wenn der **Cheat-Modus** in den Gefechtseinstellungen an ist oder ein Level zum Bearbeiten geöffnet wurde.

Sonst tun die Tasten nichts. Die Fenster sind schlichte Werkzeugfenster: Du kannst sie verschieben und ihre Größe ändern. Wie der [Karteneditor](#map-editor) erscheinen sie in der [Sprache](help:option/language), die du gewählt hast, soweit es ihre Texte in ihr gibt. Die Namen aus den Dateien des Spiels (Objekte, Items, Befehle) bleiben so, wie sie dort stehen.

## Serverfenster (Strg+F1) <!-- #server-window-ctrlf1 -->

Tastenaktion [Serverfenster](keys.md#cheat-keys-cheat-mode-only). Das Spiel, wie der Server es kennt, also die Wahrheit, mit oder ohne Kriegsnebel:

- **Server-Nachrichten:** was der Server gemeldet hat.
- **Objektbaum (Server):** jedes Objekt des Spiels, nach Spielern geordnet.
- **Objekteigenschaften (Server):** das im Baum gewählte Objekt: seine Werte (Items), Verknüpfungen, Befehle und Aufgaben.
- **Weitere Fenster**, etwa die Felder der Karte.

Solange das Serverfenster offen ist, nimmt es den Bildschirm anstelle des Spiels ein. **Strg+F1** schließt es immer wieder. (F1 allein öffnet die Hilfe.)

## Debugger (F2) <!-- #debugger-f2 -->

Tastenaktion [Debugger](keys.md#cheat-keys-cheat-mode-only). Das Spiel, wie dein Bildschirm es sieht:

- **Client-Nachrichten**, **Objektbaum (Client)** und **Objekteigenschaften (Client)**, wie oben, aber mit dem, was dein Client weiß. Ein Linksklick auf das Schlachtfeld wählt das Objekt unter der Maus.
- **Kamera:** wo sie ist und wohin sie blickt.
- **Platzieren:** Wähle ein beliebiges Objekt der Spieldaten und setze es für einen beliebigen Spieler.
- **Diagnose** und **Befehle:** Ihre Reiter geben Befehle, erzeugen Einheiten und stellen Gebäude auf.
- **Client-Oberfläche: Fehlersuche:** gezeichnete Objekte, Bildrate und Bildzeiten, **Entwicklermodus** (alles auswählen, Platzhalter des Editors zeigen), Gelände an oder aus, Sonnenrichtung und Bump-Mapping.
- **Umgebungsklänge testen** (in „Client-Oberfläche: Fehlersuche“): Wähle **Kleiner Waldbrand**, **Großer Waldbrand (tosend)** oder **Blitzschlag** und klicke dann auf die Karte, um ihn dort auszulösen (ein Rechtsklick oder Esc beendet das Werkzeug; nur für den Host und nur mit Cheats); Donner vor der Kamera in 0,3, 1, 2,5 oder 6 km Entfernung, ohne Blitz; Tierlaute und Dorfgeräusche auf Wunsch (Möwe, Eule, Wolf, Specht, Ente, Schaf, Wellenbrechen, Feuerknistern, Holzhacken, Kirchenglocke); und **Gerade zu hören**, was die [Umgebung](../options/ambience.md) im Augenblick abspielt.

## Umgebungsfenster (F9) <!-- #environment-panel-f9 -->

Tastenaktion [Umgebungsfenster](keys.md#cheat-keys-cheat-mode-only). wkbais Tag und Nacht, Jahreszeiten und Wetter, wie sie gerade sind (Uhrzeit, Jahreszeit, Wetter, Temperatur, Wolken, Regen, Schnee, Nässe, Eis, Wasserstand, Mond), mit Reglern, um sie sofort zu ändern. Stellst du hier die Strenge einer Jahreszeit ein (zum Beispiel einen rauen Winter), gilt sie gleich für das laufende Jahr und nicht erst ab dem nächsten. **Nebelarten** schaltet die [Nebelarten](../mechanics/seasons-weather.md#the-kinds-of-fog) ein oder aus (bei eingeschalteten Jahreszeiten), und vier Regler darunter halten das Nebelwetter, den Morgennebel, den Seenebel und die Wolken an den Hügeln auf einer festen Stärke; ganz nach links geschoben, bestimmt wieder das Wetter. Bei eingeschalteten Jahreszeiten hält **Bedeckung** fest, wie viele Wolken es gibt, und **Wolkenbänke**, wie ungleichmäßig sie verteilt sind ([Bänke und Lücken](../options/graphics/sky-weather.md#clouds)): 0 % ein gleichmäßiger Himmel, 100 % die übliche Stärke, 200 % die größte. **Wolkenbasis** hält fest, wie hoch die tiefen Wolken hängen (100 bis 400 m), und **Wolkenwuchs**, wie hoch sie wachsen (25 % bis 200 % dessen, was bei ihrem Wetter üblich ist; Gewitterwolken behalten ihre eigene Höhe). **Nächstes Wetter** zeigt das Wetter, das auf dieses folgt (**Noch nicht gezogen**, solange es offen ist), und lässt es dich in einer Partie mit einem [Klima](../mechanics/climate.md) auswählen; **Schleier voraus** hält fest, wie viel von den hohen Wolken, die [vor dem Regen](../options/graphics/sky-weather.md#clouds) kommen, am Himmel steht. Wer einen Regler bewegt, hält seinen Wert für alle in der Partie fest, und er wird mit dem Spielstand gespeichert; die Schaltfläche daneben (**Zufällig**, **Nach Luft**, **Tageszeit** oder **Nach dem Wetter**) überlässt ihn wieder dem Wetter. Der Wind kann aus jeder der 16 Himmelsrichtungen kommen. Ganz unten stehen die [Gezeiten](../mechanics/tides.md): ihr jetziger Stand, ob das Wasser steigt oder fällt, wie nah die Springtide ist und wie viele Stunden es bis zum nächsten Hoch- und Niedrigwasser sind; **Gezeiten** schaltet sie ein oder aus, und **Tidenhub der offenen Küste** legt für diese Partie den Springtidenhub einer offenen Küste fest.

## Bildzeiten <!-- #frame-timings -->

**Strg+F12** (Tastenaktion [Bildzeiten](keys.md#windows-and-tools), auch ohne Cheats): wie lange Prozessor und Grafikkarte in den letzten Sekunden für jedes Bild gebraucht haben und welchen Anteil jeder Teil des Bildes daran hat. So findest du heraus, was eine große Karte ausbremst.

Die Zeile unter den Kurven sagt, wie die Zeiten der Grafikkarte eintreffen:

- **„GPU-Zeiten 2 Bilder im Rückstand“**: wie viel später als das Bild sie ankommen; ein paar Bilder sind normal. Kommen mehr als 60 Bilder lang keine, wird die Zeile orange: **„Seit ... Bildern keine neuen GPU-Zeiten“**.
- **„... von ... Bildern gemessen“**: wie viele Bilder die Zeiten der Karte haben.
- **„ausgelassen, GPU zu weit im Rückstand“**: Bilder ohne Zeiten, weil die Karte noch zu viele frühere Bilder fertigstellen musste.
- **„nicht lesbar“**: Bilder, deren Zeiten die Karte nicht zurückgegeben hat.
- **„Durchgänge über der Grenze“**: Teile eines Bildes, für die es keine Kartenzeit gibt, weil das Bild zu viele davon hat oder diesen Teil sehr oft zeichnet. Ein Teil, der nie eine bekam, zeigt „-“ in der Tabelle.

Die letzten drei erscheinen nur, wenn es welche gibt.

## Karteneditor <!-- #map-editor -->

**F8** (Tastenaktion [Karteneditor](keys.md#windows-and-tools)) öffnet den Karteneditor über dem laufenden Level, im Einzelspieler und in einem Level, das zum Bearbeiten geöffnet wurde (Hauptmenü, Editoren, Karteneditor). Siehe [der Karteneditor](help:ui/editor).

## Agentensteuerung <!-- #agent-control -->

wkbai kann ein Programm (einen „Agenten“, etwa einen KI-Assistenten) über den Bildschirm spielen lassen, wenn du das unter **Optionen > Agentensteuerung** einschaltest. Solange sie an ist:

- hat der Bildschirm des Agenten ein Banner und einen Rahmen, und jeder Spieler sieht oben „[AGENT] Agentensteuerung aktiv für:“ mit den Namen;
- holt **Strg+Alt+F12** (Tastenaktion [Agentensteuerung: selbst übernehmen](keys.md#game)) Maus und Tastatur vom Agenten zurück; noch ein Druck gibt sie ihm wieder.

Siehe [Agentensteuerung](help:option/agentControl).

