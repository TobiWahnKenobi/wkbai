---
title: Tribok
order: 10
translation-of: 82be15575756
---

# Tribok

<!-- gen:icon -->
![Tribok](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 500 Holz |
| Bauzeit | 40 s |
| Nahrungsverbrauch | 2 |
| Trefferpunkte | 300 |
| Rüstung | 5 (vorn 5, Seiten 5, hinten 5) |
| Nahkampfangriff | 5 alle 2 s |
| Fernkampfangriff | 75 alle 12 s, Reichweite 160 m |
| Schaden an Gebäuden | 65 pro Geschoss |
| Tempo | 2 |
| Sichtweite | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

The trebuchet is a huge siege catapult: 75-point stones (65 to buildings) about every 12 seconds, from 20 m out to 160 m. A [Sapper](sapper.md) builds it for 200 food and 500 wood after the [Trebuchet](../upgrades/trebuchet.md) research at the [Observatory](../buildings/observatory.md); building it takes 40 seconds. A trebuchet built this way has 400 hit points, armour 5 all round, and **can't move**.

![A trebuchet throwing at an enemy tower](shot:gamedata-trebuchet)

## Fähigkeiten <!-- #abilities -->

- **[Fire (Trebuchet)](../commands/fire-trebuchet.md):** it doesn't walk to a target that is out of range, and won't fire at anything closer than 20 m. Every stone also hurts all units within 8 m of where it lands, yours and your allies' included, by a tenth of its damage less each one's armour.
- **Ammunition:** a full charge bar holds four stones; the bar refills by about 1 a second, and much faster near a [Supply Wagon](supply-wagon.md), so after the first four it throws about one stone every 33 seconds.
- **[Greek Fire](../upgrades/greek-fire.md) and [Explosives](../upgrades/grapeshot.md):** after these researches it throws fire pots or grapeshot instead, one shot per full bar. Greek fire sets buildings within 10 m alight.
- Arrows do it only a quarter of their damage.
- Deleting a trebuchet gives back half its wood and food, less if it is damaged.

## Stark gegen <!-- #strong-against -->

- **Towers, forts and walls**: its 160 m range outreaches them.
- **Other siege engines**, the game's preferred target for siege weapons.
- **Massed troops**: 67 a stone through a [Spearman](spearman.md)'s front, 60 through an [Imperial Pikeman](man-at-arms.md)'s.

## Schwach gegen <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow and it can't run or shoot back at close range.
- **Gunners**: bullets do 15 a shot.
- **Rocket launchers** (200 m) and enemy trebuchets outrange or match it.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Gebaut von:** [Sappeur](sapper.md) (das Gerät wird an Ort und Stelle wie ein Gebäude errichtet und rollt dann los)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- [Tribok](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Nicht schießen](../commands/hold-fire.md)
- [Feuer frei](../commands/fire-at-will.md)
- [Feuer (Tribok)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Its range lets it destroy towers and forts without coming within their reach.
- It can't move once built: have the sapper build it where you mean to use it, within 160 m of the target.
- Leave spearmen with it; it is helpless against horsemen.
