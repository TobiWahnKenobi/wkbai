---
title: Espía
order: 10
translation-of: 878aab0f2c28
---

# Espía

<!-- gen:icon -->
![Espía](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 50 oro |
| Consumo de comida | 1 |
| Puntos de vida | 120 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 3 |
| Campo de visión | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El espía actúa tras las líneas enemigas. Va disfrazado de campesino, se esconde en carretas, incendia edificios, vuela puertas y atrae a tu bando a los campesinos enemigos. Cuesta 100 de comida y 50 de oro en la [taberna](../buildings/tavern-wood.md), tiene 120 puntos de vida y ve a 50 m, pero no lucha mejor que un campesino (golpe de 15, armadura 5).

## Habilidades <!-- #abilities -->

- **Disfraz:** para el enemigo, un espía siempre parece un campesino, y los soldados enemigos no lo atacan por sí solos. Queda desenmascarado cuando lo ve un [sacerdote](priest.md) o un obispo (25 m), un inquisidor (70 m), una suma sacerdotisa (30 m), un archidruida (35 m) o un espía (50 m) del enemigo; entonces todos lo atacan. Cuando ya no ve a ninguno de ellos, vuelve a disfrazarse. Los exploradores y las torres no descubren su disfraz. Más en [disfraces y espías](../mechanics/disguises-and-spies.md).
- **[Subir a la carreta](../commands/enter-cart.md):** el espía se esconde en una carreta, un espía por carreta, y viaja en ella sin que lo vean. Sale cuando la carreta entrega su carga o la destruyen. Cada 4 segundos ves por un instante dónde está la carreta.
- **[Volar las puertas](../commands/blow-open-gates.md):** 10 segundos junto a una puerta fortificada enemiga la destruyen por completo.
- **[Espiar a la infantería](../commands/spy-on-infantry.md):** 5 segundos junto a un cuartel o un salón de los guerreros enemigo muestran en el mapa durante un rato a todos los soldados de a pie de ese jugador.
- **[Incendiar](../commands/arson.md):** 15 segundos junto a un edificio enemigo le prenden fuego.
- **[Misión sagrada](../commands/start-mission.md):** una vez que has construido un [monasterio](../buildings/monastery.md), cada 20 segundos el campesino enemigo más cercano a menos de 25 m viene a rezar con el espía, camina hasta tu monasterio y se convierte en tu [arquero](archer.md), [escudero](mounted-spearman.md) o [lancero](spearman.md) (mientras no llegues a tu límite de población). [Dejar de convertir campesinos enemigos](../commands/stop-mission.md) le pone fin.

## Fuerte contra <!-- #strong-against -->

- **Puertas fortificadas y edificios**, por sus artimañas más que por su espada.
- **Campesinos enemigos**, que su misión convierte en soldados tuyos.

## Débil contra <!-- #weak-against -->

- **Clérigos y hechiceros** que lo desenmascaran, y después cualquier soldado.
- En combate abierto pierde contra casi todo.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Taberna](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Puede convertirse en, o hacer aparecer:** [Arquero](archer.md), [Escudero](mounted-spearman.md), [Lancero](spearman.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Subir a la carreta](../commands/enter-cart.md)
- [Alto](../commands/halt.md)
- [Volar las puertas](../commands/blow-open-gates.md)
- [Espiar a la infantería](../commands/spy-on-infantry.md)
- [Interrogar](../commands/interrogate.md)
- [Incendiar](../commands/arson.md)
- [Atacar](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Guarnecer](../commands/garrison.md)
- [Reponer munición](../commands/resupply.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Misión sagrada](../commands/start-mission.md)
- [Dejar de convertir campesinos enemigos](../commands/stop-mission.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Abre una puerta enemiga con [Volar las puertas](../commands/blow-open-gates.md) justo cuando llegue tu ejército.
- Entra en una ciudad enemiga dentro de una carreta y escabúllete cuando entregue su carga.
- Comprueba si hay sacerdotes enemigos antes de enviar a un espía: basta con que uno lo vea para descubrirlo.
- Tus propios sacerdotes y espías desenmascaran a los espías enemigos; ten uno cerca de tus cuarteles y puertas.
