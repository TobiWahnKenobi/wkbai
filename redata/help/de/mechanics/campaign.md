---
title: Die Kingmaker-Kampagne
order: 200
translation-of: fc7443968517
---

# Die Kingmaker-Kampagne <!-- #the-kingmaker-campaign -->

In der Kampagne eroberst du das Land Orbis, Provinz für Provinz. Jede Provinz ist eine Schlacht auf ihrer eigenen Karte gegen einen oder mehrere KI-Generäle. Was du in einer Provinz gewinnst, nimmst du in die nächste mit. Die Bildschirme sind unter [die Kampagnenbildschirme](help:ui/frontend/campaign) beschrieben.

## Eine Kampagne beginnen <!-- #starting-a-campaign -->

- **Neue Kampagne:** Gib ihr einen Namen. Du kannst den Start festlegen: Nahrung, Material und Gold zu Beginn und je bis zu 3 heidnische, imperiale und Renaissance-**Fortschritte**. Eine neue Kampagne beginnt mit der Geschichte, und Angland ist ausgewählt.
- **Kampagne laden:** Setze eine gespeicherte Kampagne fort. Jede Kampagne merkt sich ihre eroberten Provinzen, was sie mitnimmt und ihren eigenen Zufallswert.

## Die Karte <!-- #the-map -->

- **Wo du angreifen kannst:** Anfangs nur die Startprovinz, danach jede Provinz neben einer, die du hältst. Sie tragen die Zielmarkierung.
- **Eroberte** Provinzen erscheinen in den Farben ihrer Region. Du kannst eine noch einmal spielen, sie bringt aber kein zweites Mal einen Bonus.
- **Die Anzeige** zeigt die Provinz unter der Maus (oder die ausgewählte): ihre KI-Generäle und deren Stufen, was dir die Eroberung bringt, und ihre Geschichte.
- **Die Generäle**, denen du begegnest, werden nach dem Zufallswert der Kampagne verteilt: die Generäle der Geschichte in ihren Provinzen, die übrigen nach Stufe (Rekrut, Veteran, Elite; [Computergegner](ai-opponents.md)).

## Eine Provinz spielen <!-- #playing-a-province -->

- Du beginnst an Position 1 mit dem, was deine Kampagne mitbringt: **Nahrung, Material und Gold**, ihrer **Bevölkerungsgrenze** und ihren **Fortschritten**.
- **Angland**, die erste Provinz, gibt dir beim ersten Mal einen eigenen Start: 600 Nahrung, 600 Material, 300 Gold und eine Bevölkerungsgrenze von 100. Deine Fortschritte bleiben erhalten.
- **Fortschritte** entscheiden, welche Gebäude du bauen darfst: Ein Gebäude braucht genug Fortschritte seiner Art ([Gesinnung](alignment.md#in-the-campaign)).
- **Jede Provinz hat eigene Ziele** und Szenen der Geschichte. Die Einweisung kommt zu Beginn als Fenster; die Missionsziele (O oder die Schaltfläche in der oberen Leiste) zählen auf, was zu tun ist, und ein goldener Ring auf der Minikarte zeigt manchmal, wo.
- Der Kriegsnebel ist immer an. Tag und Nacht, Jahreszeiten und Wetter von wkbai sind aus.
- **Verlierst du**, kommst du zurück ins Hauptmenü; die Provinz bleibt unerobert, und du kannst es noch einmal versuchen.

## Kriegsbeute <!-- #spoils-of-war -->

Gewinnst du eine Provinz, ist sie erobert und bringt ihren Bonus. Meistens ist das:

- eine höhere **Bevölkerungsgrenze** (+20 oder +40 bei den meisten Provinzen);
- ein **Fortschritt** (heidnisch, imperial oder Renaissance);
- zusätzliche **Nahrung** oder zusätzliches **Material** (+50 oder +100) für spätere Provinzen.

Dein Vorrat am Ende einer Provinz bleibt nicht erhalten; mitgenommen werden die Werte der Kampagne selbst, die jeder Bonus erhöht.

![Die Kampagnenkarte mit eroberten Provinzen und den nächsten Zielen](shot:mech-campaign-map)

## Andere Kampagnen <!-- #other-campaigns -->

Kingmaker wird beim Laden aus der Kampagnendatei des Originals gelesen und spielt sich wie eh und je. Ein Mod kann andere Kampagnen mitbringen oder Kingmaker ändern, und zwar als `campaign.json`-Dateien: eine Eroberungskarte wie bei Kingmaker, Kapitel der Reihe nach oder eine verzweigte Kampagne, deren nächste Mission davon abhängt, wie du die letzte gewonnen hast. Wie man sie macht, steht unter [Kampagnen und Missionen erstellen](campaigns-and-missions.md).

> **wkbai.** Kampagnen werden in eigenen Dateien von wkbai gespeichert; die `.usr`-Profile des Originals lassen sich nicht laden. Die Karte jeder Provinz steht außerdem von Anfang an in der Gefechtsliste.
