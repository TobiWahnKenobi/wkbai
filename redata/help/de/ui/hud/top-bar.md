---
title: Obere Leiste
order: 20
translation-of: 3c82bc8ee07b
---

# Obere Leiste <!-- #top-bar -->

![Die obere Leiste: sieben Schaltflächen links, die Rohstoffe rechts](shot:hud-top-bar)

Die Leiste am oberen Rand hat zwei Hälften. Am linken Ende sitzen die **Schaltflächen**, am rechten die **Rohstoffe**, und auf einem breiten Bildschirm füllt ein Band aus keltischem Flechtwerk den Raum dazwischen.

## Statistik und Zeitleiste <!-- #statistics-and-timeline -->

Zwei eigene Schaltflächen von wkbai sitzen links von den fünf, wo vorher das Flechtwerk war: Die Schiene der fünf beginnt weiter links und trägt auch sie.

- **Statistik** (ein Balkendiagramm) öffnet das [Statistikfenster](chronicle.md#statistics), wie **F6**;
- **Zeitleiste** (eine Sanduhr) öffnet die [Zeitleiste](chronicle.md#timeline), wie **F7**.

Eine Schaltfläche leuchtet unter der Maus auf und **leuchtet** weiter, solange ihr Fenster offen ist. Klicke noch einmal darauf (oder drücke die Taste), um das Fenster zu schließen. Der Tooltip nennt die Taste, so wie sie in der [Tastenbelegung](help:controls/keys/rebind) eingestellt ist.

> wkbai: Im Original gab es während des Spiels weder Statistik noch Zeitleiste; dort war nur Flechtwerk.

## Die fünf Schaltflächen <!-- #the-five-buttons -->

Die fünf kleinen Schaltflächen des Originals, von links nach rechts. Eine Schaltfläche ist **grau**, wenn sie nicht verfügbar ist; ein Klick auf eine graue bewirkt nichts (er geht auch nicht auf das Schlachtfeld durch). Eine Schaltfläche **blinkt**, wenn es in ihrem Fenster etwas Neues gibt, bis du es öffnest. Jeder Tooltip sagt, was die Schaltfläche bewirkt oder warum sie grau ist.

### Einstellungen <!-- #settings -->

Öffnet das Spielmenü, wie **Esc**: zurück zum Spiel, speichern, laden, neu starten, Optionen, verlassen. Im Einzelspieler pausiert das Spiel, solange das Menü offen ist. Siehe [das Spielmenü](help:ui/frontend/ingame).

### Missionsziele <!-- #mission-objectives -->

Öffnet das [Fenster mit den Zielen](text-windows.md#mission-objectives). Die Schaltfläche leuchtet nur in Leveln, die Ziele haben (die Tutorials); sonst ist sie grau. Sie blinkt, wenn ein neues Ziel dazugekommen ist, das du noch nicht angesehen hast. Taste: **O**.

### Weltdiplomatie <!-- #global-diplomacy -->

Öffnet den Bericht, wie alle Spieler zueinander stehen ([Weltdiplomatie](diplomacy-window.md#global-diplomacy)). Die Schaltfläche leuchtet auf, sobald du eine **Taverne** besitzt.

### Diplomatie <!-- #diplomacy -->

Öffnet das [Fenster „Diplomatie“](diplomacy-window.md#diplomacy), in dem du Bündnisse anbietest oder Krieg erklärst. Die Schaltfläche leuchtet, wenn in der Lobby **Diplomatie erlauben** an war und es mindestens einen anderen Spieler gibt. Sie blinkt, wenn dir jemand ein Angebot macht.

### Tribute <!-- #tributes -->

Öffnet das [Fenster „Tribute“](diplomacy-window.md#tributes), in dem du Nahrung, Material und Gold verschenkst. Dafür brauchst du einen **Handelsposten**, und entweder muss Diplomatie erlaubt sein oder das Spiel muss Teams haben.

## Die Rohstoffe <!-- #the-resources -->

### Deine Farbe <!-- #your-colour -->

Ein kleines Banner in deiner Spielerfarbe, links von den Zahlen.

### Bevölkerung <!-- #population -->

Zwei Zahlen übereinander:

- **oben:** wie viele Leute du jetzt hast;
- **unten:** deine Bevölkerungsgrenze (die Bevölkerungsgrenze aus der Lobby oder die des Levels).

Wenn die obere Zahl die untere erreicht, kannst du niemanden mehr ausbilden, bis jemand stirbt oder die Grenze steigt.

### Nahrung, Material und Gold <!-- #food-wood-and-gold -->

Dein Vorrat, auf ganze Zahlen gerundet. Bauern füllen ihn auf, wenn sie bei einem Gebäude abliefern, das ihre Last annimmt.

### Der Nahrungsbalken <!-- #the-food-bar -->

Unter der Nahrungszahl vergleicht ein kleiner Balken, was deine Leute essen, mit dem, was deine Feldarbeiter ernähren können:

- **zwei Farben, Braun und Grün:** Der braune Teil ist, was deine Leute essen, der grüne, was deine Bauernhöfe darüber hinaus ernähren könnten;
- **blinkendes Rot:** Deine Leute essen so viel, wie deine Feldarbeiter liefern, oder mehr. Baue Bauernhöfe oder schicke mehr Bauern dorthin.

Der Text darüber bedeutet *gegessen / ernährt*, zum Beispiel „38/60“. Ganz ohne Bauernhöfe gibt es keinen Balken.

## Tempozeile <!-- #game-speed-line -->

Unter dem linken Ende der Leiste zeigt eine Zeile das Tempo:

- **„Tempo 1x“**, „Tempo 2x“, „Tempo 0,5x“: das Tempo, das du mit **Ziffernblock +** und **Ziffernblock −** einstellst;
- dahinter **„(erreicht 1,6x)“**, wenn der Computer auf einer vollen Karte dieses Tempo nicht halten kann;
- **„Pause“**, solange das Spiel stillsteht (**P**).

In einer Aufzeichnung steht an dieser Stelle die [Steuerung der Aufzeichnung](replay-controls.md).

> wkbai: Das Original kannte drei Geschwindigkeiten. wkbai halbiert oder verdoppelt das Tempo mit jedem Druck, ohne Grenze, und zeigt das Tempo, das es wirklich erreicht.

## Wetterzeile <!-- #weather-line -->

Sind für das Spiel Tag und Nacht, Jahreszeiten, Wetter oder die Gezeiten eingeschaltet (eigene Funktionen von wkbai), fasst eine Zeile unter dem rechten Ende der Leiste sie zusammen, zum Beispiel:

„14:20  Winter (streng)  Schnee  −4 °C  Zugefroren  Felder liegen brach“

- **die Tageszeit** mit Tag und Nacht;
- **die Jahreszeit** („Trockenzeit“ und „Regenzeit“ in einem Monsun- oder Regenwald[klima](../../mechanics/climate.md)), mit „(mild)“ oder „(streng)“, wenn sie nicht normal ist; **das Wetter**, bei eingeschalteten [Nebelarten](../../mechanics/seasons-weather.md#the-kinds-of-fog) der Lobby auch ein Nebel, der an manchen Orten liegt („Klar, Morgennebel“, „Seenebel“, „Wolken auf den Bergen“); **die Temperatur**;
- **„Hochwasser +1,2 m“** oder **„Niedrigwasser −0,8 m“**, wenn die Flüsse gestiegen oder gefallen sind;
- **„Zugefroren“**, wenn das Wasser so fest gefroren ist, dass man darauf gehen kann;
- **„Felder liegen brach“** im Winter;
- **die Gezeiten** auf einer Karte mit offenem Meer, zum Beispiel „Flut, Hochwasser in 1,5 Std. (Springtide)“: ob das Wasser steigt oder fällt, die Spielstunden bis zum nächsten Hoch- oder Niedrigwasser und „(Springtide)“ oder „(Nipptide)“ nahe den stärksten und schwächsten Gezeiten ([Ebbe und Flut](../../mechanics/tides.md)).

Die Zeile kann noch weitere Angaben dieser Art enthalten (etwa Feldarbeiter, die im Haus überwintern). Was sie bewirken, steht unter [Jahreszeiten und Wetter](help:mechanic/seasons-weather).

## Windmesser <!-- #wind-gauge -->

Oben rechts, unter den Rohstoffen, wenn im Spiel der [Wind](../frontend/skirmish/wind.md) aus der Lobby an ist (eine eigene Funktion von wkbai):

- **Die Scheibe** dreht sich mit der Kamera: Oben ist die Blickrichtung der Kamera, und N, O, S und W markieren die Seiten der Karte (N ist auf der Minikarte oben);
- **der Pfeil** zeigt, wohin der Wind weht, von dort, wo er herkommt, dorthin, wo er hingeht. Je stärker der Wind, desto länger ist er; bei leichtem Wind ist er grün (bis etwa 5 m/s), bis etwa 11 m/s gelb und bei stärkerem Wind rot;
- **unter der Scheibe** steht, woher er kommt und wie schnell er ist, zum Beispiel „WSW 7 m/s“, und der Name des Windes nach der Beaufortskala, von „Windstille“ bis „schwerer Sturm“;
- **der Tooltip** nennt außerdem die Geschwindigkeit der Bö, die gerade weht, und was der Wind im Spiel bewirkt.

Die Option [Windmesser (Richtung und Stärke)](help:option/windGauge) blendet ihn aus.
