---
title: Fragen und Antworten
order: 920
translation-of: aec137de788a
---

# Fragen und Antworten <!-- #questions-and-answers -->

Kurze Antworten auf häufige Fragen, jeweils mit einem Link zur ausführlichen Erklärung.

## Erste Schritte <!-- #getting-started -->

**Brauche ich das Originalspiel?**
Ja. wkbai enthält keinen Teil von *Warrior Kings: Battles*; es liest die Dateien deines eigenen Exemplars ([wkbai installieren](install.md)).

**Verändert wkbai den Ordner meines Spiels?**
Nein. Es liest nur daraus. Spielstände, Einstellungen und alles andere landen in wkbais Ordner und in deinem eigenen Ordner ([Dateien und Ordner](files.md)).

**Läuft es unter Linux oder auf einem Mac?**
Noch nicht: wkbai läuft vorerst nur unter 64-Bit-Windows.

**Warum dauert der erste Start so lange?**
wkbai bereitet seine Shader einmal für deine Grafikkarte vor und behält sie. Spätere Starts gehen viel schneller ([Fehlerbehebung](troubleshooting.md#the-game-runs-slowly)).

**Wie komme ich zu den Standardeinstellungen zurück?**
Beende wkbai und lösche `wkconfig.json` in seinem Ordner. Damit verlierst du auch deine Tastenbelegung, und wkbai sucht das Spiel neu ([Fehlerbehebung](troubleshooting.md#wkbai-doesnt-start)).

## Spielen <!-- #playing -->

**Womit fange ich an?**
Mit [deinem ersten Gefecht](getting-started.md) oder den [Tutorials](ui/frontend/tutorial.md).

**Wie bekomme ich Hilfe zu einer Schaltfläche oder einer Einheit?**
Zeige darauf und drücke F1, oder klicke sie mit rechts an und wähle „Hilfe“ ([die Hilfe benutzen](using-help.md)).

**Kann ich die Tasten ändern?**
Ja, jede einzelne, mit zwei Tasten je Aktion ([Tastatur](options/controls/keyboard.md)).

**Kann ich meine Spielstände aus dem Originalspiel laden?**
Ja. wkbai liest und schreibt Spielstände im Format des Originals ([Spielstände und Wiederholungen](mechanics/saves-and-replays.md)).

**Kann ich einen Feldzug fortsetzen, den ich im Originalspiel begonnen habe?**
Nein. wkbai speichert Feldzüge in eigenen Dateien und kann die Profile des Originals nicht lesen ([Kampagne](ui/frontend/campaign.md)).

**Warum ist es Nacht? Warum sind meine Felder kahl?**
Du hast in der Lobby im [Reiter „Jahreszeiten & Wetter“](ui/frontend/skirmish/weather.md) Tag und Nacht oder die Jahreszeiten eingeschaltet. Zu Beginn sind sie aus. Siehe [Tag und Nacht](mechanics/day-night.md) und [Jahreszeiten und Wetter](mechanics/seasons-weather.md).

**Warum hören meine Bauern abends auf zu arbeiten?**
Sind Tag und Nacht eingeschaltet, schlafen sie nachts vielleicht drinnen, und Feldarbeiter verbringen womöglich den Winter im Haus ([Bauern bei Nacht und im Winter](mechanics/peasant-lodging.md)).

**Gibt es Cheats?**
Nicht die Chatcodes des Originals. In einem Gefecht kannst du den [Cheat-Modus](ui/frontend/skirmish/weather.md#cheat-mode) einschalten, der dir die [Entwickler- und Cheat-Werkzeuge](controls/developer-tools.md) öffnet. Im Mehrspieler gibt es ihn nie.

**Kann ich das Spiel schneller oder langsamer machen?**
Ja, mit + und − auf dem Ziffernblock: Jeder Druck verdoppelt oder halbiert das Tempo ([obere Leiste](ui/hud/top-bar.md)).

**Kann ich mir eine Partie noch einmal ansehen?**
Schalte vor dem Start in den Einstellungen der Lobby „Spiel aufzeichnen“ ein und öffne danach Spiel laden > Aufzeichnungen ([Spielstände und Wiederholungen](mechanics/saves-and-replays.md#recordings)).

## Gegner und Mehrspieler <!-- #opponents-and-multiplayer -->

**Die Computergeneräle sind zu passiv oder zu stark. Was kann ich ändern?**
Ihre Stufe, Aggressive KI, die Ministerien-KI oder eine Lua-KI, alles in der Lobby ([Computergegner](mechanics/ai-opponents.md)).

**Kann ich gegen Leute mit dem Originalspiel antreten?**
Nein. wkbai hat sein eigenes Netzwerkspiel, und GameSpy, den Onlinedienst des Originals, gibt es nicht mehr ([Mehrspieler](mechanics/multiplayer.md)).

**Wie spiele ich über das Internet?**
Eröffne ein Spiel und gib deinen Freunden deine Adresse, oder nutze einen Vermittlungsserver ([Mehrspieler](ui/frontend/multiplayer/index.md), [Optionen „Online“](options/online.md), [einen Nakama-Server betreiben](multiplayer/nakama-server.md)).

## Mods und Aussehen <!-- #mods-and-the-look -->

**Kann ich Mods wie WKB Plus benutzen?**
Ja. wkbai lädt sie so wie das Original, und auf dem Bildschirm „Mods“ kannst du sie ein- und ausschalten und ihre Reihenfolge festlegen ([Mods](ui/frontend/mods.md)).

**Kann es aussehen wie das Original?**
Ja. Setze `enhancedGraphics` in `wkconfig.json` auf `false` ([Einstellungen ohne Menü](options/config-file.md#enhancedgraphics)) oder stelle die Grafikoptionen auf ihre Stufe „Original“ ([Grafik](options/graphics/index.md)).

**Mein Computer ist langsam. Was sollte ich herunterstellen?**
[Auf einem langsameren Computer](options/graphics/index.md#on-a-slower-computer) nennt die Einstellungen in der Reihenfolge, in der sie am meisten bringen.

## Probleme <!-- #problems -->

**wkbai ist abgestürzt. Was nun?**
Es hat einen Absturzbericht gespeichert und dir gesagt, wo er liegt. Siehe [wenn wkbai abstürzt](troubleshooting.md#when-wkbai-crashes).

**Ist wkbai von den Machern des Spiels?**
Nein. Es ist ein unabhängiges Fanprojekt ohne Verbindung zu Black Cactus Games oder den Rechteinhabern von *Warrior Kings* ([über wkbai](about.md)).
