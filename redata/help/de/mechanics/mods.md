---
title: Mods
order: 230
translation-of: dc624d97d3bb
---

# Mods <!-- #mods -->

Ein Mod ergänzt oder ersetzt Dateien des Spiels. wkbai liest die Regeln aus den Spieldaten, ein Mod kann also fast jede Regel auf diesen Seiten ändern. Wie du Mods ein- und ausschaltest, steht unter [der Mods-Bildschirm](help:ui/frontend/mods).

## Was ein Mod ändern kann <!-- #what-a-mod-can-change -->

| Art | Was sie ändert |
|---|---|
| **Die Spieldaten** (`Warrior Kings Game Set\*.cpp`, `.gsf`) | die Regeln: Einheiten, Gebäude, Kosten, Trefferpunkte, Schaden, Forschung, Nahrungsverbrauch, Gesinnung, Sieg, die Skripte der KI |
| **Karten und Level** | neue Karten, Kampagnenlevel, Szenarien; auch die eigenen [Kartenordner](../ui/editor/map-format.md) von wkbai im Ordner `Maps` des Mods |
| **Modelle, Texturen, Klänge, Musik** | wie alles aussieht und klingt (wkbai nimmt statt der ursprünglichen auch Texturen als `.png`, `.dds` und `.ktx2` in jeder Größe) |
| **Lua-Skripte** | die Menüs und die Oberfläche im Spiel; neue Menüpunkte und Bildschirme |
| **Kampagnen** (`Campaigns\<id>\campaign.json`, Format 3) | neue Kampagnen neben Kingmaker oder ein geänderter Kingmaker ([Kampagnen und Missionen erstellen](campaigns-and-missions.md)) |
| **Texte** (`Languages\Add\<name>.txt`, Format 3) | neue Zeilen in den Texten des Spiels oder geänderte Zeilen, nach Schlüssel (siehe unten) |
| **Lua-KIs** (`LuaAI\<name>.lua`) | neue Computerspieler, in der Lobby je Platz wählbar ([Computergegner](ai-opponents.md)) |

