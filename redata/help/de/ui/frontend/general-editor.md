---
title: KI-General-Editor
order: 100
parent: ui/frontend/editors
translation-of: 402e694726ff
---

# KI-General-Editor <!-- #ai-general-editor -->

Hier erschaffst du eigene KI-Generäle. Ein General, den du hier speicherst, steht neben den Generälen des Spiels in der Liste der Gefechtslobby (unter seiner Stufe) und kann dir in der Kampagne als Gegner zugelost werden. Die Königsmacher-KI liest seine vierzehn Charakterwerte und entscheidet danach, wie er baut, kämpft und mit den anderen Spielern umgeht.

![Der KI-General-Editor](shot:frontend-generaleditor)

## Porträt <!-- #portrait -->

Das Bild, das den General in der Lobby und bei seinen Nachrichten im Spiel zeigt. **<** und **>** blättern durch die Porträts; die Zahl dazwischen sagt, das wievielte von wie vielen es ist.

## Name <!-- #name -->

Der Name des Generals, höchstens 32 Zeichen: Klicke in das Feld und gib ihn ein (bei einem neuen General ist es leer). Er ist auch der Dateiname; Zeichen, die in Dateinamen nicht erlaubt sind, werden deshalb ignoriert. „KI-General speichern“ braucht einen Namen. Er erscheint in jeder [Sprache](help:option/language) so, wie du ihn eingegeben hast; übersetzt werden nur die Namen der Generäle, die zum Spiel gehören.

## Stufe <!-- #category -->

Die Schaltfläche unter den Pfeilen des Porträts, **Stufe: ...**: die Stufe des Generals, **Rekrut**, **Veteran** oder **Elite**. Ein Klick nimmt die nächste. Die Gefechtslobby führt den General unter dieser Stufe, und die Kampagne verteilt die Generäle nach Stufen.

## Gesinnung <!-- #alignment -->

Die Schaltfläche unter der Stufe, **Pfad: ...**: auf welchem der drei Wege des Spiels der General steht, **Heidnisch**, **Renaissance** oder **Imperial**. Ein Klick nimmt den nächsten.

## Alles zufällig <!-- #randomise-all -->

Gibt jedem Regler einen zufälligen Wert und wählt ein zufälliges Porträt. Name, Stufe, Gesinnung und Hintergrund bleiben.

## Militärisches Verhalten <!-- #military-behaviour -->

Sieben Regler von 0 bis 100, jeder mit seinem Wert daneben. Ein Regler mit zwei Enden neigt zur einen oder zur anderen Seite; 50 ist die Mitte.

- **Wirtschaft – Militär:** die Stadt ausbauen oder die Armee aufbauen.
- **Überfälle – Belagerung:** kleine, schnelle Überfälle oder große Angriffe auf Städte.
- **Heidnisch – Renaissance – Imperial:** welchen der drei Forschungswege er bevorzugt.
- **Infanterie – Kavallerie:** Soldaten zu Fuß oder zu Pferd.
- **Schwer – Leicht:** schwer gepanzerte Truppen oder leichte und schnelle.
- **Führung:** wie gut er seine Armeen führt.
- **Eifer:** wie eifrig er sich in den Kampf stürzt.

## Diplomatisches Verhalten <!-- #diplomatic-behaviour -->

Sieben weitere Regler dafür, wie der General mit den anderen Spielern umgeht, wenn Diplomatie erlaubt ist.

- **Kriecher – Neutral – Arrogant:** unterwürfig und gefällig, ausgewogen oder hochmütig.
- **Diplomatische Häufigkeit:** wie oft er Angebote macht und seine Beziehungen ändert.
- **Gier:** wie viel er als Gegenleistung will, etwa an Tribut.
- **Verrat:** wie leicht er ein Bündnis bricht.
- **Stolz:** wie schwer eine Kränkung bei ihm wiegt.
- **Freundlichkeit:** wie wohlgesinnt er anderen ist.
- **Redseligkeit:** wie oft er Nachrichten schickt.

## Deine Generäle <!-- #your-generals -->

Die Schaltfläche links von „Löschen“ blättert durch die Generäle, die du erschaffen hast, und lädt jeweils ihre Werte, damit du sie ändern kannst. Sie zeigt den Namen des Generals, den du gerade bearbeitest, oder, solange du einen neuen bearbeitest, **Deine Generäle (n)** mit ihrer Anzahl. Hast du noch keinen gespeichert, steht dort **Deine Generäle: noch keine**, und die Schaltfläche ist grau.

## Löschen <!-- #delete -->

Löscht nach einer Rückfrage den General, den du gerade bearbeitest. Nur deine eigenen Generäle lassen sich löschen.

## Neuer KI-General <!-- #new-ai-general -->

Beginnt einen neuen General: alle Regler wieder auf 50, das erste Porträt, Veteran, Renaissance, ohne Namen und Hintergrund.

## Hintergrund <!-- #background -->

Das lange Feld über „KI-General speichern“: die Geschichte des Generals, höchstens 200 Zeichen, freiwillig. Die Gefechtslobby zeigt sie neben dem Porträt, wenn der General gewählt ist oder die Maus auf ihm steht.

## KI-General speichern <!-- #save-ai-general -->

Speichert den General (eine Meldung bestätigt es). Gibt es schon einen deiner Generäle unter diesem Namen, wird er ersetzt. Die Datei kommt in deinen Benutzerordner (`%APPDATA%\wkbai\saved\Warrior Kings Game Set\AI Generals`), nie in den Spielordner.

## Zurück <!-- #back -->

Führt zurück zur Seite [„Editoren“](editors/index.md). Änderungen, die du nicht gespeichert hast, gehen verloren.

## Tipps <!-- #tips -->

- Im Mehrspielermodus werden die eigenen Generäle des Hosts an alle Gäste geschickt, damit alle mit derselben Liste spielen.
- Um einen General auszuprobieren, beginne ein Gefecht, wähle im [Reiter „Spieler“](skirmish/players.md) eine KI-Position und such ihn unter seiner Stufe heraus.

> wkbai: Im Original gibt es außerdem für jeden Regler ein Kästchen „Zufall“ und eine Liste von Charakteren für die Chatnachrichten; beides hat wkbai noch nicht.
