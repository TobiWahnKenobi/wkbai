---
title: Kampagnen und Missionen erstellen
order: 235
translation-of: 2483cbc6a02a
---

# Kampagnen und Missionen erstellen <!-- #making-campaigns-and-missions -->

In wkbai ist eine Kampagne eine Datei, `campaign.json`, und auch die Ziele, Auslöser, Textfenster und Kamerafahrten einer Mission können in einer Datei stehen, `mission.json`. Beide sind reiner Text. So lässt sich eine Kampagne ohne die Werkzeuge des Originals machen und in einem [Mod](mods.md) weitergeben. Der Kampagnenbildschirm zählt alle gefundenen Kampagnen auf, Kingmaker zuerst ([der Kampagnenbildschirm](help:ui/frontend/campaign)).

## campaign.json <!-- #campaignjson -->

Eine Kampagne ist die Datei `Campaigns\<id>\campaign.json`; `<id>` ist der Name der Kampagne. Sie wird aus einem Mod gelesen (Format 3, [Mods](mods.md#mod-format-3)), aus `saved\Campaigns\<id>\` in deinem [Benutzerordner](../files.md#your-own-folder) oder aus den Daten des Spiels.

- **Kingmaker** wird beim Laden aus der Datei `Campaigns\Kingmaker.cam` des Originals umgewandelt. Es wird also nichts vom Spiel kopiert, und alles spielt sich genau wie zuvor: dieselben Provinzen, Nachbarn, Generäle und dieselbe Verteilung. Eine Datei `Kingmaker\campaign.json` in einem Mod oder in `saved` ersetzt die Umwandlung; ein Mod kann Kingmaker also ändern.
- **Seine Art:** `conquest` (eine Karte mit Nachbarn wie bei Kingmaker), `chapters` (die Knoten der Reihe nach) oder `branching` (wie ein Knoten gewonnen wird, entscheidet, was als Nächstes kommt; siehe unten).
- **Die Kampagne:** ihr Name, das Bild der Kampagnenkarte (ohne Bild ist die Karte eine einfache Fläche mit den Markierungen und Namen der Knoten), die Geschichte zu Beginn, die Startoptionen (die Startrohstoffe und Fortschritte von Kingmaker oder ein fester Start), der erste Knoten, ob gewonnene Knoten noch einmal gespielt werden können, und was von einem Knoten zum nächsten mitgenommen wird (die mitgenommenen Werte: alle, keine oder eine Liste).
- **Ein Kalender:** Startjahr und Startjahreszeit; mit jedem gewonnenen Knoten geht es um eine Jahreszeit, ein Jahr oder einige Jahreszeiten weiter. Die Kampagne merkt sich das Datum, und dessen Jahreszeit ist die Startjahreszeit des Knotens.
- **Die Umgebung:** Tag und Nacht, Jahreszeiten, Wetter, Breitengrad und Klima, in derselben Form wie `environment` in einem [Kartenordner](../ui/editor/map-format.md), für die ganze Kampagne und für jeden Knoten. Eine Kampagne ohne diese Angaben spielt sich wie Kingmaker, mit allem ausgeschaltet.
- **Ein Knoten** ist eine Schlacht: sein Level, Name, Bonus und Geschichtstext, seine Region auf der Karte und seine Markierung, seine Nachbarn, die Knoten, die vorher gewonnen sein müssen (`requires`), die Knoten, die er freischaltet (`unlocks`), und die Stufe jedes KI-Generals (Rekrut, Veteran, Elite; [Computergegner](ai-opponents.md)). Generäle der Geschichte lassen sich auf bestimmte Knoten setzen; die übrigen werden nach Stufe aus dem Zufallswert der Kampagne verteilt.
- **Text** steht in der Datei selbst oder wird als Schlüssel einer Zeile in den Texten des Spiels angegeben (`Languages\Language.txt` oder die Ergänzungen eines Mods).
- Ein Knoten ist gewonnen, wenn sein Skript `CONQUER_LEVEL` aufruft. Die Kampagne merkt sich dann den Knoten, die mitgenommenen Werte und das neue Datum. Ein noch einmal gespielter Knoten ändert nichts.

## Verzweigte Kampagnen <!-- #branching-campaigns -->

In einer verzweigten Kampagne (`campaign.json` Version 2) entscheidet die Art, wie ein Knoten gewonnen wird, über den nächsten.

- **Ausgänge:** Eine Mission wird mit einem benannten Ausgang gewonnen, zum Beispiel `spared` oder `razed`. Jeder Ausgang eines Knotens nennt die Knoten, die danach kommen, die Merker, die er setzt, und einen eigenen Epilog; `*` steht für jeden anderen Ausgang. Der nächste Knoten kann auch von Merkern abhängen.
- **Das Ende:** Führt der Ausgang, mit dem ein Knoten gewonnen wurde, nirgendwohin, ist dieser Zweig zu Ende, und die Kampagnenkarte sagt, dass die Kampagne ihr Ende erreicht hat.
- **Prolog und Epilog:** Eine Kampagne und jeder Knoten können Schritte haben, die davor (Prolog) oder nach dem ersten Sieg (Epilog) ablaufen. Ein Schritt ist ein Text in einem Kasten mit OK, ein Video (abgespielt wie das Introvideo) oder ein **Filmlevel**: ein Level mit einer eigenen Mission, das nichts gewinnt; die Kampagnenkarte macht weiter, wenn es endet, und wer es über das Menü verlässt, überspringt es.

## Ausgänge und Merker <!-- #outcomes-and-flags -->

Merker (im Skript „flags“) sind benannte Zahlen, die von Mission zu Mission mitgenommen werden, etwa ob du Gnade gezeigt hast. Das Spiel eines Knotens beginnt mit den Merkern der Kampagne; sein Skript liest und setzt sie. Wird der Knoten gewonnen, behält die Kampagne die Merker des Spiels und die des Ausgangs, dazu den Ausgang selbst. Ein nie gesetzter Merker ist 0. Wie bei den mitgenommenen Werten ändert ein noch einmal gespielter Knoten nichts.

## mission.json <!-- #missionjson -->

Ein Knoten kann eine `mission.json` nennen (ein bloßer Name liegt im Ordner der Kampagne). Sie enthält:

- **Ziele**, jedes mit seinem Text und einer Markierung auf der Minikarte, sichtbar, ausgegraut oder verborgen, und als erledigt markiert.
- **Auslöser**, die jede Sekunde Spielzeit geprüft werden: zu Beginn, nach einigen Sekunden, durch einen Merker, durch einen Wert eines Spielers, durch Einheiten eines Spielers nahe einem Ort, wenn die Objekte eines Alias verschwunden sind, wenn ein Ziel oder ein anderer Auslöser erledigt ist, und jede Verbindung davon (alle, eines, nicht). Ein Auslöser wirkt einmal oder jede Sekunde, solange er zutrifft, und kann ausgeschaltet beginnen.
- **Aktionen:** Ziele und Markierungen, Textfenster mit einer oder mehreren Seiten (mit bis zu 4 Schaltflächen, jede mit eigenen Aktionen, für eine Wahl), Merker und Werte setzen oder erhöhen, Kamerafahrten, Filmszenen, Auslöser ein- und ausschalten, Aktionen einige Sekunden später, mit einem Ausgang gewinnen, verlieren, die Zeit und die Oberfläche sperren.
- **Kamerafahrten** aus Stützpunkten, jeder mit dem Standort der Kamera, ihrem Blickziel und den Sekunden bis dorthin.
- **Filmszenen** (der Prolog, der Epilog oder eine beliebige Aktion): Die Oberfläche ist aus und die Zeit steht still, während eine Kamerafahrt läuft und ein Textfenster zu sehen ist; sie enden mit OK, einer Schaltfläche oder der Dauer der Fahrt.
- **Einstellungen:** ein Umgebungsblock, der nach denen der Kampagne und des Knotens gilt.

wkbai macht aus einer Mission gewöhnliches Skript der Spieldaten, wenn ihr Knoten beginnt. Sie läuft also wie die Missionen des Originals: das [Fenster der Missionsziele](help:ui/hud/objectives), die Textfenster, die Kamerafahrten und die Zeitsperre. Ein Spielstand aus einer Mission bewahrt die Mission; sie geht nach dem Laden weiter, und ebenso machen es Aufzeichnungen.

## Neue Skriptwörter <!-- #new-script-words -->

Skripte der Spieldaten, auch die einer Mission, haben vier neue Wörter:

| Wort | Art | Was es tut |
|---|---|---|
| `CONQUER_LEVEL "<outcome>"` | Aktion | gewinnt das Level wie das `CONQUER_LEVEL` des Originals, mit einem Ausgang für eine verzweigte Kampagne (ohne einen wie bisher) |
| `SET_CAMPAIGN_FLAG "<name>" <value>` | Aktion | setzt einen Merker der Kampagne |
| `CAMPAIGN_FLAG "<name>"` | Wert | ein Merker der Kampagne, 0, wenn er nie gesetzt wurde |
| `UNITS_NEAR_POSITION <players> <position> <radius>` | Wert | wie viele Figuren der Spieler höchstens so viele Meter vom Ort entfernt sind |

## Prüfen und umwandeln <!-- #checking-and-converting -->

In einer Eingabeaufforderung im Ordner von wkbai:

- `wkbai --campaign check <id>` lädt eine Kampagne und sagt, was daran falsch ist; `wkbai --campaign list` zählt die gefundenen Kampagnen auf und sagt, woher jede stammt.
- `wkbai --campaign convert` schreibt die Umwandlung von Kingmaker nach `exported\Campaigns\Kingmaker\campaign.json` in deinem Benutzerordner, als Ausgangspunkt für deinen eigenen.
- `wkbai --mission check <mission.json>` prüft eine Mission; `wkbai --mission compile <mission.json>` schreibt ihr Skript der Spieldaten nach `exported\Missions`.

Eine fehlerhafte Datei wird mit dem Grund abgelehnt, ebenso eine Formatversion, die neuer ist, als dein wkbai lesen kann.

## Das Beispiel: Jarl's Ford <!-- #the-sample-jarls-ford -->

Der Quelltext von wkbai (nicht das installierte Spiel) enthält eine Beispielkampagne, `samples\JarlsFord`: ein Mod im Format 3. Kopiere den Ordner in deinen Mod-Ordner, dann steht „Jarl's Ford“ auf dem Kampagnenbildschirm neben Kingmaker. Sie spielt auf der Karte „Vier Gipfel“ des Originals, enthält also nichts vom Spiel, und ihr ganzer Text steht in ihren eigenen Dateien.

- Vier Knoten: die Furt, dann die Halle oder die Verfolgung, dann die Krone.
- Die Furt hat einen Prolog als Text und ein Filmlevel (die Kamera umkreist die Furt). Sie endet mit einer Wahl: den Jarl verschonen (der Merker `mercy` wird 1, und die Halle kommt als Nächstes) oder seine Halle niederbrennen (die Verfolgung kommt als Nächstes), beide mit eigenem Epilog.
- Die Halle liest den Merker: Hast du Gnade gezeigt, bringen die Leute des Jarls Gold und Nahrung. Die Krone, das Ende beider Zweige, liest ihn noch einmal für ihre letzten Worte.

> wkbai: Die Kampagnen des Originals sind `.cam`-Dateien und ihre Missionen reines Skript der Spieldaten; campaign.json, mission.json, Verzweigungen, Merker und die vier Skriptwörter sind Eigenheiten von wkbai.
