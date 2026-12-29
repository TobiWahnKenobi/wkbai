---
title: Der Spielbildschirm
order: 10
translation-of: b824286c97cd
---

# Der Spielbildschirm <!-- #the-in-game-screen -->

![Der ganze Bildschirm in einem Gefecht, ein Bauer ist ausgewählt](shot:hud-overview)

Das Schlachtfeld füllt das Fenster. Die Oberfläche sitzt an den Rändern, damit die Mitte für die Sicht frei bleibt.

## Die Teile <!-- #the-parts -->

| Wo | Was | Seite |
|---|---|---|
| Am oberen Rand | **Die obere Leiste.** Links: Einstellungen, Missionsziele, Weltdiplomatie, Diplomatie und Tribute. Rechts: deine Farbe, Bevölkerung, Nahrung, Material und Gold. | [Obere Leiste](top-bar.md) |
| Unter der oberen Leiste, links | **Die Tempozeile:** das Spieltempo oder „Pause“. | [Obere Leiste](top-bar.md#game-speed-line) |
| Unter der oberen Leiste, rechts | **Die Wetterzeile:** Tageszeit, Jahreszeit, Wetter und Temperatur, wenn sie eingeschaltet sind. | [Obere Leiste](top-bar.md#weather-line) |
| Oben rechts, unter den Rohstoffen | **Der Windmesser:** woher der Wind kommt und wie stark er ist, wenn das Spiel Wind hat. | [Obere Leiste](top-bar.md#wind-gauge) |
| Unter der oberen Leiste, Mitte | **Hinweise:** Neues aus der Diplomatie und Tribute, in der Farbe des betreffenden Spielers. | [Chat und Hinweise](chat.md#notices) |
| Oben links | **Das Baumenü** (ein Baumeister ist ausgewählt) oder **die Schaltflächen für Ausbildung und Forschung** (ein Gebäude ist ausgewählt). | [Befehlsschaltflächen](command-panel.md) |
| Unten links | **Die Auswahlanzeige:** Die ausgewählte Einheit oder das Gebäude dreht sich in ihrem Fenster, dazu Trefferpunkte, Name und Werte, und rund um den Rand die Befehlsschaltflächen. | [Auswahlanzeige](selection-panel.md) |
| Unten links, in der Auswahlanzeige | **Die Formationsanzeige** (eine Formation ist ausgewählt). | [Befehlsschaltflächen](command-panel.md#formation-buttons) |
| Unten rechts | **Die Minikarte** mit ihren vier Schaltflächen und darüber die Röhren der **Bauernübersicht**. | [Minikarte](minimap.md), [Bauernübersicht](peasant-activity.md) |
| Links, ein Zehntel von oben | **Chatzeilen** (Mehrspieler). | [Chat und Hinweise](chat.md) |
| Auf dem Schlachtfeld | Lebensringe, Lebensbalken der Gebäude, Heldennamen, Reichweitenkreise, Befehlsflaggen. | [Auf dem Schlachtfeld](world-markers.md) |
| Überall | **Fenster:** Spieltexte und Einsatzbesprechungen, Missionsziele, die Diplomatiefenster, Statistik und Zeitleiste. | [Textfenster](text-windows.md), [Diplomatiefenster](diplomacy-window.md), [Statistik und Zeitleiste](chronicle.md) |

Auch der Mauszeiger selbst ändert sich, je nachdem, was ein Rechtsklick bewirken würde: siehe [Mauszeiger](cursors.md).

## Tooltips <!-- #tooltips -->

Halte die Maus einen Moment über eine Schaltfläche, und ein Tooltip nennt ihren Namen. Befehlsschaltflächen sagen, warum sie gerade nicht verfügbar sind (zum Beispiel „nicht genug Gold“), mit den Worten der Spieldaten.

## Die Oberfläche ausblenden <!-- #hiding-the-interface -->

**F3** (Tastenbefehl [Oberfläche ein- oder ausblenden](../../controls/keys.md#windows-and-tools)) blendet die obere Leiste, beide unteren Anzeigen, die Minikarte, die Befehlsschaltflächen, die Lebensbalken und die Heldennamen aus. Drücke die Taste noch einmal, um sie zurückzuholen. Offene Fenster, etwa die Statistik, bleiben stehen. Nützlich für Bildschirmfotos oder um einer Schlacht zuzusehen.

## Wenn die Oberfläche gesperrt ist <!-- #when-the-interface-is-locked -->

In manchen Szenen von Kampagne und Tutorial (einer Einleitung, einem Schluss) schaltet das Skript des Levels die Oberfläche ab:

- Die obere Leiste und die Anzeigen sind weg;
- das Spiel nimmt keine Klicks und keine Tasten an, du kannst also nichts auswählen, keine Befehle geben und die Kamera nicht bewegen;
- **Esc** öffnet weiterhin das Spielmenü, und das Fenster der Szene nimmt weiterhin Klicks an, sodass seine OK-Schaltfläche die Oberfläche zurückbringt.

Eine Aufzeichnung ist nie gesperrt.

## Bilder pro Sekunde <!-- #frames-per-second -->

Ist **FPS anzeigen** an ([Option](help:option/showFps)), zeigt ein kleines dunkles Feld unter der Tempozeile die Bildrate und die Bildzeit („60 FPS 16,40 ms (p99 18,20)“). Die zweite Zahl ist die mittlere Zeit pro Bild; p99 ist die Zeit der langsamsten Bilder.

## Agentensteuerung <!-- #agent-control -->

Hat ein Spieler die Agentensteuerung eingeschaltet, sehen alle Spieler oben in der Mitte ein goldenes Banner: „[AGENT] Agentensteuerung aktiv für:“ und die Namen. Siehe [Entwickler- und Cheat-Werkzeuge](../../controls/developer-tools.md#agent-control).

## Bildschirmgröße <!-- #screen-size -->

Die Oberfläche ist für ein Fenster von mindestens 1024 Pixeln Breite ausgelegt. In einem schmaleren Fenster schrumpft die obere Leiste, bis sie passt. **Größe der Oberfläche** in den Optionen vergrößert oder verkleinert die gesamte Oberfläche für hochauflösende Bildschirme.

> wkbai: Die Aufteilung des Originals bleibt erhalten, mit eigenen Ergänzungen von wkbai: Tempo- und Wetterzeile, die Namen der Einheiten und die Zahl ihrer besiegten Gegner, das sich drehende Porträt, die Lebensbalken der Gebäude und die farbigen Zahlen der Bauernübersicht.
