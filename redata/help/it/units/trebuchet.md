---
title: Trabucco
order: 10
translation-of: a4452e819bf2
---

# Trabucco

<!-- gen:icon -->
![Trabucco](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 500 legna |
| Tempo di costruzione | 40 s |
| Consumo di cibo | 2 |
| Punti vita | 300 |
| Armatura | 5 (fronte 5, fianchi 5, retro 5) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Attacco a distanza | 75 ogni 12 s, gittata 160 m |
| Danni agli edifici | 65 per proiettile |
| Velocità | 2 |
| Raggio visivo | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

The trebuchet is a huge siege catapult: 75-point stones (65 to buildings) about every 12 seconds, from 20 m out to 160 m. A [Sapper](sapper.md) builds it for 200 food and 500 wood after the [Trebuchet](../upgrades/trebuchet.md) research at the [Observatory](../buildings/observatory.md); building it takes 40 seconds. A trebuchet built this way has 400 hit points (the 300 in the table belong to another version in the game's data), armour 5 all round, and **can't move**.

![A trebuchet throwing at an enemy tower](shot:gamedata-trebuchet)

## Abilità <!-- #abilities -->

- **[Fire (Trebuchet)](../commands/fire-trebuchet.md):** it doesn't walk to a target that is out of range, and won't fire at anything closer than 20 m. Every stone also hurts all units within 8 m of where it lands, yours and your allies' included, by a tenth of its damage less each one's armour.
- **Ammunition:** a full charge bar holds four stones; the bar refills by about 1 a second, and much faster near a [Supply Wagon](supply-wagon.md), so after the first four it throws about one stone every 33 seconds.
- **[Greek Fire](../upgrades/greek-fire.md) and [Explosives](../upgrades/grapeshot.md):** after these researches it throws fire pots or grapeshot instead, one shot per full bar. Greek fire sets buildings within 10 m alight.
- Arrows do it only a quarter of their damage.
- Deleting a trebuchet gives back half its wood and food, less if it is damaged.

## Forte contro <!-- #strong-against -->

- **Towers, forts and walls**: its 160 m range outreaches them.
- **Other siege engines**, the game's preferred target for siege weapons.
- **Massed troops**: 67 a stone through a [Spearman](spearman.md)'s front, 60 through an [Imperial Pikeman](man-at-arms.md)'s.

## Debole contro <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow and it can't run or shoot back at close range.
- **Gunners**: bullets do 15 a shot.
- **Rocket launchers** (200 m) and enemy trebuchets outrange or match it.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Costruito da:** [Zappatore](sapper.md) (la macchina si monta sul posto come un edificio e poi si mette in moto)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Trabucco](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Fuoco (trabucco)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Its range lets it destroy towers and forts without coming within their reach.
- It can't move once built: have the sapper build it where you mean to use it, within 160 m of the target.
- Leave spearmen with it; it is helpless against horsemen.
