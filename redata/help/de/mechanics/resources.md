---
title: Rohstoffe
order: 10
translation-of: e5366e7c7d6c
---

# Rohstoffe <!-- #resources -->

Die obere Leiste zeigt drei Vorräte: **Nahrung**, **Material** und **Gold**. Alles, was du ausbildest, baust oder erforschst, wird daraus bezahlt. Bauern holen die rohen Güter aus dem Land und tragen sie heim; nur was ein Lagergebäude erreicht, zählt.

![Wie Rohstoffe in deinen Vorrat kommen](../../img/mechanics/resource-flow.svg)

## Die vier Güter <!-- #the-four-goods -->

| Gut | Woher es kommt | Anmerkungen |
|---|---|---|
| **Nahrung** | [Bauernhöfe](../buildings/standard-farm.md), je ein Feldarbeiter | Wie viel ein Hof einbringt, hängt vom Boden darunter ab (siehe unten). Fischerei oder Jagd für deinen Vorrat gibt es in den Spieldaten nicht. |
| **Material** (Holz) | Bäume: je 95 bis 300 Holz | Ein Bauer fällt pro Schlag 1 Holz. Ein gefällter Baum ist weg. |
| **Stein** | Steinvorkommen: je 10 bis 200 Stein | Stein ist kein eigener Vorrat: Jeder abgelieferte Stein gibt **2 Material**. |
| **Gold** | Goldvorkommen (10 bis 200 Gold), [Läden](../buildings/shop-stone.md), [Händler](../units/merchant.md), Tribut | Ein Vorkommen schrumpft beim Schürfen und verschwindet, wenn es leer ist. |

**Startvorrat.** Die Lobby legt ihn fest: standardmäßig 500 Nahrung, 500 Material und 200 Gold. *Zufällige Rohstoffe* (Aus, Niedrig, Mittel, Hoch; Standard ist Mittel) entfernt zu Beginn die Stein- und Goldvorkommen der Karte und verteilt neue: einige nahe dem Gutshof jedes Spielers und weitere über die ganze Karte, je höher die Einstellung, desto mehr. „Aus“ behält die Vorkommen der Karte. Bäume bleiben immer, wie sie sind. (Vorkommen in eigenen Karten setzen: [der Modus „Objekte“ im Karteneditor](../ui/editor/objects.md#tips).) In der Kampagne beginnst du mit dem, was dein Profil mitbringt ([Kampagne](campaign.md)).

## Bauernhöfe und der Boden <!-- #farms-and-the-ground -->

Ein Hof bekommt seine Fruchtbarkeit einmal, wenn er gesetzt wird, vom Boden, auf dem er steht:

| Boden | Hof | Nahrung je Hackenschlag |
|---|---|---|
| fruchtbar | Fruchtbarer Bauernhof | 1,5 |
| gewöhnlich | Normaler Bauernhof | 1 |
| karg | Karger Bauernhof | 0,5 |

Auf einem Hof arbeitet immer nur ein Bauer. Ein Feldarbeiter erhöht bei der Arbeit außerdem deine **Versorgung**, und das ist wichtiger als die Nahrung selbst: siehe [Nahrung, Bevölkerung und Nahrungsverbrauch](population-and-food.md).

## Tragen und Abliefern <!-- #carrying-and-delivering -->

- **Last.** Ein Bauer trägt höchstens **10** von einem Gut und geht dann zum nächsten Ort, an dem er es abliefern kann. Ein Bauer, der in einer Kirche gebetet hat, trägt **12** oder mehr, zumindest bis zu seinem nächsten Ruhetag ([Bauern und ihre Arbeit](peasants-and-work.md#church-and-maypole)).
- **Wohin.**
  - Der **Gutshof** (später Bergfried, Burg oder Palast) und ein **[Lagerhaus](../buildings/warehouse-stone.md)** legen die Waren direkt in deinen Vorrat.
  - Ein **[Dorf](../buildings/village-wood.md)** behält sie im eigenen Lager. Ein [Karren](../units/cart.md) (bis zu 500) bringt sie dann zum Gutshof. Ein neues Dorf fordert beim nächsten Gutshof einen Karren an, wenn es fertig ist.
- **Mühlen am Weg.** Ein Feldarbeiter, der auf dem Weg zum Abliefern höchstens 40 m an einer [Windmühle](../buildings/windmill.md) vorbeikommt, verdoppelt seine Last; ein Holzfäller tut das Gleiche an einem [Sägewerk](../buildings/sawmill.md). Die Forschungen *Verbesserte Windmühle* und *Verbessertes Sägewerk* erhöhen das auf ×2,5.
- **Nahrung verliert ihren Verbrauchsanteil.** Beim Abliefern geht von der Nahrung der Anteil ab, den deine Armee isst. Siehe [der Abzug durch den Verbrauch](population-and-food.md#the-upkeep-penalty).

## Gold <!-- #gold -->

- **Schürfen** bringt pro Schlag 1 Gold aus einem Goldvorkommen.
- **Läden.** Ein Bauer, der einen Laden führt, macht Material zu Gold: Jeder Durchgang nimmt 1 Material aus deinem Vorrat und ergibt 0,28 Gold. Liegt eine [Bank](../buildings/bank.md) im Umkreis von 60 m um seinen Weg, ist das Gold 1,5-mal so viel wert. Ein Laden steht still, wenn dir das Material ausgeht.
- **Handel.** [Händler](../units/merchant.md) befördern Waren zwischen einem [Handelsposten](../buildings/trading-post.md) und deiner Stadt. Je weiter der Posten vom Ablieferungsort entfernt ist, desto mehr Gold bringt jede Fahrt.
- **Tribut** eines anderen Spielers kommt sofort an ([Diplomatie](diplomacy.md#tributes)).

## Säcke und Verluste <!-- #sacks-and-losses -->

- **Säcke.** Wird ein Dorf oder ein Karren mit Waren darin zerstört, bleiben diese als Säcke am Boden liegen. Jeder Bauer (oder ein Vorratswagen) kann einen Sack aufheben und abliefern, ob von dir oder vom Feind.
- **Hauptsitz zerstört.** Dein Vorrat verteilt sich auf deine Hauptsitze. Zerstört ein Feind einen davon, verlierst du deinen Vorrat geteilt durch (die Zahl dieser Gebäude + 1), und der Feind gewinnt ihn.

## Wo du es siehst <!-- #where-to-see-it -->

Die obere Leiste zeigt die drei Vorräte und den Nahrungsbalken; die Übersicht der Bauern über der Minikarte zeigt, wie viele Bauern welche Arbeit tun. Siehe [die obere Leiste](../ui/hud/top-bar.md) und [Übersicht der Bauern](../ui/hud/peasant-activity.md).

![Die obere Leiste mit Nahrung, Material und Gold, dazu ein Bauer, der Holz trägt](shot:mech-resources-topbar)

> **wkbai.** Mit den Jahreszeiten von wkbai geben Felder im Winter nichts her, und Feldarbeiter, die im Haus überwintern, bringen einen kleinen Bonus auf Holz und Gold ([Jahreszeiten und Wetter](seasons-weather.md), [Bauern bei Nacht und im Winter](peasant-lodging.md)).
