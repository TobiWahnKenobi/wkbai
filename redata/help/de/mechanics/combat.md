---
title: Kampf
order: 70
translation-of: c8309472a8cb
---

# Kampf <!-- #combat -->

## Einheitenklassen <!-- #unit-classes -->

Jede kämpfende Einheit gehört zu einer Klasse, und die Klassen schlagen einander im Kreis:

| Klasse | Beispiele | Typische Aufgabe |
|---|---|---|
| **Schwere Infanterie** (HI) | [Waffenknecht](../units/pikeman.md), [Imperialer Pikenier](../units/man-at-arms.md) | hält eine Linie; stoppt Kavallerie von vorn |
| **Leichte Infanterie** (LI) | [Bogenschütze](../units/archer.md), [Musketier](../units/gunner.md), [Speerwerfer](../units/javelineer.md) | zermürbt den Feind aus der Ferne |
| **Schwere Kavallerie** (HC) | [Ritter](../units/knight.md), [Schlachtreiter](../units/heavy-horseman.md) | reitet Schützen nieder; schlägt in Flanken und Rücken |
| **Leichte Kavallerie** (LC) | [Knappe](../units/mounted-spearman.md), [Späher](../units/scout.md) | Aufklärung, Überfälle, Verfolgung |
| **Belagerungswaffen** (SW) | [Mangonel](../units/mangonel.md), [Tribok](../units/trebuchet.md) | Gebäude, dicht stehende Truppen |

Jeder Einheitentyp hat außerdem Werte dafür, wie gut er gegen jede Klasse ist; diesen Wert zeigt der Angriffszeiger.

Der Angriffszeiger verrät dir, wie eine Paarung steht: **grün**, wenn deine Einheit gegen dieses Ziel klar besser ist als das Ziel gegen sie, **rot**, wenn es umgekehrt ist, sonst neutral.

## Schaden im Nahkampf <!-- #hand-to-hand-damage -->

Jeder Schlag richtet so viel an:

> (Angriff × Waffenforschung + Angriff × Höhenbonus + Angriff × Erfahrung) × Angriffsbonus der Formation
> − Rüstung auf der getroffenen Seite × Rüstungsforschung × Rüstungsbonus der Formation

und nie weniger als 0.

