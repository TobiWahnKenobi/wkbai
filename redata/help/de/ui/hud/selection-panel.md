---
title: Auswahlanzeige
order: 30
translation-of: 23a471581f1c
---

# Auswahlanzeige <!-- #selection-panel -->

![Die Auswahlanzeige mit einem ausgewählten Speerkämpfer](shot:hud-selection-panel-soldier)

Die runde Anzeige in der linken unteren Ecke zeigt die **zuerst ausgewählte** Einheit oder das zuerst ausgewählte Gebäude. Eine eigene Formation füllt das Fenster wie im Originalspiel mit der [Formationsanzeige](command-panel.md#formation-buttons) und ihren vier Aufstellungen; dazu erscheint nur die Zeile der Formation [über der Anzeige](#over-the-panel). In einer Wiederholung, wo die Formationsanzeige keine Befehle annimmt, und bei der Formation eines anderen Spielers zeigt eine Formation aus nur einem Typ eines ihrer Mitglieder (sein Bild, seine Trefferpunkte und Werte), eine Formation aus mehreren Typen je eine Figur pro Typ, nebeneinander und überlappend, jede dreht sich. Ist nichts ausgewählt, zeigt sie, **was unter der Maus ist**, eigen oder feindlich. So kannst du einen feindlichen Soldaten einschätzen, indem du auf ihn zeigst.

Die [Befehlsschaltflächen](command-panel.md#knuckle-buttons) der Auswahl sitzen rund um den Rand der Anzeige.

## Das Porträt <!-- #the-portrait -->

Das Fenster der Anzeige zeigt die Einheit oder das Gebäude als kleines 3D-Modell, das sich in der Mitte der Glasrose langsam dreht (einmal in 12 Sekunden). Ein Soldat ist nach seinem Körper ausgerichtet, damit ein langer Speer oder ein Banner ihn nicht zur Seite schiebt. Das Fenster selbst ist als Buntglas gezeichnet.

> wkbai: Porträt und Glas brauchen die verbesserte Grafik; mit dem einfachen Renderer zeigt das Fenster nur das Bild der Anzeige.

## Trefferpunkte <!-- #hit-points -->

Unter dem Herz: **Trefferpunkte jetzt / höchstens**, zum Beispiel „45/60“. Bei einem Gebäude ist das seine Festigkeit, die sinkt, wenn es beschädigt wird und brennt.

## Name, Alter und besiegte Gegner <!-- #name-age-and-kills -->

wkbai gibt den Soldaten, deren Geschichte es festhält, Namen:

- **Der Name** steht unter dem Bild der Einheit im Fenster, mit einem Schatten, damit er auf dem Glas lesbar ist. Bei einem **Helden** steht er in Gold, darunter „geboren als ...“ mit seinem Geburtsnamen;
- unter den Trefferpunkten stehen **sein Alter und seine besiegten Gegner**: „Alter: 4:12, 7 getötet +2“. Das Alter zählt in Spielminuten, mit Tag und Nacht in Tagen, mit Jahreszeiten in Jahren (ab 25). „+2“ zählt die Gebäude, die er zerstört hat.

Das Alter ist immer das ganze Alter der Einheit: Ein Spielstand behält es. Eine Einheit aus einem Spielstand aus der Zeit, bevor wkbai diese Geschichten festhielt, gilt als zu Beginn des Spiels geboren.

Bauern haben keine Geschichte. Siehe [Einheitengeschichte und Helden](help:mechanic/unit-history).

## Erfahrung <!-- #experience -->

Die Erfahrung eines Soldaten füllt einen **Bogen aus 16 leuchtenden Abschnitten** rechts um das Fenster. Jeder Abschnitt steht für ein Sechzehntel der größten Erfahrung, die er sammeln kann.

## Die Wertezeilen <!-- #the-stat-rows -->

Die Zeilen links, jeweils ein Symbol und eine Zahl, hängen davon ab, was zu sehen ist:

| Zu sehen | Zeilen |
|---|---|
| **Ein Soldat** | Schild: seine vordere Rüstung. Schwert: sein Nahkampfschaden (fehlt bei reinen Schützen). Bogen: sein Geschossschaden, wenn er einen hat. |
| **Ein Kaufmann** | Handelswaren und Gold, die er bei sich hat. |
| **Ein Bauer oder ein Karren** | Nahrung, Material, Gold und Stein in seiner Last. |
| **Ein Gebäude** | Nur Trefferpunkte. |

**Verbesserungen:** Wo deine Rüstungs- oder Waffenforschung den Wert eines Soldaten erhöht, zeigt die Zahl ihren Anteil: „8+2“ heißt 8 eigene und 2 aus der Verbesserung.

## Über der Anzeige <!-- #over-the-panel -->

Eine kurze Zeile direkt über der Anzeige:

- **eine Formation** (oder eines ihrer Mitglieder): „Formation: 212 getötet · berühmt: Sigurd der Tapfere“;
- **mehrere ausgewählte Einheiten:** die mit den meisten besiegten Gegnern, „Beste Einheit: Sigurd der Tapfere, 64 getötet“.

## Was sie nicht zeigt <!-- #what-it-doesnt-show -->

Bei einem verkleideten Feind (einem Spion, der wie einer deiner Bauern gekleidet ist) zeigt sie nichts: Sonst würde sie ihn verraten.

![Die Anzeige mit einem Bauern, der Holz trägt](shot:hud-selection-panel-peasant)
