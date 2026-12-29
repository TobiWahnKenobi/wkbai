---
title: Mehrspieler
order: 210
translation-of: cc8760a46149
---

# Mehrspieler <!-- #multiplayer -->

Für ein Mehrspielerspiel gelten die Regeln eines Gefechts. Auf dieser Seite steht, was mit anderen Menschen anders ist. Wie du ein Spiel anbietest und ihm beitrittst, steht unter [die Mehrspielerbildschirme](help:ui/frontend/multiplayer).

## Der Host <!-- #the-host -->

- **Jeder Computer berechnet das Spiel** (Lockstep, standardmäßig an: [Spiele im Lockstep anbieten](../options/online.md#host-games-in-lockstep)). Alle Befehle gehen an den Host, der sie in Runden an alle Computer weitergibt, Sekundenbruchteile im Voraus, sodass jeder Computer sie im selben Augenblick ausführt und dasselbe Spiel erhält. Das braucht wenig Datenverkehr: etwa 1 kB pro Sekunde in einem Spiel zu sechst mit Computergenerälen.
- **Die Prüfung:** Alle paar Schritte vergleicht der Host sein Spiel mit dem jedes Gastes. Ein Gast, dessen Spiel abweicht, verlässt es (ein Computergeneral übernimmt seine Seite) und kann sofort [wieder beitreten](#during-the-game); die anderen spielen weiter.
- **Ist die Option aus,** läuft das Spiel nur auf dem Computer des Hosts, die anderen schicken ihre Befehle dorthin und bekommen geschickt, was geschieht (7 bis 9 kB pro Sekunde im selben Spiel).
- **Verlässt der Host** ein laufendes Spiel, endet es, und jeder Gast speichert es (`saved\Save_Games\Host left <date time>.sav`). Einer von ihnen kann diesen Spielstand über das Mehrspieler-Menü anbieten, und die anderen treten wieder bei. Verlässt der Host ein Spiel, das schon vorbei ist, endet es einfach.
- **Bis zu 8 Spieler**, Menschen und Computergeneräle zusammen.
- **Jeder Spieler befehligt nur seine eigene Seite:** Ein Gast kann mit den Einheiten und Gebäuden eines anderen Spielers weder etwas befehlen noch löschen noch bauen.
- **Der Host speichert** (und die Gäste, wenn der Host geht). Ein geladenes Mehrspielerspiel öffnet seine Lobby: Jeden gespeicherten Spieler übernimmt der gleichnamige Gast, oder der Host teilt ihn zu; Spieler, die niemand übernimmt, spielen Computergeneräle.
- **Die Computergeneräle des Hosts:** Die Generäle, die der Host im [KI-General-Editor](help:ui/frontend/generaleditor) gemacht hat, werden für das Spiel an jeden Gast geschickt (die eigenen Dateien des Gastes bleiben, wie sie sind). Ein Spielstand bewahrt sie, ein geladenes Spiel spielt also mit den Generälen, mit denen es begann, auch auf einem Computer, der sie nicht hat. Die Datei eines Generals über 4 MB (eine bearbeitete hat wenige kB) wird nicht geschickt; das Protokoll des Hosts nennt sie, und die Gäste benutzen ihre eigene.
- **Der Schummelmodus** ist mit Gästen nie verfügbar.

## Vor dem Start <!-- #before-the-start -->

- Jeder Mensch muss eine eigene Farbe wählen und auf „Bereit“ klicken.
- Teams, „Diplomatie erlauben“ und „Teamaufklärung“ bestimmen die Beziehungen ([Diplomatie](diplomacy.md)).
- **Häfen** gibt es nur, wenn kein Computergeneral mitspielt ([Schiffe](naval.md)).
- **Passwort** und **Server sperren** halten Fremde draußen: Ein gesperrter Server lässt keine neuen Gäste herein; wer schon da ist, bleibt.

## Während des Spiels <!-- #during-the-game -->

- **Chat:** Die Eingabetaste (oder Tab) öffnet eine Zeile für alle; Tab in der Zeile schaltet auf deine Verbündeten um ([Chat](../ui/hud/chat.md#typing-a-message)).
- **Ein Spieler, der geht:** Mit *KI übernimmt Spieler, die gehen* (standardmäßig an) übernimmt ein zufälliger Computergeneral die Stadt und Armee dieses Spielers, und alle erfahren davon. Sonst steht die Seite des Spielers still.
- **Einem laufenden Spiel beitreten:** Ein Gast, der später dazukommt, kann einen Spieler übernehmen, den eine KI spielt (oder dessen Mensch gegangen ist), oder zuschauen. Er bekommt das Spiel geschickt, wie es steht, und holt in wenigen Sekunden auf.
- **Gemeinsam beginnen:** Die Uhr steht, bis der Host und jeder mitspielende Gast die Karte geladen haben, sodass das Spiel für alle zu seiner Startstunde beginnt. Der Host wartet auf seinen eigenen Bildschirm, egal wie lange es dauert, und auf einen Gast danach bis zu 3 Minuten.
- **Warten:** Hält der Computer oder die Verbindung eines Gastes das Spiel länger als eine Sekunde auf, sehen alle „Warten auf <name> ...“ mit den Sekunden. Nach einer Minute verlässt dieser Gast das Spiel, so wie einer, dessen Spiel abweicht. Ein Gast, der nichts vom Host hört, sieht „Warte auf den Host ...“. Schickt der Computer eines Gastes im Spiel 15 Sekunden lang gar nichts, trennt ihn der Host vom Spiel.
- **Entfernt oder getrennt:** Ein Gast, der aus dem Spiel genommen wurde oder dessen Verbindung abgebrochen ist, bekommt ein Fenster mit dem Grund, mit **Wieder beitreten** (demselben Spiel) und **Hauptmenü**. Wurde ein Spiel für alle angehalten, gibt es nur **Hauptmenü**.
- **Zuschauer** (wenn der Host sie erlaubt, bis zu einer festgelegten Zahl) sehen die ganze Karte und die Statistik jedes Spielers, können aber nicht eingreifen. Der Host kann sie an ein [Zuschauer-Relay](../multiplayer/spectator-relay.md) schicken, das ihnen das Spiel einige Minuten verspätet zeigt, damit das, was sie sehen, keinem Spieler helfen kann. Sie lesen den Chat an alle Spieler (nicht den an Verbündete); ihr eigener geht nur an die anderen Zuschauer ([der Chat der Zuschauer](../ui/hud/chat.md#spectators-chat)).
- **Der Host prüft die Befehle der Gäste:** Ein Befehl an einen Ort, der nicht auf der Karte liegen kann (ein Marsch, ein Gebäude, eine Patrouille, ein Sammelpunkt), wird abgelehnt, ebenso ein Sammelpunkt auf eine Einheit oder ein Gebäude, das es nicht gibt. Schickt ein Gast weit mehr Nachrichten, als ein Spieler kann, wird der Überschuss verworfen; kurze Schübe, etwa ein Befehl an eine große Auswahl, sind in Ordnung. Ein Gast kann nur die Textfenster des Spiels beantworten, die ihm gezeigt wurden, und nur die Kamerafahrten beenden, die er gezeigt bekam. In jedem Fall spielt jeder Computer dasselbe.
- **Die Optionen des Hosts gelten:** Eine Option, die das Spiel selbst verändert, etwa [Verbesserte gemischte Formationen](../options/controls/mouse.md#improved-mixed-formations), ist für jeden Gast die des Hosts. Die eigene Einstellung eines Gastes wird nicht geändert; in dessen eigenen Spielen gilt sie wieder.
- **Besiegte Spieler** dürfen bleiben und zuschauen; dann sehen sie alles, und ihr Chat erreicht nur andere Zuschauende, sodass sie den Spielern nicht sagen können, was sie sehen.

## Mods und Versionen <!-- #mods-and-versions -->

- Alle müssen ein passendes wkbai haben. Der Host wählt, wie streng: dieselbe Netzwerkversion, dasselbe Programm (Standard) oder eine genau gleiche Kopie. Die Netzwerkversion muss in jedem Fall dieselbe sein, und sie ändert sich, wenn Spiele des alten und des neuen wkbai nicht mehr gleich ablaufen würden; ein Gast mit einer anderen wird abgewiesen und erfährt beide Versionen. Sie hat sich seit 0.9.2 geändert, dieses wkbai kann also nicht online mit 0.9.2 oder älter spielen. Die einfachste Regel: Alle installieren dieselbe Version.
- **Die Karte**: Fehlt einem Gast die Karte des Hosts (einer der eigenen Kartenordner von wkbai) oder hat er eine andere mit diesem Namen, lädt er die des Hosts in der Lobby herunter; dann spielen alle Computer dieselbe Karte. Siehe [einem Spiel beitreten](../ui/frontend/multiplayer/guest.md#the-hosts-map). Lädt ein Computer zum ersten Mal ein Spiel, erzeugt er die [Übergänge des Bodens](../ui/editor/map-format.md#generated-transitions); das kann eine Weile dauern, mit einem Zähler auf dem Ladebildschirm. Die Gäste bleiben dabei mit dem Host verbunden.
- **Mods, die die Regeln ändern** (Spieldaten, Karten, Level), müssen denen des Hosts entsprechen, es sei denn, der Host schickt den Gästen seine eigenen für das Spiel. Mods, die nur Aussehen oder Klang ändern, sind frei. Der Host kann auch keine Mods erlauben oder nur seine eigenen. Siehe [Mods](mods.md#mods-in-multiplayer). Eine geschickte Mod-Datei, KI oder Karte, deren Name in Windows ein Gerät bezeichnet (`CON`, `NUL`, `COM1.lua` und Ähnliches), wird ausgelassen, und die Mods eines Hosts umfassen höchstens 100000 Dateien.

> **wkbai.** Den GameSpy-Dienst des Originals gibt es längst nicht mehr; wkbai hat eine eigene Spielvermittlung und ein eigenes Netzwerkprotokoll und kann deshalb nicht gegen das Originalspiel spielen. Lockstep, das Beitreten zu laufenden Spielen, Zuschauer, die Übernahme durch die KI und die Programmprüfung sind eigene Funktionen von wkbai.

![Eine Mehrspieler-Lobby mit zwei Menschen und einem Computergeneral](shot:mech-multiplayer-lobby)
