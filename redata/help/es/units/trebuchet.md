---
title: Trabuquete
order: 10
translation-of: a4452e819bf2
---

# Trabuquete

<!-- gen:icon -->
![Trabuquete](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 comida, 500 madera |
| Tiempo de construcción | 40 s |
| Consumo de comida | 2 |
| Puntos de vida | 300 |
| Armadura | 5 (frente 5, costados 5, retaguardia 5) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Ataque a distancia | 75 cada 12 s, alcance 160 m |
| Daño a edificios | 65 por proyectil |
| Velocidad | 2 |
| Campo de visión | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The trebuchet is a huge siege catapult: 75-point stones (65 to buildings) about every 12 seconds, from 20 m out to 160 m. A [Sapper](sapper.md) builds it for 200 food and 500 wood after the [Trebuchet](../upgrades/trebuchet.md) research at the [Observatory](../buildings/observatory.md); building it takes 40 seconds. A trebuchet built this way has 400 hit points (the 300 in the table belong to another version in the game's data), armour 5 all round, and **can't move**.

![A trebuchet throwing at an enemy tower](shot:gamedata-trebuchet)

## Habilidades <!-- #abilities -->

- **[Fire (Trebuchet)](../commands/fire-trebuchet.md):** it doesn't walk to a target that is out of range, and won't fire at anything closer than 20 m. Every stone also hurts all units within 8 m of where it lands, yours and your allies' included, by a tenth of its damage less each one's armour.
- **Ammunition:** a full charge bar holds four stones; the bar refills by about 1 a second, and much faster near a [Supply Wagon](supply-wagon.md), so after the first four it throws about one stone every 33 seconds.
- **[Greek Fire](../upgrades/greek-fire.md) and [Explosives](../upgrades/grapeshot.md):** after these researches it throws fire pots or grapeshot instead, one shot per full bar. Greek fire sets buildings within 10 m alight.
- Arrows do it only a quarter of their damage.
- Deleting a trebuchet gives back half its wood and food, less if it is damaged.

## Fuerte contra <!-- #strong-against -->

- **Towers, forts and walls**: its 160 m range outreaches them.
- **Other siege engines**, the game's preferred target for siege weapons.
- **Massed troops**: 67 a stone through a [Spearman](spearman.md)'s front, 60 through an [Imperial Pikeman](man-at-arms.md)'s.

## Débil contra <!-- #weak-against -->

- **Cavalry**: a [Knight](knight.md) does 24 a blow and it can't run or shoot back at close range.
- **Gunners**: bullets do 15 a shot.
- **Rocket launchers** (200 m) and enemy trebuchets outrange or match it.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Lo construye:** [Zapador](sapper.md) (la máquina se monta allí mismo como un edificio y luego se pone en marcha)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Trabuquete](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Fuego (trabuquete)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Its range lets it destroy towers and forts without coming within their reach.
- It can't move once built: have the sapper build it where you mean to use it, within 160 m of the target.
- Leave spearmen with it; it is helpless against horsemen.