- **Rüstung je Seite.** Jede Einheit hat Rüstungswerte für vorn, links, rechts und hinten. Bei einem Schlag zählt die Seite des Opfers, die dem Angreifer zugewandt ist. Die meisten Einheiten sind vor allem vorn gepanzert; ein Treffer in die Flanke oder den Rücken geht deshalb oft voll durch.
- **Höhe.** Ein Schlag von oben bringt bis zur Hälfte des Angriffs dazu; auf ebenem Boden oder von unten nichts.
- **Erfahrung** gibt ihren eigenen Anteil am Angriff dazu (bis zu +75 % oder +100 %, siehe [Erfahrung](experience.md)).
- **Forschung** vervielfacht Angriff und Rüstung (×1,15, ×1,3, ×1,45; [Ausbildung und Forschung](upgrades-and-research.md#armour-and-weapons)).
- **Formationen** vervielfachen beides noch einmal ([Formationen](formations.md#bonuses)).
- **Drei auf einmal.** Höchstens drei Einheiten kämpfen im Nahkampf gegen einen Feind; andere suchen sich ein anderes Opfer in der Nähe.
- **Sturmangriff.** Kavallerie galoppiert auf ihr Ziel zu, aber der Sturmangriff allein bringt keinen zusätzlichen Schaden. In einem [Keil](formations.md) richtet der erste Schlag dreifachen Schaden an. Schwere Kavallerie, die außerhalb eines Keils auf formierte schwere Infanterie von vorn trifft, bricht nach einem Schlag ab und reitet zurück.
- **Der erste Schlag des Keils** richtet dreifachen Schaden an ([Formationen](formations.md)). An einem Sturmangriff nehmen alle Reiter teil, im Keil ebenso wie in Linie, Kolonne oder Kreis, nicht nur die vordersten ([Kämpfen in Formation](formations.md#fighting)).
- **Kavallerie gegen Piken.** Schwere Kavallerie, die formierte schwere Infanterie von vorn angreift, bricht nach ihrem Schlag ab und reitet davon, außer sie greift im Keil an.

## Geschosse <!-- #missiles -->

- **Die Reichweite** ist die Sichtweite der Einheit in Metern (Sichtweite × 5): Ein Bogenschütze sieht und schießt 70 m weit. Höher gelegener Boden verlängert beides ([Kriegsnebel und Sicht](fog-of-war.md#how-far-a-unit-sees)).
- **Feuerrate:** etwa ein Schuss alle 3 s beim Bogenschützen, 4 s beim Musketier, 7 s beim Mangonel, 12 s beim Tribok; jedes Mal zufällig etwas schneller oder langsamer.
- **Zielen statt würfeln.** Es gibt keinen Trefferwurf: Ein Geschoss trifft, was auf seiner Flugbahn liegt. Jeder Schuss streut um sein Ziel, umso mehr, je weiter es weg ist, und umso weniger, je erfahrener der Schütze. Ein unerfahrener Bogenschütze verfehlt auf volle Reichweite um bis zu 3 m, ein Musketier um bis zu 5 m. Schüsse auf Gebäude gehen gerade darauf zu.
- **Über Hindernisse.** Bogenschützen und Speerwerfer schießen im Bogen über Mauern und Hügel, wenn sie ihr Ziel nicht direkt sehen, aber viel ungenauer (dreifache Streuung). **Musketiere brauchen freie Sicht** und schießen ohne sie nicht.
- **Schaden:** der Schaden des Geschosses × Forschung, abzüglich der Rüstung auf der getroffenen Seite, aber immer mindestens 1. Ein Schuss von oben bringt je Höhenmeter 5 % mehr, bis zum Doppelten. Schwere Infanterie im Kreis erleidet durch Geschosse 30 % weniger Schaden.
- **Mindestentfernung.** Mangonels können nicht näher als 15 m schießen, Triboke und Bombarden 20 m, Raketenwerfer 25 m.
- **Munition.** Schützen haben einen begrenzten Vorrat dabei (ein Bogenschütze 6 Schuss, ein Musketier 16), Belagerungsgeräte ein paar. Der Vorrat füllt sich von selbst langsam auf. Ein [Vorratswagen](../units/supply-wagon.md), ein Turm, eine Festung, die Kaserne oder die Waffenkammer füllt ihn schneller. Brandpfeile verbrauchen die Munition rasch.

## Streuschaden und Eigenbeschuss <!-- #splash-and-friendly-fire -->

- **Pfeile, Bolzen und Speere** fliegen durch Bäume und durch deine Einheiten und die deiner Verbündeten, aber **Gebäude halten sie auf**, auch verbündete (siehe die wkbai-Anmerkung unten).
- **Steine von Mangonels, Triboken und Bombarden** verletzen **jeden im Umkreis von 8 m** um die Einschlagstelle, mit einem Zehntel ihres Schadens: auch deine eigenen Einheiten und Verbündete.
- **Raketen** ignorieren Rüstung und verletzen alles im Umkreis von 30 m, viel stärker im Umkreis von 10 m.
- Wird eine Einheit beschossen, sieht ihr Besitzer den Schützen einige Sekunden lang, auch im Kriegsnebel.

## Haltungen <!-- #stances -->

Du stellst sie auf der Befehlsleiste der Einheit ein ([Befehle](../commands/index.md)):

- **[Nicht schießen](../commands/hold-fire.md)** / **[Feuer frei](../commands/fire-at-will.md)**: Schützen warten auf einen Befehl oder schießen auf alles in Reichweite.
- **[Stellung halten](../commands/hold-ground.md)**: Die Einheit geht nicht zu ihren Zielen.
- **[Plänkeln](../commands/skirmish-mode.md)**: Bogenschützen und Musketiere weichen vor nahenden Feinden zurück, halten etwa die Hälfte ihrer Schussreichweite Abstand (ein Bogenschütze etwa 35 m) und schießen im Gehen.
- Schützen, die in den Nahkampf gezwungen werden, wehren sich mit einem Dolch.

## Verwundete und Sterbende <!-- #wounded-and-dying -->

- Eine Einheit in Formation, die auf **15 %** ihrer Trefferpunkte fällt, verlässt die Formation und läuft zum nächsten Dorf oder Hauptsitz (Gutshof oder eine seiner späteren Stufen).
- Bauern geraten in Panik, wenn sie getroffen werden ([Bauern](peasants-and-work.md#danger)).
- Es gibt keine Moral: Soldaten fliehen nicht.

## Heilung <!-- #healing -->

- **[Vorratswagen](../units/supply-wagon.md)** heilen und versorgen verbündete Einheiten in der Nähe.
- **[Mönche](../units/monk.md)** und einige heilige Einheiten heilen.
- Ein geschlachtetes Schaf hinterlässt Fleisch: Eine verletzte Einheit kann es essen, 5 Trefferpunkte pro Bissen.

![Bogenschützen in einer Linie schießen von einem Hügel auf Kavallerie](shot:mech-combat-archers-hill)

> **wkbai.** In dieser Version von wkbai können Pfeile, Bolzen und Speere verbündete Einheiten noch treffen und in Bauernhöfe fliegen, und ein versperrter Weg bringt Soldaten noch nicht dazu, die Mauer in ihrem Weg anzugreifen. An der Angleichung an das Original wird gearbeitet. Getötete Feinde werden für die [Einheitengeschichte](unit-history.md) je Einheit gezählt.
