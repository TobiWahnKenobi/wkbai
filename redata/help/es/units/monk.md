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

El monje es un sanador. Cada [monasterio](../buildings/monastery.md) o [santo capítulo](../buildings/holy-chapter.md) terminado trae consigo un monje; no hay ningún botón para entrenar más, así que un monje muerto no se repone. Los monjes no obedecen ninguna orden: actúan por su cuenta.

## Habilidades <!-- #abilities -->

- **Curación:** cada 4 segundos, los monjes de un monasterio buscan aliados heridos a menos de 50 m de él, van hasta ellos y los curan deprisa (15 puntos de vida cada medio segundo, 25 tras investigar [Cirugía](../upgrades/surgery.md)), sin coste. Cuando todos están sanos, vuelven al monasterio.
- **Esconderse:** cuando un soldado enemigo se acerca a menos de 50 m, los monjes se encierran en el monasterio hasta que pasa el peligro.
- **Protección sagrada:** los hechizos enemigos (Hechizar, Poseer, Furia berserker) fallan con tus unidades a menos de 50 m de un monje.

## Fuerte contra <!-- #strong-against -->

- Nada en combate (un golpe de 8).

## Débil contra <!-- #weak-against -->

- **Cualquier atacante.** Tiene 80 puntos de vida.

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

- Los monjes no son guerreros: se quedan cerca de su monasterio. Lleva allí a las tropas heridas para que las curen gratis.
- Un monasterio cerca del frente es un hospital de campaña gratuito, pero su monje se esconde cada vez que se acercan enemigos.
