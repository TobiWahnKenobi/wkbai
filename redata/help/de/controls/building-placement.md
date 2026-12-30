---
title: Gebäude platzieren
order: 60
translation-of: dbfdfb4d87b3
---

# Gebäude platzieren <!-- #placing-buildings -->

![Eine Kaserne wird platziert: der grüne Grundriss und ihr Reichweitenring](shot:controls-placement-valid)

## So fängst du an <!-- #starting -->

Wähle einen oder mehrere Bauern (oder andere Einheiten, die bauen können) aus und klicke im [Baumenü](../ui/hud/command-panel.md#build-menu) oben links auf ein Gebäude.

## Die Vorschau <!-- #the-preview -->

Das Gebäude folgt der Maus über den Boden, ausgerichtet an den 5 m großen Feldern der Karte, und zwar so, **wie es fertig aussehen wird**:

- **grün:** Hier kann es stehen;
- **rot:** Hier geht es nicht;
- **Quadrate am Boden:** eins für jedes Feld, das es bedeckt, jedes für sich grün oder rot, damit du siehst, welche Felder im Weg sind;
- **Reichweitenringe:** Manche Gebäude zeigen, wie weit sie wirken.

## Drehen <!-- #turning-it -->

- **[** dreht es um eine Vierteldrehung in die eine Richtung, **]** in die andere.
- Das sind die beiden Tasten rechts vom P, wie auch immer sie auf deiner Tastatur beschriftet sind (Ü und + auf einer deutschen Tastatur).
- Wählst du ein neues Gebäude, ist es wieder ungedreht. Tastenaktionen: [Zu platzierendes Gebäude drehen](keys.md#selection-and-orders).

## Platzieren <!-- #placing-it -->

- **Rechtsklick:** Das Fundament wird gesetzt, und die ausgewählten Bauleute gehen hin und bauen.
- **Umschalt + Rechtsklick:** Die Bauleute hängen es an ihre Warteschlange an, und du platzierst weiter: Noch ein Rechtsklick setzt das nächste gleiche Gebäude.
- **Strg + Rechtsklick:** Sie bauen es zuerst, und auch hier platzierst du weiter.
- **Linksklick:** Platzieren abbrechen, ohne zu bauen.

## Warum es dort nicht geht <!-- #why-it-cant-go-there -->

![Eine rote Vorschau mit dem Kasten „Hier kann nicht gebaut werden“](shot:controls-placement-refused)

Geht es nicht, sagt ein dunkelroter Kasten unter dem Mauszeiger mit den Worten des Spiels, warum:

- der Platz ist besetzt (ein anderes Gebäude, ein Baum, eine Einheit im Weg);
- der Boden ist ungeeignet (Wasser zum Beispiel) oder zu steil;
- es überlappt ein Nachbargebäude;
- es muss **an eine Stadt anschließen**: Städtische Gebäude gehören in die Stadt um deinen Gutshof, Bergfried, deine Burg oder deinen Palast oder direkt an ihre Mauern;
- es muss **Abstand zu jeder Stadt** haben (ein neues Dorfzentrum);
- eine neue Mauer würde ein Torhaus kreuzen, oder ein ländliches Gebäude läge am Ende innerhalb der Mauern.

## Bauernhöfe und fruchtbarer Boden <!-- #farms-and-fertile-soil -->

Während du einen Bauernhof platzierst, bewertet ein Tooltip den Boden darunter: karg, normal oder fruchtbar, dazu die Fruchtbarkeit in Prozent (von 50 bis 150 %). Siehe [Ackerbau](help:mechanic/farming).

## Eine Mauer ziehen <!-- #laying-a-wall -->

Eine Mauer (Palisade, Befestigte Mauer, Zinnenmauer, Wallmauer) legst du durch Ziehen an:

- **Halte die rechte Maustaste** dort gedrückt, wo die Mauer beginnt, ziehe bis zu ihrem Ende und lass los.
- **Gerade:** Ziehst du entlang einer Reihe oder Spalte von Feldern, entsteht ein gerades Stück.
- **Mit Ecke:** Weichst du beim Ziehen von dieser Linie ab, knickt die Mauer einmal im rechten Winkel ab. Das erste Stück verläuft entlang der längeren Richtung, an der Biegung steht ein Eckstück, und das zweite Stück führt bis zu dem Feld unter dem Mauszeiger.
- **Die Vorschau** zeigt jedes Mauerstück, auch die Ecke, jeweils grün oder rot. Ein rotes Stück wird nicht gesetzt, die anderen schon.
- **Die Bauleute** nehmen sich die Stücke der Reihe nach vor, vom Anfang über die Ecke bis zum Ende. Umschalt und Strg wirken wie bei jedem anderen Gebäude.

## Mauern um eine Stadt <!-- #walls-round-a-city -->

Lässt ein städtisches Gebäude eine Stadt wachsen, zeigt die Vorschau auf grünen Feldern die Bannerstangen des neuen Palisadenstücks darum herum. Alte Mauern, die dann innerhalb der Stadt lägen, verschwinden aus der Vorschau: Sie werden abgerissen.

## Ein Torhaus in einer Mauer <!-- #a-gatehouse-in-a-wall -->

Ein Torhaus wird wie im Original in eine Mauer eingebaut:

- **Zeige auf deine Mauer.** Führe das Torhaus über ein gerades Stück deiner eigenen Mauer. Die Vorschau springt auf das Mauerstück unter dem Mauszeiger, auch wenn der Punkt am Boden ein oder zwei Felder dahinter liegt, und richtet das Torhaus an der Mauer aus.
- **Setze es.** Die Mauerstücke darunter verschwinden aus der Vorschau; sobald es steht, sind sie weg, und die Mauer schließt an beiden Seiten an das Torhaus an.
- **Wo es nicht geht:** auf einer Mauerecke, auf einem anderen Torhaus, quer über einer Reihe von Mauerfundamenten oder auf einer fremden Mauer.

> wkbai: Vorschau, Quadrate, Hinweiskasten und Vierteldrehungen folgen dem Original. Dass eine Mauer beim Ziehen einmal im rechten Winkel abknickt, stammt von wkbai. Die Regeln für Städte sind die des Originals, aus dessen Code gelesen.
