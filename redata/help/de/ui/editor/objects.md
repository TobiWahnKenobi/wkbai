---
title: Objekte
order: 40
translation-of: 731d3806e827
---

# Objekte <!-- #objects -->

Der Modus **Objekte** stellt Dinge auf die Karte: Gebäude, Einheiten, Bäume, Stein- und Goldvorkommen, Requisiten und Markierungen. Er hat zwei Werkzeuge, **Platzieren** und **Auswählen, bewegen, drehen**.

![Der Modus „Objekte“, ein Gutshof wird platziert](shot:editor-objects)

## Platzieren <!-- #place -->

Wähle, was du platzieren willst und wem es gehört, dann klicke auf den Boden. Jeder Klick platziert eines.

### Klasse <!-- #class -->

Die Art des Objekts:

- **Gebäude:** Gutshöfe, Häuser, Kasernen, Mauern, Türme ... Sie stehen fertig da, nicht als Baustellen.
- **Figuren:** Bauern, Soldaten, Schiffe, Tiere.
- **Vorkommen (Bäume ...):** Dinge, die Güter enthalten: Bäume, Stein- und Goldvorkommen.
- **Requisiten:** Landschaft und Dekoration.
- **Markierungen:** Marken auf der Karte, die KI und Skripte des Spiels verwenden.

### Spieler <!-- #player -->

Der Besitzer des neuen Objekts. Alle Spieler der Karte stehen zur Wahl, auch der „Neutral Player“ (neutraler Spieler).

- **Starteinheiten und Startgebäude** gehören dem Spieler, der mit ihnen beginnt.
- **Tiere** gehören auf den Karten des Spiels dem „Neutral Player“.
- **Bäume und Vorkommen:** Wem sie auf der Ausgangskarte gehören, siehst du so: Wähle bei eingeschaltetem Entwicklermodus eines aus ([unten](#select-move-turn)) und sieh dir seinen **Besitzer** an.

### Blickrichtung <!-- #facing -->

Wohin das neue Objekt blickt, von -180° bis 180°. Mit **R** und **Umschalt+R** kannst du es nach dem Platzieren weiterdrehen ([Drehen](#turning)).

### Filter <!-- #filter -->

Tippe einen Teil eines Namens, um die Liste zu kürzen: „manor“, „peasant“, „tree“, „gold“, „stone“. Groß- und Kleinschreibung spielt keine Rolle.

### Die Typenliste <!-- #the-type-list -->

Alle Objekttypen der gewählten Klasse in den Spieldaten, mit ihrem Namen aus den Daten des Spiels. Klicke einen an; er bleibt gewählt, bis du einen anderen wählst.

## Auswählen, bewegen, drehen <!-- #select-move-turn -->

Wähle Objekte aus wie im Spiel: Klicke eines an oder ziehe einen Rahmen. „3 ausgewählt“ sagt dir, wie viele es sind. Dann nimm die Schaltflächen oder die Tasten unten.

**Was du auswählen kannst:** wie im Spiel nur deine eigenen Einheiten und Gebäude, also die des Spielers, der du im Editor bist. Um Objekte von jedem auszuwählen, auch Bäume und Vorkommen, öffne den Debugger (**F2**) und setze in seinem Fenster *Client-Oberfläche: Fehlersuche* ein Häkchen bei **Entwicklermodus** ([Entwicklerwerkzeuge](../../controls/developer-tools.md#debugger-f2)).

### Bewegen (G) <!-- #move-g -->

Die Auswahl folgt der Maus, jedes Objekt behält seinen Platz in der Gruppe. Ein Linksklick setzt sie dort ab; ein Rechtsklick stellt sie dorthin zurück, wo sie war.

### Drehen <!-- #turning -->

- **+15 drehen (R)** und **-15 drehen (Umschalt+R)** drehen jedes ausgewählte Objekt um 15° um seine eigene Mitte.
- **+90 drehen** und **-90 drehen** drehen es um ein Viertel.

Die Grundfläche eines Gebäudes dreht sich mit.

### Entfernen (Entf) <!-- #remove-delete -->

Entfernt die ausgewählten Objekte von der Karte. **Entf** tut dasselbe in jedem Modus. „Rückgängig“ bringt sie mit Typ, Besitzer, Platz und Blickrichtung zurück; ihre Eigenschaften und Befehle bleiben nicht erhalten.

## Angaben zum Objekt <!-- #properties -->

Ist genau ein Objekt ausgewählt, stehen seine Angaben unter den Schaltflächen: Nummer und Typ, dann:

### Name <!-- #name -->

Der eigene Name des Objekts. Die meisten Objekte haben keinen.

### Besitzer <!-- #owner -->

Der Spieler, dem es gehört. Wähle einen anderen, um es zu verschenken: Ein Gebäude, das du einem anderen Spieler gibst, gehört ihm von Anfang an.

### Eigenschaften <!-- #items -->

Die Werte des Objekts, etwa das Holz in einem Baum oder das Gold in einem Vorkommen. Jede hat ein Feld mit ihrem Wert; **x** entfernt sie.

- **Eigenschaftsfilter** kürzt die Liste **Neue Eigenschaft**.
- **Neue Eigenschaft** und **Hinzufügen** geben dem Objekt eine Eigenschaft aus der Liste der Spieldaten, mit dem Wert 1. Ändere den Wert danach.

Jede Änderung gilt sofort. Die Änderung eines Feldes wird ein Schritt beim Rückgängigmachen, sobald du das Feld verlässt.

## Tipps <!-- #tips -->

- **Eine Startposition** besteht aus dem Gutshof eines Spielers und ein paar Bauern. Siehe [Startpositionen](make-a-map.md#7-set-up-the-start-positions).
- **Rohstoffe:** Setze in die Nähe jedes Starts Bäume für Holz und in Reichweite Stein- und Goldvorkommen. Beachte, dass die Einstellung [Zufällige Rohstoffe](../frontend/skirmish/settings.md#randomise-resource) in der Lobby (Voreinstellung „Mittel“) die Stein- und Goldvorkommen der Karte entfernt und neue verstreut. Nur „Aus“ behält deine. Bäume ändern sich nie. Siehe [Rohstoffe](../../mechanics/resources.md).
- **Gerechte Karten:** Gib jedem Start dieselben Rohstoffe in denselben Entfernungen.
