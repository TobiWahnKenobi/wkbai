---
title: Suma sacerdotisa
order: 10
translation-of: efb143ebc49c
---

# Suma sacerdotisa

<!-- gen:icon -->
![Suma sacerdotisa](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 50 oro |
| Consumo de comida | 3 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 10 cada 2 s |
| Velocidad | 3,6 |
| Campo de visión | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

La suma sacerdotisa es la clériga pagana de la [arboleda sagrada](../buildings/temple.md). Construye el [círculo de piedras](../buildings/henge.md), convierte a los soldados enemigos en hordas aullantes, maldice al enemigo, abre portales oscuros y puede alzar un ejército fantasma. No es una combatiente: 100 puntos de vida y un golpe de 10.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Arboleda sagrada](../buildings/temple.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construye:** [Círculo de piedras](../buildings/henge.md)
- **Puede convertirse en, o hacer aparecer:** [Horda aullante](gibbering-horde.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Construir](../commands/build.md)
- [Alto](../commands/halt.md)
- [Crear un portal oscuro](../commands/dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Quemar al infiel](../commands/burn-unbeliever.md)
- [Reparar (suma sacerdotisa)](../commands/high-priestess-repair.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Metamorfosear en horda aullante](../commands/summon-gibbering-horde.md)
- [Maldecir](../commands/curse.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Ejército fantasma](../commands/ghost-army.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Sus hechizos gastan una barra de carga de 60 que empieza vacía y se llena sola a razón de alrededor de 1 punto por segundo, así que tarda cerca de un minuto en llenarse del todo. Los carros de suministros no la llenan. La maldición alcanza 50 m y la transformación, 60 m.

- **[Construir](../commands/build.md):** construye el [círculo de piedras](../buildings/henge.md). [Reparar (suma sacerdotisa)](../commands/high-priestess-repair.md) ayuda a terminar un círculo de piedras en construcción, a razón de 7,5 puntos por segundo; no repara uno ya terminado.
- **[Metamorfosear en horda aullante](../commands/summon-gibbering-horde.md):** la barra llena (60), 60 m. La unidad enemiga elegida muere al instante y en su lugar aparece una manada de [hordas aullantes](gibbering-horde.md) tuyas, una por cada 10 puntos de vida que tuviera. Necesita 3 plazas libres en tu población. Funciona con campesinos, arqueros, lanceros, piqueros, caballeros, exploradores, milicianos, monjes y casi todos los demás soldados corrientes.
- **[Maldecir](../commands/curse.md):** 45 de carga. El objetivo y sus 7 compañeros más próximos a menos de 10 m hacen la mitad de daño durante 30 s y pierden cualquier bendición.
- **[Crear un portal oscuro](../commands/dark-portal.md):** 60 de carga. Un paso hasta uno de tus campesinos poseídos, abierto unos 120 s o hasta que lo hayan cruzado unidades que sumen 1200 puntos de vida. Necesita un [Arcanum](../buildings/arcanum.md).
- **[Ejército fantasma](../commands/ghost-army.md)** y **[Quemar al infiel](../commands/burn-unbeliever.md)** (quema a un campesino que predica la herejía).
- **Armadura contra flechas:** las flechas y las jabalinas solo le hacen una cuarta parte de su daño.
- **Hechizos fallidos:** los hechizos del enemigo contra unidades a menos de 50 m de ella fallan.

## Fuerte contra <!-- #strong-against -->

- **Unidades grandes y solas.** Metamorfosear mata de una vez a un caballero o a un piquero y a cambio te da hordas: cuanto más grande es la víctima, más hordas.
- **Arqueros**: con su armadura contra flechas y su armadura frontal de 5, una flecha no le hace nada de frente.

## Débil contra <!-- #weak-against -->

- **Mosqueteros y caballería.** Una bala le hace 15 y un caballero 24 por golpe: muere enseguida.
- **Clérigos enemigos.** Un [sacerdote](priest.md), un [monje](monk.md), un [obispo](bishop.md), un [inquisidor](inquisitor.md), un [guerrero santo](monastic-knight.md), un [archidruida](arch-druid.md), otra suma sacerdotisa, una Pieza del rey, una iglesia, un monasterio, una catedral o un templo a menos de 50 m de su objetivo hacen fallar sus hechizos, y la carga se pierde. Los [inquisidores](inquisitor.md) la queman con el doble de daño y pueden exorcizarla.

## Consejos <!-- #tips -->

- En la senda pagana, entrena pronto a una: la necesitas para el círculo de piedras.
- Reserva una barra llena para la mejor unidad del enemigo, un caballero o un piquero pesado.
- Mantenla detrás de tu línea; es lenta (3,6) y fácil de alcanzar.
