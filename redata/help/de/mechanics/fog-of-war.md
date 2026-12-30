---
title: Kriegsnebel und Sicht
order: 120
translation-of: b353353108ee
---

# Kriegsnebel und Sicht <!-- #fog-of-war-and-sight -->

Du siehst nur, was deine Einheiten und Gebäude sehen. Alles andere auf der Karte ist dunkler, und feindliche Einheiten dort sind verborgen, auf der Karte und auf der Minikarte.

## Was verborgen ist <!-- #what-is-hidden -->

- **Feindliche Einheiten** (und ihre Pfeile und Schüsse) außerhalb deiner Sicht werden nicht gezeigt.
- **Feindliche Gebäude** erscheinen erst, wenn du sie gesehen hast, und dann so, **wie du sie zuletzt gesehen hast**: Ein Gebäude, das außer Sicht zerstört wurde, bleibt auf deiner Karte, bis du wieder hinschaust. Neutrale Gebäude, die zur Karte gehören, sind immer zu sehen.
- **Bäume** siehst du so, wie du sie zuletzt gesehen hast (siehe unten).
- **Der Boden** selbst wird immer gezeichnet, nur dunkler.
- **Die Einheiten deiner Verbündeten** sind immer zu sehen, erhellen dir die Karte aber nicht, wenn sie ihre Sicht nicht mit dir teilen (siehe unten).

## Bäume <!-- #trees -->

Zu Beginn kennst du jeden Baum auf der Karte. Danach siehst du eine Veränderung an einem Baum nur dort, wo du oder ein Verbündeter, der seine Sicht mit dir teilt, ihn sehen kann:

- **Außer Sicht gefällt, aufgebraucht oder entfernt:** Er steht auf der Karte und der Minikarte weiter da, bis du seinen Boden wieder siehst.
- **Außer Sicht neu oder nachgewachsen:** Er erscheint erst, wenn du ihn siehst.
- Ein Baum im Nebel fällt ohne Geräusch und ohne Effekte.

Die Holzfäller eines Feindes können also einen Wald hinter dem Nebel abholzen, ohne dass deine Karte es zeigt. Was du über die Bäume weißt, wird im Spielstand gespeichert. Im Mehrspieler bleibt das Gedächtnis eines Gastes auf dessen Computer und wird nicht gespeichert.

## Wie weit eine Einheit sieht <!-- #how-far-a-unit-sees -->

- Jeder Typ hat eine **Sichtweite** (ein Bauer 7, also 35 m; viele Soldaten mehr). Sie wird in Feldern von 5 m gezählt, in allen drei Richtungen.
- **Höhe.** Jeder Meter, den eine Einheit über dem tiefsten Punkt der Karte steht, gibt 0,6 m Sicht dazu. Ein Späher auf einem Hügel in 50 m Höhe sieht 30 m weiter als einer im Tal. Gebäude gewinnen ebenso.
- **Die Schussweite ist die Sichtweite.** Ein Bogenschütze schießt so weit, wie er sieht; hoher Boden verlängert also auch seine Reichweite ([Kampf](combat.md#missiles)).
- **Nacht und Wetter** (nur in wkbai, wenn die Lobby sie einschaltet) verkürzen sie fern vom Licht: nachts je nach Mond und Wolken auf 0,40 bis 0,70 ([Sicht bei Nacht](day-night.md#night-sight)), im Nebel auf 0,6, im Schneesturm auf die Hälfte ([Sicht bei schlechtem Wetter](seasons-weather.md#sight-in-bad-weather)). Sind die [Nebelarten](seasons-weather.md#the-kinds-of-fog) der Lobby an, lässt der dichteste Nebel nur 0,25 übrig, und ein Nebel kann auch nur in einem Teil der Karte liegen und die Sicht nur dort verkürzen.
- Einige Kräfte und Gebäude ändern die Sicht: die Forschung des Observatoriums, die Taten Gottes *Visionen* und *Blindheit* und andere, die auf ihren Seiten stehen.

## Verbündete <!-- #allies -->

- Ist in der Lobby **Teamaufklärung** an, sehen Verbündete von Anfang an, was die anderen sehen.
- Sonst teilt ein Spieler seine Sicht mit seinen Verbündeten, sobald er die Forschung [Gemeinsame Sicht](../upgrades/reconnaissance.md) (im Handelsposten) hat.

## Kurzes Aufdecken <!-- #brief-reveals -->

Manche Ereignisse zeigen dir den Feind für einen Augenblick, sogar im Nebel:

- Eine Einheit, die von einem Geschoss getroffen wird, sieht den Schützen etwa 3 Sekunden lang.
- Artillerie, die dich beschießt, und die Tat Gottes eines Priesters gegen dich werden 10 Sekunden lang rund um den Urheber gezeigt.
- [Infanterie ausspionieren](../commands/spy-on-infantry.md) eines Spions deckt die Truppen des Feindes 10 Sekunden lang auf.

## Einstellungen <!-- #settings -->

- **Ohne Kriegsnebel** (Lobby) zeigt allen das ganze Spiel lang die ganze Karte. Standardmäßig ist das aus. In der Kampagne ist der Nebel immer da.
- **Ist das Spiel für dich zu Ende** (gewonnen oder verloren), während andere noch spielen, hebt sich der Nebel, und du siehst alles. Chatten kannst du dann nur noch mit anderen Zuschauenden.
- **Aufzeichnungen und Zuschauer** sehen die ganze Karte.

![Dasselbe Tal, gesehen von einem Späher auf einem Hügel und von einem darunter](shot:mech-fog-hill-scout)

> **wkbai.** Frühere Versionen von wkbai zeigten jeden Baum im Nebel so, wie er wirklich war. Wie dunkel der Nebel im Original genau ist, wurde nicht aus seinen Dateien gelesen; der Wert von wkbai ist nach Bildschirmfotos geschätzt.
