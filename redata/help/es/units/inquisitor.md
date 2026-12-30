---
title: Inquisidor
order: 10
translation-of: 3bec3818ffc0
---

# Inquisidor

<!-- gen:icon -->
![Inquisidor](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 comida, 50 oro |
| Consumo de comida | 6 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Ataque a distancia | 30 cada 5 s, alcance 70 m |
| Daño a edificios | 25 por proyectil |
| Velocidad | 4 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El inquisidor es el cazador de brujas imperial de la [catedral](../buildings/cathedral-stone.md). Quema herejes, exorciza y destierra demonios, y lanza fuego sagrado a los enemigos desde 70 m. Tiene 100 puntos de vida, armadura 5 en el frente y armadura contra flechas.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Catedral](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Estatua del Arcángel](../buildings/michael-statue.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [No disparar](../commands/hold-fire.md)
- [Quemar a un hereje](../commands/burn-heretic.md)
- [Exorcizar demonios](../commands/exorcism.md)
- [Desterrar al demonio](../commands/banish.md)
- [Interrogar](../commands/interrogate.md)
- [Llama sagrada](../commands/holy-fire.md)
- [Rezar](../commands/pray-at-church.md)
- [Rezar por la virtud](../commands/pray-for-righteousness.md)
- [Reponer munición](../commands/resupply.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Sus poderes gastan su propia barra de carga de 90, que se llena sola a razón de alrededor de 1 punto por segundo. Los carros de suministros no la llenan.

- **[Llama sagrada](../commands/holy-fire.md):** 15 de carga por disparo, así que 6 disparos con la barra llena. Más o menos un disparo cada 5 s, alcance 70 m; necesita una línea de visión despejada. 30 de daño y 25 de daño estructural; las unidades a menos de 8 m del impacto reciben una décima parte. **Contra los demonios hace el doble de daño.**
- **[Exorcizar demonios](../commands/exorcism.md):** 15 de carga, 70 m, solo contra un demonio. 200 de daño, repartidos entre los demonios de ese jugador a menos de 10 m del objetivo: un demonio solo recibe los 200 enteros.
- **[Desterrar al demonio](../commands/banish.md):** 50 m, necesita al menos 20 de carga. Cuesta 1 de carga por cada 17 puntos de vida que le queden al demonio; si tienes suficiente, el demonio vuelve al palacio de su dueño.
- **[Quemar a un hereje](../commands/burn-heretic.md):** se acerca a un campesino que predica la herejía y lo quema.
- **[Rezar](../commands/pray-at-church.md)** en una iglesia (devoción 4: los fieles vuelven con más) y **[Rezar por la virtud](../commands/pray-for-righteousness.md)** en una catedral, que llena la reserva para los Actos de Dios del [obispo](bishop.md), alrededor de 0,9 por segundo e inquisidor.

Son demonios la horda aullante, el súcubo, la suma sacerdotisa, el archidruida, el demonio araña, el gusano de la muerte, la bestia fomoriana, los elementales, el Behemot y Abadón.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Magos y monstruos paganos.** La llama sagrada hace 58 a un [archidruida](arch-druid.md) o a un demonio araña, 55 a un [súcubo](succubus.md) o a una [suma sacerdotisa](high-priestess.md) y 35 incluso a un Behemot o a Abadón. Un exorcismo hace hasta 200.
- **Arqueros**: gracias a su armadura contra flechas, una flecha no le hace nada de frente. El juego lo considera eficaz contra los arqueros y las máquinas de asedio.

## Débil contra <!-- #weak-against -->

- **Soldados corrientes.** Contra un caballero su llama sagrada solo hace 18, y él tiene 100 puntos de vida: un caballero le hace 24 por golpe y una bala 15.
- **Quedarse sin carga**: 6 disparos, y después unos 15 s para cada uno nuevo.

## Consejos <!-- #tips -->

- Manda a los inquisidores contra los súcubos, druidas, sacerdotisas y monstruos enemigos; ahí es donde rinden.
- Reserva el exorcismo para el demonio más grande o para un grupo de ellos muy junto.
- Pon infantería pesada delante de él; no puede defender una línea.
