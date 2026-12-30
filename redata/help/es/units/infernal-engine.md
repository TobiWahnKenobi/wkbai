---
title: Gusano de la muerte
order: 10
translation-of: 5f4770f7e4b0
---

# Gusano de la muerte

<!-- gen:icon -->
![Gusano de la muerte](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 400 comida, 50 oro |
| Consumo de comida | 2 |
| Puntos de vida | 500 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Ataque a distancia | 70 cada 5 s, alcance 60 m |
| Daño a edificios | 60 por proyectil |
| Velocidad | 3,5 |
| Campo de visión | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El gusano de la muerte es la máquina de guerra pagana del [círculo de piedras](../buildings/henge.md): 500 puntos de vida y tres ataques a distancia, una piedra que hace 70 (60 a los edificios), una nube de veneno y un charco de babas. Cuesta 400 de comida y 50 de oro. Es lento (velocidad 3,5), tiene armadura 5 en el frente y casi ninguna por detrás, y no dispara por su cuenta hasta que se lo ordenas.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Círculo de piedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Gusano de la muerte](../upgrades/infernal-engine.md)
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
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
- [Escupir cálculo biliar](../commands/spit-projectile.md)
- [Arrojar bilis venenosa](../commands/poison-bile.md)
- [Lanzar babas](../commands/squirt-ichor.md)
- [Reponer munición](../commands/resupply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Los tres ataques alcanzan 60 m y gastan una barra de carga de 60 que empieza vacía y se rellena sola a razón de alrededor de 1 punto por segundo.

- **[Escupir cálculo biliar](../commands/spit-projectile.md):** 2 de carga por disparo. 70 de daño y 60 de daño estructural, menos la armadura. Todas las unidades a menos de 8 m del impacto, incluidas las tuyas, reciben una décima parte.
- **[Arrojar bilis venenosa](../commands/poison-bile.md):** 30 de carga. Todas las unidades a menos de 15 m de donde cae, sean del bando que sean, pierden 10 puntos de vida cada 3 s, 8 veces (hasta 80 en unos 24 s).
- **[Lanzar babas](../commands/squirt-ichor.md):** 50 de carga. Una mancha de 15 m donde todos pierden 2 puntos de vida por segundo y avanzan casi a rastras (velocidad 1) durante unos 31 s.
- **Naturaleza demoníaca:** el fuego sagrado le hace el doble de daño y [Exorcizar demonios](../commands/exorcism.md) funciona contra él.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Todo, a distancia.** 70 por piedra: 58 contra un caballero, 55 contra un [piquero imperial](man-at-arms.md).
- **Tropas amontonadas.** La bilis venenosa y las babas alcanzan formaciones enteras, a través de la armadura, y las babas las retienen en el sitio para tus demás armas.
- **Edificios**: 60 de daño estructural por piedra.

## Débil contra <!-- #weak-against -->

- **Caballería y tropas rápidas.** El juego considera muy eficaz contra él a toda la caballería; un caballero le hace 24 por golpe de frente y 28 por detrás.
- **Arqueros y mosqueteros**: no tiene armadura contra flechas, así que una flecha le hace 10 y una bala 15.
- **Tus propias tropas cerca del objetivo**: la bilis y las babas dañan a tus unidades tanto como a las del enemigo.

## Consejos <!-- #tips -->

- Mantenlo detrás de tu línea y ordénale disparar; espera órdenes.
- Cubre de babas una formación y luego dispárale piedras mientras avanza a rastras.
- Mantén a tus propias tropas lejos de la bilis y las babas.
