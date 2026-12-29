---
title: Trébuchet
order: 10
translation-of: 82be15575756
---

# Trébuchet

<!-- gen:icon -->
![Trébuchet](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 500 bois |
| Durée de construction | 40 s |
| Consommation de nourriture | 2 |
| Points de vie | 300 |
| Armure | 5 (avant 5, côtés 5, arrière 5) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Attaque à distance | 75 toutes les 12 s, portée 160 m |
| Dégâts aux bâtiments | 65 par projectile |
| Vitesse | 2 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The trebuchet is a huge siege catapult: 75-point stones (65 to buildings) about every 12 seconds, from 20 m out to 160 m. A [Sapper](sapper.md) builds it for 200 food and 500 wood after the [Trebuchet](../upgrades/trebuchet.md) research at the [Observatory](../buildings/observatory.md); building it takes 40 seconds. A trebuchet built this way has 400 hit points, armour 5 all round, and **can't move**.

![A trebuchet throwing at an enemy tower](shot:gamedata-trebuchet)

## Capacités <!-- #abilities -->

- **[Fire (Trebuchet)](../commands/fire-trebuchet.md):** it doesn't walk to a target that is out of range, and won't fire at anything closer than 20 m. Every stone also hurts all units within 8 m of where it lands, yours and your allies' included, by a tenth of its damage less each one's armour.
- **Ammunition:** a full charge bar holds four stones; the bar refills by about 1 a second, and much faster near a [Supply Wagon](supply-wagon.md), so after the first four it throws about one stone every 33 seconds.
- **[Greek Fire](../upgrades/greek-fire.md) and [Explosives](../upgrades/grapeshot.md):** after these researches it throws fire pots or grapeshot instead, one shot per full bar. Greek fire sets buildings within 10 m alight.
- Arrows do it only a quarter of their damage.
- Deleting a trebuchet gives back half its wood and food, less if it is damaged.

## Fort contre <!-- #strong-against -->

- **Towers, forts and walls**: its 160 m range outreaches them.
- **Other siege engines**, the game's preferred target for siege weapons.
- **Massed troops**: 67 a stone through a [Spearman](spearman.md)'s front, 60 through an [Imperial Pikeman](man-at-arms.md)'s.

## Faible contre <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow and it can't run or shoot back at close range.
- **Gunners**: bullets do 15 a shot.
- **Rocket launchers** (200 m) and enemy trebuchets outrange or match it.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Trébuchet](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Feu (trébuchet)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Its range lets it destroy towers and forts without coming within their reach.
- It can't move once built: have the sapper build it where you mean to use it, within 160 m of the target.
- Leave spearmen with it; it is helpless against horsemen.
