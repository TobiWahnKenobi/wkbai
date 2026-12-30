---
title: Befehlsschaltflächen
order: 40
translation-of: 08a21e682363
---

# Befehlsschaltflächen <!-- #command-buttons -->

Was du der Auswahl befehlen kannst, erscheint als quadratische Schaltflächen. Wo sie stehen, hängt davon ab, was ausgewählt ist:

| Ausgewählt | Schaltflächen |
|---|---|
| Einheiten oder eine Formation | Ihre Befehle rund um den [Rand der Auswahlanzeige](#knuckle-buttons). |
| Eine Einheit, die bauen kann (ein Bauer) | Außerdem das [Baumenü](#build-menu) oben links. |
| Ein Gebäude | Seine [Spalten für Ausbildung und Forschung](#train-and-research) oben links, seine übrigen Befehle rund um den Rand. |
| Eine Formation | Außerdem die runde [Formationsanzeige](#formation-buttons) im Fenster der Auswahlanzeige. |

Die Schaltflächen gehören immer zum **ersten** ausgewählten Objekt. Sind mehrere Einheiten ausgewählt, geht der Befehl einer Schaltfläche an jede davon, die ihn kennt.

In einer Aufzeichnung gibt es keine Befehlsschaltflächen: Sie nimmt keine Befehle an.

## Wie eine Schaltfläche aussieht <!-- #how-a-button-looks -->

- **Normal:** Der Befehl ist möglich.
- **Hell:** Die Maus ist darüber; **eingedrückt**, solange du die Maustaste hältst.
- **Grau:** Der Befehl ist gerade nicht möglich (zu wenig Gold, falscher Zeitpunkt, ein Gebäude fehlt). Der Tooltip sagt, warum.
- **Wartend:** Der Befehl ist möglich, aber noch nicht jetzt (etwa ein Zauber, der sich auflädt). Dann zeigt die Schaltfläche ihr eigenes Wartebild.

Der Tooltip ist der Hinweis der Spieldaten zu diesem Befehl: der erste Grund, warum er nicht möglich ist, sonst eine Warnung, sonst das, was er bewirkt.

## Eine Schaltfläche anklicken <!-- #clicking-a-button -->

| Klick | Gewöhnliche Befehle | Ausbilden (in einem Gebäude) | Forschung |
|---|---|---|---|
| **Links** | Sofort ausführen; was die Einheiten gerade taten, entfällt | Eine Einheit mehr ausbilden | Beginnen (oder einreihen) |
| **Umschalt + links** | An die laufenden Befehle anhängen | **Zehn** mehr ausbilden | – |
| **Strg + links** | Zuerst ausführen, dann zu den laufenden Befehlen zurückkehren | – | – |
| **Rechts** | Zurücknehmen: Der Befehl wird abgebrochen | Eine aus der Warteschlange nehmen | Abbrechen |
| **Umschalt + rechts** | – | **Zehn** herausnehmen | – |

Einige Schaltflächen geben nicht sofort einen Befehl:

- **Bauschaltflächen** beginnen das [Platzieren des Gebäudes](../../controls/building-placement.md).
- **Formieren** stellt die ausgewählten Soldaten zu einer neuen [Formation](../../controls/formations.md) auf. Dafür braucht es mindestens 8.

Zauber und Taten Gottes gibst du nur über ihre Schaltflächen: Der Rechtsklick wählt sie nie, sodass der Rechtsklick eines Priesters auf einen Feind keinen Zauber verschwendet.

## Schaltflächen am Rand <!-- #knuckle-buttons -->

Die Befehle der Auswahl sitzen auf den sechs runden Plätzen am Rand der Anzeige unten links: der erste links, dann weiter über den oberen Rand und die rechte Seite hinunter. Ein siebter und alle weiteren setzen sich in einer Reihe rechts vom sechsten fort.

![Befehlsschaltflächen rund um die Auswahlanzeige, ein Speerkämpfer ist ausgewählt](shot:hud-knuckle-buttons)

## Baumenü <!-- #build-menu -->

![Das Baumenü mit dem Reiter „Wirtschaftsgebäude“](shot:hud-build-menu)

Eine Einheit, die bauen kann, bekommt oben links unter der oberen Leiste ein gerahmtes Menü mit drei Reitern am oberen Rand:

- **Militärgebäude:** Kaserne, Ställe, Türme und dergleichen;
- **Gesinnungsgebäude:** die Gebäude deines Glaubens (zivile Gebäude);
- **Wirtschaftsgebäude:** Häuser, Bauernhöfe, Lager und Handel (dieser Reiter ist zu Beginn offen).

Die Gebäude des offenen Reiters stehen in zwei Spalten. Klicke eines an, um es zu [platzieren](../../controls/building-placement.md). Beim nächsten Baumeister ist der Reiter noch so, wie du ihn verlassen hast.

## Ausbilden und Forschen <!-- #train-and-research -->

![Eine Kaserne bildet Speerkämpfer aus, mit Warteschlange und Fortschrittsbalken](shot:hud-train-queue)

Ein ausgewähltes Gebäude zeigt oben links zwei Spalten:

- **links: die Einheiten, die es ausbildet** (die „Spawn“-Befehle);
- **rechts: was es erforscht.**

Auf einer Schaltfläche, für die etwas ansteht:

- **Die Zahl** unten links zeigt, wie viele warten, die gerade entstehende mitgezählt;
- **ein roter Balken** am oberen Rand zeigt, wie weit die laufende ist.

Ausbildungen kommen immer ans Ende der Warteschlange. Kosten und Dauer findest du unter [Ausbildung und Forschung](help:mechanic/training).

### Der Befehl für neue Einheiten <!-- #new-units-order -->

Hat ein Gebäude einen Befehl für die Einheiten, die es hervorbringt (einen Sammelpunkt oder „dort Holz hacken“), erscheint das Bild dieses Befehls in der linken unteren Ecke des Bildschirms. Du gibst ihn, indem du bei ausgewähltem Gebäude mit rechts auf den Boden oder ein Ziel klickst: siehe [Befehle](../../controls/orders.md#a-buildings-new-units).

## Schaltflächen der Formation <!-- #formation-buttons -->

![Die Formationsanzeige in der Auswahlanzeige, eine Linie ist ausgewählt](shot:hud-formation-buttons)

Ist eine Formation ausgewählt, enthält das Fenster der [Auswahlanzeige](selection-panel.md) wie im Originalspiel die Formationsanzeige: eine runde Fläche aus vier Vierteln, von denen jedes seine Aufstellung in Punkten zeigt.

| Viertel | Aufstellung |
|---|---|
| Oben links | **Kolonne**: Punkte in einer senkrechten Reihe |
| Oben rechts | **Linie**: Punkte in einer waagerechten Reihe |
| Unten links | **Keil**: ein Dreieck aus Punkten |
| Unten rechts | **Kreis**: eine Raute aus Punkten |

- Das Viertel der aktuellen Aufstellung ist eingedrückt (heller).
- Zeigst du auf ein Viertel, leuchtet es auf und nennt seine Aufstellung.
- Ein Viertel, dessen Aufstellung gerade nicht möglich ist, ist grau; zeigst du darauf, sagt es, warum (eine Geisterarmee kann ihre Aufstellung nicht ändern).
- Klicke auf ein Viertel, um die Aufstellung der Formation zu ändern; siehe [Formationen](../../controls/formations.md#the-four-shapes).

Die Befehle der Formation (Entlassen, Sturmangriff und die übrigen) bleiben auf den [Schaltflächen am Rand](#knuckle-buttons).
