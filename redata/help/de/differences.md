---
title: wkbai und das Originalspiel
order: 5
translation-of: 24d6123b356e
---

# wkbai und das Originalspiel <!-- #wkbai-and-the-original-game -->

wkbai spielt *Warrior Kings: Battles* mit einer neuen Engine. Das Spiel selbst, seine Karten, Einheiten, Gebäude und Regeln, kommt aus deinem Exemplar. Diese Seite fasst zusammen, was gleich bleibt, was wkbai hinzufügt und wo es noch abweicht. Jeder Punkt führt zu seiner Seite; dort sind wkbais eigene Zutaten mit einem Hinweis „wkbai“ gekennzeichnet.

## Was gleich bleibt <!-- #what-stays-the-same -->

- **Die Regeln.** wkbai führt die eigenen Skripte des Spiels aus (die Spieldaten): Kosten, Trefferpunkte, Schaden, Forschung, Gesinnung, die Kingmaker-Skripte der Computergeneräle und die Siegbedingungen. Einige Korrekturen liegen als Patches neben den Spieldaten ([Mods](mechanics/mods.md#what-a-mod-can-change)).
- **Die Spielarten:** Gefechte im Standard- und im Walhalla-Modus, Königsfigur, der [Kingmaker-Feldzug](mechanics/campaign.md), die [Tutorials](ui/frontend/tutorial.md) und Mehrspieler.
- **Die Oberfläche:** Aufteilung, Menüs, Schaltflächen, Mauszeiger und Fenster des Originals ([der Spielbildschirm](ui/hud/index.md)).
- **Die Tasten des Originals** als Voreinstellung ([Tasten](controls/keys.md)).
- **Spielstände** werden im Format des Originals gespeichert, und Spielstände des Originals lassen sich laden ([Spielstände und Wiederholungen](mechanics/saves-and-replays.md)).
- **Mods** für das Original, etwa WKB Plus, werden so geladen wie dort ([der Bildschirm „Mods“](ui/frontend/mods.md)).
- **Ohne wkbais Zusätze** (keine Jahreszeiten, kein Tag und keine Nacht, Grafikeinstellungen des Originals) spielt sich eine Partie wie im Original.

## Was wkbai hinzufügt <!-- #what-wkbai-adds -->

**Grafik**

- Direct3D 12 oder Vulkan, jede Fenstergröße, hochauflösende Bildschirme ([System](options/system.md)).
- Sicht über die ganze Karte, Land jenseits des Kartenrands, neues Wasser, strömende Flüsse und Wasserfälle, gerade Klippen schräg durch das Raster auf wkbais eigenen Karten ([schräge Klippen](ui/editor/map-format.md#cliffs-across-the-diagonal)), Wolken, Gras, Schatten, Licht von Feuern und vom Himmel, Raytracing, Kantenglättung und Hochskalierung ([Grafik](options/graphics/index.md)).

**Die Welt**

- [Tag und Nacht](mechanics/day-night.md) sowie [Jahreszeiten und Wetter](mechanics/seasons-weather.md): Schnee, Regen, Überschwemmungen, zugefrorene Flüsse, Blitze und Waldbrände; Bauern, die nachts schlafen und im Winter drinnen bleiben ([Bauern bei Nacht und im Winter](mechanics/peasant-lodging.md)); Regen, der brennende Gebäude löscht; [Flussströmungen](mechanics/water-and-currents.md), die Einheiten mitreißen und schwimmen lassen. All das ist aus, bis du es in der Lobby einschaltest. Mit den Jahreszeiten hat jede Karte ein [Klima](mechanics/climate.md), das sich aus Breitengrad und Land ergibt: von ozeanisch bis subarktisch, Wüste, Monsun oder die jährliche Flut einer Flussoase.
- [Wind](ui/frontend/skirmish/wind.md), der Wolken, Regen, Rauch, Wellen, Bäume und Gras bewegt, das Meer aufwühlt, Waldbrände anfacht, Einheiten auskühlt und Boote schneller oder langsamer macht. Er ist zu Beginn eingeschaltet; sein Reiter in der Lobby schaltet ihn aus.
- [Ebbe und Flut](mechanics/tides.md) auf dem offenen Meer: Watt, das bei Niedrigwasser frei liegt, Einheiten, denen die Flut den Weg abschneidet, Boote, die auf Grund laufen. Zu Beginn eingeschaltet, im selben Reiter.
- Der Kriegsnebel merkt sich die Bäume so, wie du sie zuletzt gesehen hast ([Kriegsnebel](mechanics/fog-of-war.md#trees)).

**Spielen**

- Jede Taste lässt sich ändern, und jede Aktion hat zwei Tasten ([Tastatur](options/controls/keyboard.md)).
- Größere Partien: bis zu 10.000 Leute je Spieler ([Bevölkerungsgrenze](ui/frontend/skirmish/settings.md#population-limit)) und eine schnelle Wegsuche, damit auch Partien mit acht Spielern flüssig bleiben.
- Jedes Spieltempo: Jeder Tastendruck halbiert oder verdoppelt es ([obere Leiste](ui/hud/top-bar.md)).
- [Werdegang der Einheiten und Helden](mechanics/unit-history.md), [Statistik und Zeitleiste](ui/hud/chronicle.md), Lebensbalken an Gebäuden und Heldennamen.
- [Aufzeichnungen und Wiederholungen](ui/hud/replay-controls.md) ganzer Partien, mit einem Fortschrittsbalken, der die Schlachten zeigt.

**Gegner**

- Neue Möglichkeiten für die Computergeneräle: Aggressive KI, die Ministerien-KI und Lua-KIs ([Computergegner](mechanics/ai-opponents.md)).
- [Agentensteuerung](options/agent-control.md): Ein Programm auf deinem Computer darf an deiner Stelle spielen, für alle sichtbar.

**Menüs und Werkzeuge**

- Ein [Bildschirm „Mods“](ui/frontend/mods.md) mit eigener Ladereihenfolge, ein [Karteneditor](ui/frontend/map-editor.md), der [KI-General-Editor](ui/frontend/general-editor.md) und diese Hilfe.
- [Ein eigenes Kartenformat](ui/editor/map-format.md): Kartenordner, die die Handarbeit des Kartenbauers bewahren, mit beliebig vielen Seen und Fließgeschwindigkeiten; dazu Werkzeuge, die Karten des Originals importieren, auflisten, was auf eine Karte passt, und eine Karte beschreiben, und ein Server für KI-Assistenten, die Karten entwerfen.
- [Viele weitere Optionen](options/index.md).
- Mehrspieler mit eigenem Netzwerkspiel, einer Spieleliste im lokalen Netzwerk, Passwörtern, Zuschauern, Beitritt zu laufenden Partien und einer KI, die Spieler ersetzt, die gehen ([Mehrspieler](mechanics/multiplayer.md)).

## Noch nicht wie im Original <!-- #not-yet-as-in-the-original -->

An wkbai wird noch gearbeitet. In dieser Version gilt:

- **Onlinespiel:** GameSpy, den Dienst des Originals, gibt es nicht mehr. wkbai hat sein eigenes Netzwerkspiel und kann nicht mit dem Originalspiel zusammen spielen ([Mehrspieler](mechanics/multiplayer.md)).
- **Cheatcodes:** Die Codes, die man im Original in den Chat tippt, gibt es nicht. Dafür hat wkbai einen Cheat-Modus in der Gefechtslobby ([Cheat-Modus](ui/frontend/skirmish/weather.md#cheat-mode)).
- **Feldzüge** speichert wkbai in eigenen Dateien: Die Feldzugprofile des Originals lassen sich nicht laden ([Kampagne](ui/frontend/campaign.md)).
- **Bewegung:** Für alle Landeinheiten gelten dieselben Regeln an Land ([Bewegung und Gelände](mechanics/movement.md)).
- **Kampf:** Geschosse können noch verbündete Einheiten treffen ([Kampf](mechanics/combat.md)).
- **Formationen** verteilen Schaden nicht auf ihre Mitglieder, und eine stehende Formation dreht sich einem Angriff auf ihre Flanke entgegen ([Formationen](mechanics/formations.md)).
- **Stimmen:** Einheiten antworten nicht, wenn du sie auswählst ([Auswählen](controls/selection.md)).
- **Verkleidungen:** Der Tooltip einer verkleideten Einheit verrät, was sie wirklich ist ([Verkleidungen und Spione](mechanics/disguises-and-spies.md)).
- **Spielstände:** Was die KI gerade vorhat, beginnt nach dem Laden von vorn ([Spielstände und Wiederholungen](mechanics/saves-and-replays.md#not-kept-by-a-save)).
- **Voreinstellungen der Lobby:** „Ohne Nebel des Krieges“ ist zu Beginn aus ([Reiter „Einstellungen“](ui/frontend/skirmish/settings.md)).
