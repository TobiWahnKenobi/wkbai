---
title: Gebäude und Bauen
order: 50
translation-of: 59bd1e56ecc8
---

# Gebäude und Bauen <!-- #buildings-and-construction -->

## Ein Gebäude platzieren <!-- #placing-a-building -->

Wähle ein Gebäude in der oberen Leiste unter Militärgebäude, Gesinnungsgebäude oder Wirtschaftsgebäude (oder über die Bauschaltflächen eines Bauern) und bewege es über den Boden. Seine Felder sind grün, wo es stehen darf, und rot, wo nicht; ein roter Kasten unter dem Mauszeiger nennt den Grund. `[` und `]` (die beiden Tasten rechts vom P) drehen es um eine Vierteldrehung, bevor du es setzt.

- **Du bezahlst, wenn du das Fundament setzt.** Ist die Schaltfläche eines Gebäudes grau, fehlen noch Rohstoffe; ein Geisterbild nennt das Gebäude oder die Forschung, die noch fehlt ([Gesinnung](alignment.md), [Ausbildung und Forschung](upgrades-and-research.md)).
- **Stadtgebäude** (Kaserne, Kirche, Läden und Ähnliches) müssen an deine **Stadt** anschließen: Ihr Umriss muss in das Stadtgebiet oder auf die Stadtmauern reichen. Die Stadt beginnt als Grund deines Gutshofs und wächst mit jedem Stadtgebäude. Eine lange Häuserzeile kann also weit vom Gutshof wegführen.
- **Mauern wachsen von selbst.** Jedes neue Stadtgebäude schiebt die Palisade der Stadt um sich herum nach außen; die alten Mauerstücke im Inneren verschwinden. Über ein Torhaus lässt sich nicht bauen.
- **Ein Torhaus kommt in eine Mauer.** Zeige damit auf ein gerades Stück deiner eigenen Mauer: Es dreht sich nach der Mauer und ersetzt die Mauerstücke darunter ([Gebäude platzieren](../controls/building-placement.md#a-gatehouse-in-a-wall)).
- **Ein [Dorf](../buildings/village-wood.md)** gründet eine eigene Siedlung: Es muss Abstand zu jeder Stadt halten.
- **Bauernhöfe und andere ländliche Gebäude** stehen außerhalb der Mauern; eine Stadt darf nicht um sie herumwachsen.
- Der Boden unter einem neuen Gebäude wird eingeebnet.

## Der Bau <!-- #building-it -->

- Bauern mit dem Befehl [Bauen](../commands/build.md) ziehen ein Fundament Schritt für Schritt hoch. Jeder Schlag fügt einen festen Anteil seiner Festigkeit hinzu, zwei Bauleute sind also doppelt so schnell fertig.
- Das Gerüst des Fundaments wächst mit der Arbeit; erreicht es die volle Festigkeit, wird es zum fertigen Gebäude und kann seine Aufgabe erfüllen.
- Manche Gebäude schalten andere erst frei, wenn sie fertig sind, manche schon, wenn ihr Fundament gesetzt ist ([Gesinnung](alignment.md)).

## Festigkeit, Schaden und Reparatur <!-- #strength-damage-and-repair -->

Die Gesundheit eines Gebäudes ist seine **Festigkeit** (der Balken darüber und in seiner Anzeige).

- **Wie es aussieht:** über 75 % unversehrt, über 33 % beschädigt, darunter baufällig.
- **Wer ihm schadet:** Gewöhnliche Soldaten kratzen ein Gebäude kaum an (0,1 pro Schlag). Belagerungsgeräte, Sappeure und Feuer erledigen die Arbeit ([Belagerung](siege.md)).
- **[Reparieren](../commands/repair.md):** Bauern reparieren jede Sekunde einen Schritt. Ein Gebäude von null auf voll zu reparieren kostet die **Hälfte seines Preises**; jeder Schritt kostet seinen Anteil. Fehlen die Rohstoffe, warten sie und versuchen es alle 3 Sekunden wieder.
- **Zerstört:** Ein Gebäude bei 0 stürzt zu einer Ruine zusammen, die niemandem gehört.
- **Eigenes abreißen:** Ein Gebäude, das du löschst, bringt die Hälfte seines Reparaturpreises zurück, je nachdem, wie viel Festigkeit es noch hatte; ein Fundament bringt zurück, was dafür bezahlt wurde.

## Feuer <!-- #fire -->

- Brandpfeile, Griechisches Feuer, Raketen, Brandstiftung durch Spione und Blitze setzen Gebäude in Brand.
- Ein brennendes Gebäude verliert stetig Festigkeit, und das Feuer wächst. Es kann auf andere Gebäude im Umkreis von 25 m überspringen. Mauern brennen nicht.
- Ein Feuer geht nicht von selbst aus: Es brennt das Gebäude nieder, wenn Bauern es nicht löschen. Je besser das Gebäude gegen Feuer geschützt ist, desto seltener setzt ein Brandpfeil es in Brand.
- **Sind die Jahreszeiten von wkbai an**, löscht Regen brennende Gebäude von selbst (nach etwa 2,5 Minuten Regen, einer Minute Starkregen), und Schnee auf einem Dach lässt ein Feuer schwächer brennen und seltener auf dieses Gebäude übergreifen ([Regen und Schnee auf brennenden Gebäuden](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- Bauern mit dem Befehl [Feuer löschen](../commands/extinguish.md) löschen es. Deine Minikarte markiert brennende Gebäude mit einem orangefarbenen Kreis.

## Garnisonen <!-- #garrisons -->

Einheiten können manche Gebäude [besetzen](../commands/garrison.md). Schützen schießen daraus. In den Gutshof und seine späteren Stufen (Bergfried, Burg, Palast) gehen nur Bauern, über [Zuflucht (Glocke läuten)](../commands/ring-bell.md), und Baron Artos; deine Soldaten gehen in Festungen, Türme und Kirchen. Auf der Seite jedes Gebäudes steht, wer hineinpasst und wie es schießt.

| Gebäude | Plätze |
|---|---|
| Gutshof, Bergfried, Burg, Palast | 50 |
| Kirche | 20 |
| Heilige Festung | 20 |
| Fort | 10 |
| Wachturm, Türme | 5 |

- Eine Festung schießt nur, solange jemand darin ist.
- Fällt ein Gebäude unter **10 %** seiner Festigkeit oder wird es zerstört, laufen alle darin 10 bis 20 m weit hinaus. Niemand darin stirbt mit ihm.

## Erobern <!-- #capture -->

Im ausgelieferten Spiel lassen sich nur die Flaggen des Walhalla-Modus erobern: Stelle eine Einheit neben eine (höchstens 5 m entfernt) und gib den Befehl [Erobern](../commands/capture.md) ([Sieg und Niederlage](victory-conditions.md#valhalla-mode)). Gebäude wechseln sonst nur durch Skripte in einem Kampagnenlevel den Besitzer.

![Eine wachsende Stadt: Ein neues Gebäude am Ende einer Straße, die Palisade rückt nach außen](shot:mech-city-placement)

> **wkbai.** Die Stadtregel des Originals wird genau befolgt; eine Ecke im Stadtgebiet zählt doppelt. wkbai zeigt den Grund der Ablehnung im roten Kasten des Originals. Blitze im Wetter von wkbai kratzen ein Gebäude nur an (6 % seiner Festigkeit), setzen es aber in Brand.
