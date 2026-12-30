---
title: Explorador
order: 10
translation-of: f238741e37e9
---

# Explorador

<!-- gen:icon -->
![Explorador](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 60 comida |
| Consumo de comida | 1 |
| Puntos de vida | 50 |
| Armadura | 5 (frente 1, costados 0, retaguardia 0) |
| Ataque cuerpo a cuerpo | 4 cada 2 s |
| Velocidad | 8 |
| Campo de visión | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El explorador explora. Es rápido (velocidad 8) y ve a 100 m (campo de visión 20), más que ninguna otra unidad a pie o a caballo, pero solo tiene 50 puntos de vida y un golpe de 4. Entrénalo en el [puesto comercial](../buildings/trading-post.md) por 60 de comida. Puede subir laderas de montaña que otras unidades no pueden.

## Habilidades <!-- #abilities -->

- **[Reconocer el terreno](../commands/recon.md):** el explorador explora por su cuenta y se dirige a la base enemiga menos explorada. En cuanto lo ve una torre, un fuerte, una puerta fortificada, una residencia, un arquero o un jinete ligero del enemigo, retrocede 100 m y prueba otro camino, y evita los lugares donde se llevó un susto. Con menos de la mitad de la vida, vuelve a casa a curarse si tienes un carro de suministros o un monasterio.
- **[Dejar de explorar](../commands/stop-recon.md)** te devuelve el control.
- **Avisos:** cuando no está explorando por su cuenta, da la alarma cada vez que ve a un soldado enemigo. No descubre el disfraz de los espías.
- **[Catalejo](../upgrades/telescope.md):** tras esta investigación (100 de oro en el [observatorio](../buildings/observatory.md)), un explorador que se queda quieto saca el catalejo y ve el doble de lejos, a 200 m.

## Fuerte contra <!-- #strong-against -->

- Nada en combate.

## Débil contra <!-- #weak-against -->

- **Todo.** El explorador es un objetivo ideal para la caballería ligera, que además es más rápida.
- **Torres:** con 50 puntos de vida no dura mucho cerca de una.
- El [Arcángel](michael.md), [Abadón](abaddon.md) y el [behemot](behemoth.md) ponen en fuga a los exploradores inactivos.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Puesto comercial](../buildings/trading-post.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Reconocer el terreno](../commands/recon.md)
- [Dejar de explorar](../commands/stop-recon.md)
- [Entrenarse](../commands/train.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Envíalo pronto a [reconocer el terreno](../commands/recon.md) para averiguar dónde construye el enemigo.
- Con el catalejo, aposta exploradores en las cimas junto al camino del enemigo: son un puesto de vigilancia barato.
- Deja uno quieto cerca de tu frontera para que te avise de los ataques.
