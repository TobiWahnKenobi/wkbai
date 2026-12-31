---
title: Bauern und ihre Arbeit
order: 20
translation-of: c2d60bfb41f4
---

# Bauern und ihre Arbeit <!-- #peasants-and-their-work -->

[Bauern](../units/peasant.md) erledigen alle Arbeit in deiner Stadt. Ein Bauer kostet 50 Nahrung und isst nichts; wie viele du hältst, begrenzt also nur deine Bevölkerungsgrenze.

## Arbeit geben <!-- #giving-work -->

Wähle Bauern aus und rechtsklicke auf das, woran sie arbeiten sollen. Der Mauszeiger zeigt die Arbeit:

| Rechtsklick auf | Arbeit | Was sie tun |
|---|---|---|
| einen Bauernhof | [Bauernhof](../commands/farm.md) | das Feld bestellen, die Nahrung heimtragen |
| einen Baum | [Material sammeln](../commands/chop-tree.md) | Holz fällen, dann den nächsten Baum in der Nähe |
| ein Steinvorkommen | [Stein brechen](../commands/mine.md) | Stein brechen (jeder Stein = 2 Material) |
| ein Goldvorkommen | [Gold schürfen](../commands/mine-gold.md) | Gold schürfen |
| einen Laden | [Im Laden handeln](../commands/shop.md) | Material zu Gold machen ([Rohstoffe](resources.md#gold)) |
| ein Fundament | [Bauen](../commands/build.md) | das Gebäude errichten |
| ein beschädigtes Gebäude | [Reparieren](../commands/repair.md) | es gegen Rohstoffe reparieren |
| ein brennendes Gebäude | [Feuer löschen](../commands/extinguish.md) | das Feuer löschen |
| einen Sack | [Rohstoffsack aufheben](../commands/peasant-pick-up-sack.md) | seine Waren heimtragen |

- **Ein Feldarbeiter je Hof.** Ein zweiter Bauer, den du auf einen besetzten Hof schickst, sucht sich einen freien.
- **Nach dem Bauen** geht ein Baumeister zum nächsten unfertigen Fundament im Umkreis von 50 m; ein Bauer, der ein Sägewerk gebaut hat, fällt danach den nächsten Baum.
- **Neue Bauern** gehen zum Sammelpunkt des Gebäudes. Legst du ihn auf einen Baum, einen Bauernhof oder ein Vorkommen, fangen sie dort sofort an zu arbeiten.
- **Untätige Bauern** stehen herum und dösen. Ihre Zahl und eine Schaltfläche, die sie auswählt, findest du in der Übersicht der Bauern über der Minikarte ([Übersicht der Bauern](../ui/hud/peasant-activity.md)).

## Wie schnell sie arbeiten <!-- #how-fast-they-work -->

- Jeder Schlag mit Axt, Hacke oder Pickel fügt der Last 1 hinzu (beim Feldarbeiter 0,5 bis 1,5 je nach Boden des Hofs; siehe [Bauernhöfe und der Boden](resources.md#farms-and-the-ground)).
- Bei **10** ist die Last voll. Dann geht der Bauer zum Abliefern und wieder zurück. Am meisten bringt ein kurzer Heimweg: Baue ein [Dorf](../buildings/village-wood.md) in der Nähe der Arbeit oder ein [Lagerhaus](../buildings/warehouse-stone.md).
- Eine [Windmühle](../buildings/windmill.md) oder ein [Sägewerk](../buildings/sawmill.md) im Umkreis von 40 m um den Heimweg verdoppelt die Last eines Feldarbeiters oder Holzfällers (×2,5 nach der Verbesserungsforschung).

## Kirche und Maibaum <!-- #church-and-maypole -->

Jede siebte Lieferung ist ein Ruhetag. Auf dem Rückweg davon besucht ein Bauer eine Andachtsstätte von dir oder einem Verbündeten im Umkreis von 50 m, wenn es eine gibt:

- **[Kirche](../buildings/church-stone.md):** Er betet und trägt danach **12** statt 10. Je mehr in einer Kirche gebetet wird ([Beten](../commands/pray-at-church.md)), desto größer ihre Frömmigkeit, und das bringt bis zu 3 mehr dazu.
- **[Maibaum](../buildings/maypole.md):** Er tanzt und arbeitet danach auf dem Feld mit **1,5-fachem** Ertrag, trägt aber die einfachen 10.

Der Bonus hält bis zum nächsten Ruhetag, an dem ein neuer Besuch ihn erneuert; ein Bauer, der dann keine Andachtsstätte findet, fällt auf die einfachen Werte zurück. Der letzte Besuch zählt: Ein Bauer, der nach dem Tanzen betet, verliert den Bonus des Tanzes, und umgekehrt.

## Gefahr <!-- #danger -->

- **Panik.** Wird ein Bauer getroffen, der nicht kämpft, läuft er etwa 15 m vom Angreifer weg und kehrt nach etwa 5 Sekunden zur Arbeit zurück.
- **Gegenwehr.** Bauern können angreifen, aber schwach (5 Schaden pro Schlag, 80 Trefferpunkte).
- **Miliz.** [Bauern zur Miliz einziehen](../commands/convert-to-militia.md) macht aus Bauern für einen Kampf [Miliz](../units/militia.md) und danach wieder Bauern. Ein Hauptsitz (Gutshof oder eine seiner späteren Stufen) kann alle deine Bauern auf einmal zu den Waffen rufen ([Alle Bauern zur Miliz einziehen](../commands/conscript-all-peasants.md)).
- **Schutz.** Bauern können deinen Gutshof, Bergfried, deine Burg oder deinen Palast [besetzen](../commands/garrison.md) (50 Plätze).

![Bauern bei Feldarbeit, Holzfällen und Tragen, die Übersicht der Bauern geöffnet](shot:mech-peasants-at-work)

> **wkbai.** Mit Tag und Nacht oder den Jahreszeiten von wkbai können Bauern nachts im Haus schlafen und Feldarbeiter den Winter darin verbringen: siehe [Bauern bei Nacht und im Winter](peasant-lodging.md).
