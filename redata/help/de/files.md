---
title: Dateien und Ordner
order: 3
translation-of: 436a4a06c693
---

# Dateien und Ordner <!-- #files-and-folders -->

wkbai benutzt drei Ordner. Es liest den Ordner des Spiels, bewahrt seine Einstellungen bei sich selbst auf und schreibt alles andere in einen Ordner, der dir gehört.

## Der Ordner des Spiels <!-- #the-games-folder -->

Der Ordner deines *Warrior Kings: Battles* mit der Datei `data.bcp`. wkbai liest nur daraus und schreibt nie etwas hinein. Die Einstellung dafür heißt `gamePath` ([wkbai installieren](install.md#when-wkbai-cant-find-the-game)).

Archive (`.bcp`) neben `data.bcp` und den Ordner `data` des Spiels liest wkbai als Mods, wie es das Originalspiel tut ([der Bildschirm „Mods“](ui/frontend/mods.md)). Auch Spielstände im Ordner `saved` des Spiels lassen sich laden.

## wkbais Ordner <!-- #wkbais-folder -->

Der Ordner, in dem wkbai installiert ist, normalerweise `%LOCALAPPDATA%\Programs\wkbai`, oder der Ordner, in den du es entpackt hast (genau genommen der Ordner, aus dem wkbai gestartet wird):

- **`wkconfig.json`:** alle deine Einstellungen, auch die Tasten ([Einstellungen ohne Menü](options/config-file.md)).
- **`mods`:** deine Mod-Ordner, jeder mit seiner `mod.json`. Mit der Einstellung `modsPath` kannst du einen anderen Ordner angeben.
- **`redata`:** wkbais eigene Menüs, Skripte der Oberfläche, Lua-KIs und diese Hilfe. Lass ihn, wie er ist: Ein Update ersetzt ihn.

## Dein eigener Ordner <!-- #your-own-folder -->

`%APPDATA%\wkbai`: Gib das in die Adressleiste eines Windows-Explorer-Fensters ein, um ihn zu öffnen. Alles, was wkbai schreibt, landet hier:

| Ordner oder Datei | Was darin liegt |
|---|---|
| `saved\Save_Games` | deine Spielstände ([Speichern unter](ui/frontend/save.md)) |
| `saved\Recordings` | aufgezeichnete Partien, jede in ihrem Ordner ([Spielstände und Wiederholungen](mechanics/saves-and-replays.md)) |
| `saved\Campaigns` | deine Feldzüge ([Kampagne](ui/frontend/campaign.md)) und selbst gemachte Feldzüge in eigenen Ordnern (`saved\Campaigns\<id>\campaign.json`, [Feldzüge und Missionen bauen](mechanics/campaigns-and-missions.md)) |
| `saved\Armies` | die Walhalla-Armeen, die du gespeichert hast ([Armee ausheben](ui/frontend/skirmish/army.md)) |
| `saved\Warrior Kings Game Set\AI Generals` | die Computergeneräle, die du gemacht hast ([KI-General-Editor](ui/frontend/general-editor.md)) |
| `saved\Unlocked Levels.txt` | die Level, die ein Feldzug freigeschaltet hat |
| `saved`, andere Ordner | Karten, die du im Karteneditor gebaut hast, und Dateien, die Spieldateien ersetzen (siehe unten) |
| `crashes` | Absturzberichte ([Fehlerbehebung](troubleshooting.md#when-wkbai-crashes)) |
| `shadercache` | die für deine Grafikkarte vorbereiteten Shader; du kannst ihn gefahrlos löschen, wkbai erstellt sie neu |
| `farlandcache` | das Land jenseits des Kartenrands, auf der Festplatte aufgehoben ([Karte erweitern](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)); du kannst ihn gefahrlos löschen |
| `mapcache` | Wasser, Küsten und Überschwemmungsland jeder Karte, einmal berechnet und aufgehoben, damit die Karte beim nächsten Mal schneller lädt; höchstens 512 MB, Karten, die 90 Tage nicht gespielt wurden, fallen heraus; du kannst ihn gefahrlos löschen, wkbai erstellt ihn neu (`"mapDataCache": false` in `wkconfig.json` schaltet ihn aus) |
| `help\shots` | die Bilder, die diese Hilfe zeigt, sobald sie aufgenommen sind |
| `HostMods` | Mods, die dir der Host eines Mehrspielerspiels geschickt hat, nur für dieses Spiel; wkbai entfernt sie danach |
| `chronicles` | Zeitleisten, die du als Markdown oder Webseite exportiert hast ([Exportieren](ui/hud/chronicle.md#export)) |
| `exported` | Modelle, die fürs Modden exportiert wurden ([Mods](mechanics/mods.md#replacing-models-and-textures)) |
| `plugins` | eigene Plugins für Spielvermittlung und Hochskalierung, falls du welche hast (AMDs Dateien für [FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4) kommen stattdessen nach `plugins\fsr4` in wkbais Ordner) |
| `agent` | Bilder, die ein Programm aufnimmt, das über die [Agentensteuerung](options/agent-control.md) spielt |
| `matchmaking.json` | die Kennung dieses Computers für die Spielvermittlung im Internet |

**Eine Datei in `saved` ersetzt die Spieldatei mit demselben Pfad,** wenn weder das Spiel noch ein Mod sie hat. Auch Mods nutzen das.

**Ein anderer Ort:** Die Einstellung `userPath` in `wkconfig.json` verlegt deinen eigenen Ordner, zum Beispiel `"userPath": "D:\\wkbai-files",`. wkbai benutzt dann diesen Ordner und sieht nicht mehr in `%APPDATA%\wkbai` nach.

**Von wkbre2:** wkbai hieß früher wkbre2. Beim ersten Start kopiert wkbai einen alten Ordner `%APPDATA%\wkbre2` nach `%APPDATA%\wkbai`. Der alte Ordner bleibt, wie er war.

## Sichern <!-- #backing-up -->

Um deine Spiele zu sichern, kopiere den Ordner `saved` aus deinem eigenen Ordner und `wkconfig.json` aus wkbais Ordner. Mehr brauchst du nicht zu sichern: Die anderen Ordner entstehen von selbst neu.