- Ein Mod liefert nur seine eigenen Dateien. Eine Datei mit demselben Pfad wie eine Spieldatei ersetzt sie.
- Die Tabellen der Hilfe mit Kosten und Trefferpunkten lesen die geladenen Spieldaten und zeigen daher die Zahlen eines Mods.
- **Eigene Korrekturen von wkbai an den Spieldaten** liegen in einem Ordner mit Patches (`Warrior Kings Game Set\wkbai patches`), der nach den Spieldaten geladen wird. Ein Mod kann einen Patch durch eine eigene Fassung ersetzen oder eigene hinzufügen. Die derzeitigen Patches berichtigen das Ende von „King of the Hill“, lassen Blitze Gebäude nur ankratzen, fügen den Bonus für das Winterhandwerk hinzu und lassen Schnee auf einem Dach ein Gebäude vor Feuer schützen (`Snow and Fire.cpp`, [Regen und Schnee auf brennenden Gebäuden](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- Die WKB.exe kennt ein paar Dutzend Skriptwörter, die kein ausgeliefertes Skript benutzt. wkbai unterstützt sie alle; Mods für das Original, die sie benutzen, laufen also.

## Modelle und Texturen ersetzen <!-- #replacing-models-and-textures -->

wkbai liest mehr Arten von Modellen und Texturen als das Original. So kann ein Mod neue Grafik mitbringen, ohne die alten Werkzeuge des Spiels.

- **glTF-Modelle:** Eine Datei `X.glb` oder `X.gltf` neben einem Spielmodell `X.mesh3` am selben Pfad wird an seiner Stelle gezeichnet. Sie kann in einem Mod liegen oder im Ordner `saved` [deines eigenen Ordners](../files.md#your-own-folder). Ein glTF-Modell hat höchstens 65.535 Eckpunkte und keine eigene Animation und behält die Ansatzpunkte des ursprünglichen Modells (Flaggen, Rauch, die Stelle, an der neue Einheiten erscheinen).
- **Die Modelle des Spiels exportieren:** `"exportGltf": ["Warrior Kings Game Set\\Buildings\\Manor"]` in `wkconfig.json` schreibt jedes Modell dieses Ordners und seiner Unterordner (oder eine einzelne dort genannte `.mesh3`) als `.glb`-Datei in den Ordner `exported` deines eigenen Ordners, unter seinem eigenen Pfad. Danach schließt sich wkbai. Nimm die Einstellung anschließend wieder heraus. Bearbeite ein exportiertes Modell und lege es zum Ausprobieren unter demselben Pfad in `saved` ab, zum Beispiel `saved\Warrior Kings Game Set\Buildings\Manor\Fully Built\DEFAULT.glb`.
- **Materialtexturen:** Neben einer Textur `T.tga` geben die Dateien `T_albedo`, `T_normal`, `T_orm` (Umgebungsverdeckung, Rauheit und Metallanteil) und `T_emissive` (eigenes Licht, etwa erleuchtete Fenster), jeweils als `.png`, `.tga`, `.dds` oder `.ktx2`, dem verbesserten Renderer mehr Details für jedes Modell, das diese Textur benutzt. Am besten kommen sie mit [Glanzlichter auf Modellen](../options/graphics/models.md#model-highlights) zur Geltung. Eine `T_height` fügt Relief hinzu ([Parallax Occlusion Mapping](../options/graphics/models.md#parallax-occlusion-mapping-models)).

Nennen die Regeln eines Mods ein Mauszeigerbild, das der Mod nicht mitbringt, nimmt wkbai den normalen Zeiger des Spiels und vermerkt es im Protokoll.

## Materialtexturen für den Boden <!-- #material-maps-for-the-ground -->

Auch die Bilder des Bodens (`Maps\Map_Textures\<name>`, jeweils ein Atlas aus 4 x 4 Zellen) können Materialtexturen haben, neben dem Ersatzbild eines Mods im selben Ordner; jede davon darf fehlen:

- **`<name>_normal`:** die Unebenheiten der Oberfläche als Normalentextur (+z nach außen, das Layout von DirectX). Ohne sie wird wie bisher die Reliefkarte des Spiels benutzt.
- **`<name>_orm`:** Verdeckung, Rauheit und Metallanteil, damit der Boden Sonne und Himmel einfängt wie die Modelle. Ohne sie wird der Boden wie bisher beleuchtet.
- **`<name>_height`:** das Relief für [Parallax Occlusion Mapping](../options/graphics/terrain-grass.md#parallax-occlusion-mapping-terrain): Weiß ist die Oberfläche, Schwarz 12 cm darunter.

Die Texturen decken den ganzen Atlas im Layout des Bildes ab, Zelle für Zelle. Weichzeichnen und Mipmaps erzeugen darfst du nur innerhalb einer Zelle, nie über ihren Rand hinweg, denn die Zellen sind voneinander unabhängige Bilder. Sie werden als lineare Daten gelesen, nicht als sRGB, und die Normalentextur sollte zu den Neigungen der Höhentextur passen.

Die [erzeugten Übergänge](../ui/editor/map-format.md#generated-transitions) des Bodens werden aus den geladenen Bildern gemischt, auch denen eines Mods, und beim nächsten Laden neu gemacht, wenn ein Mod eines davon ändert. Willst du alle neu erzeugen lassen, lösche `saved\Maps\Map_Textures\Generated` in deinem Benutzerordner.

## Level, die etwas nennen, was den Spieldaten fehlt <!-- #levels-that-name-what-the-game-set-lacks -->

Ein Level, das für andere Spieldaten oder für einen ausgeschalteten Mod gemacht wurde, kann seinen Objekten Befehle oder Aufgaben geben, die deine Spieldaten nicht haben. wkbai lädt es trotzdem:

- **Ein Befehl, den die Spieldaten nicht haben,** wird ausgelassen.
- **Eine Aufgabe, die sie nicht haben,** wird durch die eigene Aufgabe des Befehls ersetzt, wenn es eine gibt, sonst ausgelassen.

Ein Befehl ganz ohne Aufgaben, wie ihn die Spieldaten eines Mods festlegen könnten, wird abgelehnt, wenn er gegeben wird.

Jeder Fall schreibt eine Zeile, die mit `WARNING:` beginnt, ins Protokoll des Spiels (das Konsolenfenster, siehe [das Protokoll](../troubleshooting.md#the-log)), mit dem Objekt und dem Namen. Verhält sich eine Karte seltsam, schau zuerst dort nach: Oft ist ein Mod ausgeschaltet, den die Karte braucht ([der Mods-Bildschirm](../ui/frontend/mods.md)).

## Ladereihenfolge <!-- #load-order -->

- **Ursprüngliche Reihenfolge** (Standard): Wie im Originalspiel gewinnt die neueste Fassung jeder Datei, egal in welchem Mod oder Archiv sie liegt. Mods wie WKB Plus bauen darauf.
- **Deine eigene Reihenfolge:** Verschiebe einen Mod auf dem Mods-Bildschirm nach oben oder unten; dann haben Mods weiter unten in der Liste Vorrang vor denen darüber.
- Die `mod.json` eines Mods kann die Mods nennen, die er braucht. Ein fehlender erscheint rot; der Mod wird trotzdem geladen.

## Mod-Format 3 <!-- #mod-format-3 -->

Die `mod.json` eines Mods sagt, für welches Format er gemacht ist (`"wkbai": 3`). Format 3 bringt zwei Dinge dazu:

- **Kampagnen:** `Campaigns\<id>\campaign.json` im Mod, mit seinen Missionen ([Kampagnen und Missionen erstellen](campaigns-and-missions.md)). Der Mods-Bildschirm nennt die Kampagnen eines Mods, und der Kampagnenbildschirm zählt sie auf.
- **Texte nach Schlüssel:** Eine Datei `Languages\Add\<name>.txt`, geschrieben wie die `Language.txt` des Spiels (`KEY "text"`), wird in die Texte des Spiels eingefügt: Neue Schlüssel kommen dazu, vorhandene werden ersetzt. Benenne die Datei nach deinem Mod, denn gleichnamige Dateien ersetzen einander wie alle Spieldateien. Eine Datei, die durchgehend gültiges UTF-8 ist, wird als UTF-8 gelesen, jede andere wie der Text des Spiels.

Mods im Format 1 oder 2 oder ohne Format laden wie bisher. Ein Mod in einem neueren Format, als dein wkbai liest, trägt den Vermerk „für ein neueres wkbai gemacht“ und lädt trotzdem.

## Mods im Mehrspieler <!-- #mods-in-multiplayer -->

Jeder Computer lädt die Spieldaten und die Karte selbst und berechnet standardmäßig auch das ganze Spiel ([Lockstep](multiplayer.md)). Deshalb müssen die Regeln übereinstimmen:

- **Logik-Mods** (Skripte der Spieldaten, Karten, Level und Spielstände) müssen dieselben sein wie beim Host.
- **Reine Optik-Mods** (Modelle, Texturen, Klänge, Skripte der Oberfläche) sind frei: Jeder Spieler darf seine eigenen benutzen.
- **Die Wahl des Hosts** (Einstellungen der Lobby): dieselbe Logik wie der Host (Standard), der Host schickt den Gästen seine Logik-Mods für dieses Spiel, gar keine Mods oder nur die Mods des Hosts. Ein Gast, der nicht passt, erfährt den Grund. Schickt der Host seine Mods und kann der Computer eines Gastes eine Datei nicht schreiben (etwa weil die Festplatte voll ist), kommt der Gast nicht mit halben Mods hinein: Die Ablehnung der Lobby lautet „Die Mods des Hosts lassen sich nicht verwenden“ und nennt die Datei. Mods, die von einem früheren Spiel übrig sind, werden zuerst gelöscht.

![Der Mods-Bildschirm mit zwei eingeschalteten Mods](shot:mech-mods-screen)
