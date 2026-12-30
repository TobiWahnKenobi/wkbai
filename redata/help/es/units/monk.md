---
title: Monje
order: 10
translation-of: e32dd917e806
---

# Monje

<!-- gen:icon -->
![Monje](game:interface/icons/characters/celestial_monk.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monk
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 10 comida |
| Puntos de vida | 80 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 8 cada 2 s |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The monk is a healer. A finished [Monastery](../buildings/monastery.md) or [Holy Chapter](../buildings/holy-chapter.md) brings one monk with it; there is no button to train more, so a dead monk is not replaced. Monks take no orders at all: they work on their own.

## Habilidades <!-- #abilities -->

- **Healing:** every 4 seconds the monks of a Monastery look for wounded allies within 50 m of it, go to them and heal them quickly (15 hit points every half second, 25 after [Surgery](../upgrades/surgery.md)), at no cost. When everyone is whole they go back to the Monastery.
- **Hiding:** when an enemy soldier comes within 50 m, the monks shut themselves in the Monastery until the danger has passed.
- **Holy protection:** enemy spells (Charm, Possess, Berserker Rage) fail on your units within 50 m of a monk.

## Fuerte contra <!-- #strong-against -->

- Nothing in a fight (an 8-point blow).

## Débil contra <!-- #weak-against -->

- **Any attacker.** It has 80 hit points.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Monasterio](../buildings/monastery.md), [Santo capítulo](../buildings/holy-chapter.md)
- **Procede de:** construir: [Santo capítulo](../buildings/holy-chapter.md), construir: [Monasterio](../buildings/monastery.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Monasterio](../buildings/monastery.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Solo las órdenes básicas.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Monks are not fighters: they stay near their Monastery. Bring wounded troops back there to be healed for free.
- A Monastery near the front is a free field hospital, but its monk hides whenever enemies come close.
