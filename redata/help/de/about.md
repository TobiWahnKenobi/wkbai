---
title: Über wkbai
order: 950
translation-of: ae0a4af35fb5
---

# Über wkbai <!-- #about-wkbai -->

wkbai ist eine neue Engine für das Echtzeit-Strategiespiel *Warrior Kings: Battles* (2003). Es ist ein unabhängiges Fanprojekt, entstanden mit Hilfe von KI und durch die Untersuchung, wie das Originalspiel funktioniert.

## Keine Verbindung zu den Rechteinhabern <!-- #not-affiliated -->

wkbai steht in keiner Verbindung zu Black Cactus Games oder zu den Machern, Herausgebern oder Rechteinhabern von *Warrior Kings* und *Warrior Kings: Battles* und wird von ihnen nicht unterstützt. Es ist auch nicht mit wkbre2 oder dessen Autor AdrienTD verbunden. *Warrior Kings* ist eine Marke ihrer Eigentümer.

wkbai enthält keinen Teil des Spiels: keinen Programmcode, keine Karten, Modelle, Texturen, Klänge oder Texte. Du brauchst ein eigenes Exemplar von *Warrior Kings: Battles*, das wkbai ausliest ([wkbai installieren](install.md)). Die Bilder dieser Hilfe entstehen auf deinem eigenen Computer aus deinem Exemplar und werden nie mitgeliefert.

## Die Lizenz <!-- #the-licence -->

wkbai ist freie Software unter der **GNU General Public License, version 3** (GPL-3). Der vollständige Text steht in der Datei `LICENSE` neben `wkbai.exe`. Kurz gesagt:

- Du darfst wkbai für jeden Zweck benutzen und an jeden weitergeben.
- Du darfst es verändern. Gibst du eine veränderte Fassung weiter, muss sie unter derselben Lizenz stehen und ihr Quellcode dabei sein.
- Für wkbai gibt es keine Gewährleistung.

## Der Quellcode <!-- #the-source-code -->

Die Datei `SOURCE.txt` neben `wkbai.exe` nennt die genaue Version des Quellcodes, aus dem dein Exemplar gebaut wurde, und wo du ihn kostenlos bekommst.

wkbai ist eine veränderte Fassung von **wkbre2**, AdrienTDs quelloffener Engine für *Warrior Kings* und *Warrior Kings: Battles*, die ebenfalls unter der GPL-3 steht. Alle Anerkennung für wkbre2 gebührt AdrienTD und den anderen Mitwirkenden.

## Die Arbeit anderer <!-- #other-peoples-work -->

In wkbai steckt weitere freie Software, jede unter ihrer eigenen Lizenz, und alle diese Lizenzen vertragen sich mit der GPL-3. `THIRD-PARTY-NOTICES.md` führt sie mit ihren Versionen auf, und der Ordner `licenses` enthält die vollständigen Lizenztexte. Darunter sind:

| Komponente | Was sie in wkbai tut | Lizenz |
|---|---|---|
| Diligent Engine | zeichnet das Spiel mit Direct3D 12 und Vulkan | Apache-2.0 |
| SDL | Fenster, Tastatur und Maus | Zlib |
| OpenAL Soft | 3D-Klang | LGPL-2.0 oder neuer |
| mpg123 | spielt die Musik ab | LGPL-2.1 |
| Lua | die Skripte der Menüs und der Oberfläche, Lua-KIs | MIT |
| Dear ImGui | zeichnet Formen und Texte der Menüs und Fenster sowie die Entwicklerwerkzeuge | MIT |
| AMD FidelityFX | FSR-Hochskalierung und Kantenglättung | MIT |
| AMD FSR API headers | verbinden wkbais FSR-4-Plugin mit AMDs Dateien | MIT |
| ENet | Spiel im Netzwerk | MIT |
| MD4C, lunasvg | die Seiten und Schaubilder dieser Hilfe | MIT |

Die beiden LGPL-Bibliotheken sind eigene DLL-Dateien und lassen sich deshalb durch andere Builds derselben Version ersetzen.

**Nicht Teil von wkbai:** AMDs signierte FSR-4-Dateien, die du selbst hinzufügen kannst ([AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)); das Plugin von wkbai, das sie benutzt, ist wkbais eigener Code unter der MIT-Lizenz. Der Spieleserver Nakama, den du für Onlinespiele betreiben kannst, ist ein eigenständiges Programm von Heroic Labs unter der Apache-2.0-Lizenz ([einen Nakama-Server betreiben](multiplayer/nakama-server.md)).

## Mitwirkende <!-- #credits -->

Der Bildschirm [Mitwirkende](ui/frontend/credits.md) im Hauptmenü zeigt die Menschen, die *Warrior Kings: Battles* gemacht haben, und danach die von wkbai.
