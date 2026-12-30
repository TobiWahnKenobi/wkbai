---
title: Einstellungen ohne Menü
order: 90
translation-of: 479fcce2e1a5
---

# Einstellungen ohne Menü <!-- #settings-without-a-menu -->

Alle Einstellungen stehen in einer Datei, `wkconfig.json` im Ordner von wkbai ([Dateien und Ordner](../files.md#wkbais-folder)). wkbai liest sie beim Start und schreibt sie, wenn du in den Optionen auf OK klickst. Sie wird entweder ganz oder gar nicht geschrieben; ein Absturz oder Stromausfall beim Schreiben lässt die Einstellungen also, wie sie waren. Einige Einstellungen haben keinen Platz in den Menüs: Sie sind für ungewöhnliche Fälle gedacht oder werden von den Menüs selbst verwaltet. Du kannst sie mit einem Texteditor in der Datei ändern, während wkbai geschlossen ist. Fehlt eine Einstellung in der Datei, gilt ihr Standard.

Die Datei ist JSON: Namen in Anführungszeichen, dann ein Doppelpunkt und der Wert, durch Kommas getrennt, zum Beispiel `"introVideo": false,`.

## gamePath <!-- #gamepath -->

Der Ordner deiner Installation von *Warrior Kings: Battles*, aus dem wkbai die Dateien des Spiels liest. Standard `"."`, der Ordner, in dem wkbai läuft. Liegt dort keine `data.bcp`, sucht wkbai nach einer Steam-Installation des Spiels und trägt sie in `gamePath` ein ([wkbai installieren](../install.md#the-first-start)). Schreib jeden Backslash doppelt: `"D:\\Games\\Warrior Kings Battles"`.

## gameVersion <!-- #gameversion -->

Von welchem Spiel die Dateien stammen: `2` für *Warrior Kings: Battles*, `0` für das ursprüngliche *Warrior Kings*. wkbai trägt es beim ersten Start ein: Ein Spielordner mit dem Programm von *Battles* oder dessen `WKB_Plus.bcp` ist *Battles*. Wird der Boden mit schwarzen oder falschen Texturen gezeichnet, prüfe, ob hier `2` steht.

## userPath <!-- #userpath -->

Dein eigener Ordner für Spielstände, Aufzeichnungen, Kampagnen und Absturzberichte. Fehlt der Eintrag (Standard), ist es `%APPDATA%\wkbai`. Siehe [Dateien und Ordner](../files.md#your-own-folder).

## enhancedGraphics <!-- #enhancedgraphics -->

`true` (Standard): der erweiterte Renderer von wkbai, den alle Grafikoptionen brauchen, die über das Original hinausgehen. `false`: Das Spiel wird so gezeichnet, wie das Original es zeichnet. Gilt nach einem Neustart.

## adapterIndex <!-- #adapterindex -->

Welche Grafikkarte benutzt wird, wenn der Computer mehrere hat, nach ihrer Nummer (0, 1, ...). Standard `-1`: Das System wählt.

## windowWidth und windowHeight <!-- #windowwidth-and-windowheight -->

Die Größe des Fensters in Pixeln, wenn der [Anzeigemodus](system.md#display-mode) „Fenster“ ist. Standard 1280 x 720.

## ssaoRadius <!-- #ssaoradius -->

Wie weit die [Umgebungsverdeckung](graphics/shadows-light.md#ambient-occlusion) reicht, in Einheiten: Standard 2,5. Ihre Stärke steht in den Optionen ([Stärke der Umgebungsverdeckung](graphics/shadows-light.md#ambient-occlusion-strength)).

## fogOfWarBrightness <!-- #fogofwarbrightness -->

Wie hell erkundetes Land, das gerade keine deiner Einheiten sieht, unter dem [Kriegsnebel](help:mechanic/fog-of-war) gezeichnet wird: 0 (schwarz) bis 1 (so hell wie Land, das du siehst). Standard 0,55.

## stainedGlass <!-- #stainedglass -->

`true` (Standard): Das Buntglasfenster des Feldes unten links wird als echtes Glas gezeichnet, das das Licht bricht. `false`: als flaches Bild wie im Original.

## skyLight <!-- #skylight -->

`true` (Standard): Mit [Glanzlichtern auf Modellen](graphics/models.md#model-highlights) nehmen das Licht rund um die Modelle und ihre Spiegelungen die Farben des Himmels an.

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true` (Standard): Mit dem [Himmelsmodell „Physikalisch“](graphics/sky-weather.md#sky-model) ist der Himmel mittags hellblau und in der Morgen- und Abenddämmerung blauer. `false`: der Himmel früherer Versionen, mittags ein tiefes Marineblau. Dunst, Spiegelungen und das Licht vom Himmel sind in beiden Fällen gleich.

## modelSpecular <!-- #modelspecular -->

Mit „Glanzlichter auf Modellen“: wie stark die Glanzlichter sind. Standard 1.

## terrainOriginalLight <!-- #terrainoriginallight -->

`true` (Standard): Hänge, die von der Sonne abgewandt sind, bleiben immer ein wenig beleuchtet, wie im Original. Wirkt ohne [Licht vom Himmel](graphics/shadows-light.md#light-from-the-sky).

## chimneySmoke <!-- #chimneysmoke -->

`true` (Standard): Aus den Schornsteinen der HD-Modelle, die welche haben, steigt Rauch.

## drips <!-- #drips -->

`true` (Standard): Von HD-Modellen, bei denen es vorgesehen ist, fallen Tropfen.

## forest <!-- #forest -->

`true` (Standard): Bäume, die still stehen, verwaltet und zeichnet die Grafikkarte; das ist auf Karten mit großen Wäldern viel schneller ([Bäume im Wind](graphics/terrain-grass.md#trees-in-the-wind)). `false`: Jeder Baum wird auf die alte Art gezeichnet, einer nach dem anderen.

## introVideo <!-- #introvideo -->

`true` (Standard): Vor dem Hauptmenü läuft das Einführungsvideo des Originals, wenn es im Spielordner liegt. `false`: gleich zum Menü.

## playerName <!-- #playername -->

Dein Name im Mehrspielermodus; er wird auf dem [Mehrspielerbildschirm](../ui/frontend/multiplayer/index.md#name) festgelegt.

## joinAddress <!-- #joinaddress -->

Die letzte Adresse, der du beigetreten bist; sie wird auf dem Mehrspielerbildschirm unter [Host-Adresse](../ui/frontend/multiplayer/index.md#host-address) festgelegt. Standard `localhost`.

## hostPort <!-- #hostport -->

Der Netzwerkport, den eine angebotene Partie nutzt und den die Liste der lokalen Partien abfragt: Standard 1234. Gäste treten dann mit `address:port` bei.

## hostBind <!-- #hostbind -->

Als Host: die Netzwerkadresse, an der Gäste angenommen werden, wenn der Computer mehrere hat. Standard: alle.

## modsPath <!-- #modspath -->

Der Ordner, in dem die [Mod-Verwaltung](../ui/frontend/mods.md) nach Mod-Ordnern sucht. Standard `mods`.

## modAllowList <!-- #modallowlist -->

Für einen Host mit **Mods: nur die des Hosts**: die Mods, die Gäste außer denen des Hosts haben dürfen, als Liste ihrer Ordnernamen oder Kennungen, zum Beispiel `["BetterTrees", "hd-music"]`.

## gfxValidation <!-- #gfxvalidation -->

`true`: Die Grafikschnittstelle prüft jeden Aufruf und meldet Fehler, viel langsamer. Nur zum Aufspüren von Grafikfehlern. Standard `false`.

## madeSwimAnimations <!-- #madeswimanimations -->

`true` (Standard): Einheiten ohne eigene Schwimmanimation bekommen eine, die wkbai aus ihrem Gang macht, und werden beim Schwimmen an der Wasseroberfläche gezeichnet ([Schwimmen](../mechanics/water-and-currents.md#swimming)). `false`: Es wird keine gemacht; wer schwimmt, zeigt seinen Gang, verlangsamt.

## editorSaveFormat <!-- #editorsaveformat -->

Das Format, in dem der [Karteneditor](../ui/editor/saving.md#save-map) speichert. Fehlt der Eintrag (Standard): wkbais eigener Kartenordner, `saved\Maps\<name>.wkbai`. `"original"`: stattdessen die Dateien des Originalspiels, ein Level als `.lvl` und eine Karte als `.bcm`, wie frühere Versionen von wkbai sie speicherten ([das Originalformat](../ui/editor/saving.md#saving-in-the-original-format)).

## hiddenWindow <!-- #hiddenwindow -->

`true`: Das Spiel öffnet sein Fenster versteckt. Es zeichnet trotzdem, und Bildschirmfotos von Benchmark-Läufen werden aufgenommen, aber auf dem Bildschirm ist nichts zu sehen; für Werkzeuge, die Bilder von Karten machen. Standard `false`.

## windowTitle <!-- #windowtitle -->

Ein Name, der an den Fenstertitel angehängt wird, angezeigt als `wkbai - <name>`, um mehrere gleichzeitig laufende Spiele zu unterscheiden. Fehlt der Eintrag: der Name in der Umgebungsvariablen `WKBAI_TITLE`, wenn sie gesetzt ist; sonst ist der Titel einfach `wkbai`.

## Von den Menüs verwaltet <!-- #kept-by-the-menus -->

Auch diese stehen in der Datei, geschrieben von ihren Menüs: `graphicsPreset` und `graphicsPresetVersion` (die [Grafikqualität](graphics/quality.md), mit der die Einstellungen gespeichert wurden, für spätere Updates; sie hier zu ändern bewirkt jetzt nichts), `graphicsPresetNote` (nachdem ein Update Ultra geändert hat: ein Hinweis, den die Seite „Qualität“ noch einmal zeigen muss), `keyBindings` (die Seite [Tastatur](controls/keyboard.md)), `matchmaking` (die Seite [Online](online.md); zum Server selbst: [Einen Nakama-Server betreiben](../multiplayer/nakama-server.md)), `disabledMods` und `modLoadOrder` (der Bildschirm [Mods](../ui/frontend/mods.md)) und `agentControl` (die Seite [Agentensteuerung](agent-control.md)). Jeder andere Eintrag der Optionen wird unter einem eigenen Namen gespeichert; seine Hilfe-Kennung (`option/<name>`) enthält diesen Namen.
