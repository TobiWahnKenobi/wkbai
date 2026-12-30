---
title: Bauer
order: 10
translation-of: cd5a37419540
---

# Bauer

<!-- gen:icon -->
![Bauer](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 50 Nahrung |
| Trefferpunkte | 80 |
| Rüstung | 5 (vorn 1, Seiten 0, hinten 0) |
| Nahkampfangriff | 5 alle 2 s |
| Tempo | 4 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Bauer ist der Arbeiter deiner Stadt. Bauern sammeln Nahrung, Holz, Stein und Gold, tragen es ins Lager (immer 10 auf einmal), errichten jedes Gebäude und reparieren, was beschädigt ist. Mit je 50 Nahrung sind sie billig, und Nahrung verbrauchen sie keine, aber mit 80 Trefferpunkten, Rüstung 1 vorn und sonst keiner und einem Schlag mit 5 Schaden sterben sie gegen jeden Soldaten schnell.

![Bauern beim Holzhacken und bei der Feldarbeit](shot:gamedata-peasants-at-work)

## Fähigkeiten <!-- #abilities -->

- **[Bauern zur Miliz einziehen](../commands/convert-to-militia.md):** Der Bauer geht zu deinem nächsten Gutshof oder Dorf und wird zur [Miliz](militia.md), ohne Kosten.
- **[Feuer löschen](../commands/extinguish.md):** Bauern löschen deine brennenden Gebäude, höchstens zwei an jedem; ein Bauer sucht sich das nächste Feuer im Umkreis von 70 m und repariert danach gleich das Gebäude.
- **[Reparieren (Einheit)](../commands/repair-character.md):** Er bessert deine Belagerungsgeräte, Karren und Schiffe aus, jeweils 3 Trefferpunkte für 1 Holz.
- **[Opfer im Weidenmann](../commands/wickerman-sacrifice.md):** Bei einem heidnischen Ritual, das Opfer verlangt, tanzt sich der Bauer zu Tode; jeder bringt dem Ritual 10.
- **Panik:** Ein Bauer, der verletzt wird und keinen Angriffsbefehl hat, läuft 15 m von seinem Angreifer weg.
- **Gefahr durch Magie:** Ein feindlicher [Sukkubus](succubus.md) kann von einem Bauern Besitz ergreifen und ihn zum Ketzer machen, dessen Predigten die Bauern in der Nähe von der Arbeit abhalten. Ein [Priester](priest.md) macht dem ein Ende, indem er [den Ketzer verbrennt](../commands/burn-heretic.md).

## Stark gegen <!-- #strong-against -->

- Nichts. Ein Bauer kämpft nur, um sich zu verteidigen.

## Schwach gegen <!-- #weak-against -->

- **Alles.** Leichte Kavallerie und Plünderer sind am schlimmsten: Ein [Barbar der Vandavar](vandavar.md) tötet einen mit vier Schlägen, und wer beladene Arbeiter tötet, bekommt als Plünderer ihre Güter.
- Vor dem [Erzengel](michael.md), [Abaddon](abaddon.md) und dem [Behemoth](behemoth.md) fliehen Bauern, sobald sie sie sehen.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Dorf](../buildings/village-wood.md), [Gutshof](../buildings/manor.md), [Heidnische Burg](../buildings/castle-pagan.md), [Heidnischer Bergfried](../buildings/keep-pagan.md), [Heidnischer Palast](../buildings/palace-pagan.md), [Imperiale Burg](../buildings/castle-celestial.md), [Imperialer Bergfried](../buildings/keep-celestial.md), [Imperialer Palast](../buildings/palace-celestial.md), [Renaissance-Bergfried](../buildings/keep-tech.md), [Renaissance-Burg](../buildings/castle-tech.md), [Renaissance-Palast](../buildings/palace-tech.md)
- **Entsteht aus:** [Wieder zum Bauern machen](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Ausbildungsgebäude und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Baut:** [Gutshof](../buildings/manor.md), [Lagerhaus](../buildings/warehouse-stone.md), [Dorf](../buildings/village-wood.md), [Normaler Bauernhof](../buildings/standard-farm.md), [Laden](../buildings/shop-stone.md), [Bank](../buildings/bank.md), [Kaserne](../buildings/barracks-stone.md), [Übungspuppe](../buildings/training-dummy.md), [Ställe](../buildings/stables.md), [Waffenkammer](../buildings/armoury-stone.md), [Hafen](../buildings/dock-wood.md), [Handelsposten](../buildings/trading-post.md), [Taverne](../buildings/tavern-wood.md), [Halle der Krieger](../buildings/hall-of-warriors.md), [Schmiede](../buildings/blacksmith.md), [Maibaum](../buildings/maypole.md), [Gildenhaus](../buildings/guildhall-stone.md), [Kirche](../buildings/church-stone.md), [Heiliger Hain](../buildings/temple.md), [Windmühle](../buildings/windmill.md), [Sägewerk](../buildings/sawmill.md), [Kloster](../buildings/monastery.md), [Mondtempel](../buildings/black-mass.md), [Observatorium](../buildings/observatory.md), [Kathedrale](../buildings/cathedral-stone.md), [Der Weidenmann](../buildings/wickerman.md), [Arkanum](../buildings/arcanum.md), [Universität](../buildings/university.md), [Skriptorium](../buildings/scriptorium.md), [Statue des Erzengels](../buildings/michael-statue.md), [Wachturm](../buildings/watch-tower.md), [Fort](../buildings/fort-wood.md), [Heilige Festung](../buildings/fort-stone.md), [Palisadentorhaus](../buildings/stockade-gatehouse-closed.md), [Befestigtes Torhaus](../buildings/unaligned-gatehouse-closed.md), [Torhaus der Zinnenmauer](../buildings/technological-gatehouse-closed.md), [Torhaus der Wallmauer](../buildings/celestial-gatehouse-closed.md), [Palisade](../buildings/stockade.md), [Befestigte Mauer](../buildings/unaligned-wall.md), [Zinnenmauer](../buildings/technological-wall.md), [Wallmauer](../buildings/celestial-wall.md)
- **Kann werden zu oder herbeirufen:** [Miliz](militia.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Feuer löschen](../commands/extinguish.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Reparieren (Einheit)](../commands/repair-character.md)
- [Gebäude fertigstellen](../commands/finish-building.md)
- [Karren nehmen](../commands/take-cart.md)
- [Bauern zur Miliz einziehen](../commands/convert-to-militia.md)
- [Material sammeln](../commands/chop-tree.md)
- [Stein brechen](../commands/mine.md)
- [Gold abbauen](../commands/mine-gold.md)
- [Bauernhof](../commands/farm.md)
- [Im Laden handeln](../commands/shop.md)
- [Rohstoffsack aufheben (Bauer)](../commands/peasant-pick-up-sack.md)
- [Rohstoffe abliefern (an ein Gebäude)](../commands/deliver-resources-to-deliverable-building.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Opfer im Weidenmann](../commands/wickerman-sacrifice.md)
- [Bauen](../commands/build.md)
- [Reparieren](../commands/repair.md)
- [Mauer fertigstellen](../commands/finish-wall.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Lass Gutshof und Dörfer anfangs ständig Bauern ausbilden: Mehr Arbeiter bedeuten später mehr von allem.
- Kommen Plünderer, [läute die Glocke des Gutshofs](../commands/ring-bell.md), damit die Bauern Zuflucht suchen, oder bewaffne sie mit [Bauern zur Miliz einziehen](../commands/convert-to-militia.md); unbewaffnete Bauern verlieren jeden Kampf.
- Ein Bauer baut jedes Gebäude der Stadt; für Belagerungsgeräte und Fallen ist dagegen der [Sappeur](sapper.md) zuständig.
- Halte gegen Heiden einen Priester in der Nähe der Felder, der besessene Bauern entlarvt.
