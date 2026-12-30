---
title: Campesino
order: 10
translation-of: cd5a37419540
---

# Campesino

<!-- gen:icon -->
![Campesino](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 50 comida |
| Puntos de vida | 80 |
| Armadura | 5 (frente 1, costados 0, retaguardia 0) |
| Ataque cuerpo a cuerpo | 5 cada 2 s |
| Velocidad | 4 |
| Campo de visión | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El campesino es el trabajador de tu ciudad. Los campesinos recolectan comida, madera, piedra y oro, los llevan a un almacén (10 cada vez), levantan todos los edificios y reparan lo que está dañado. Por 50 de comida cada uno son baratos, y no consumen comida, pero con 80 puntos de vida, armadura 1 en el frente y nada en el resto y un golpe de 5, mueren enseguida ante cualquier soldado.

![Campesinos talando árboles y labrando](shot:gamedata-peasants-at-work)

## Habilidades <!-- #abilities -->

- **[Reclutar campesinos en la milicia](../commands/convert-to-militia.md):** el campesino va a tu casa señorial o aldea más cercana y se une a la [milicia](militia.md), sin coste alguno.
- **[Apagar el fuego](../commands/extinguish.md):** los campesinos apagan tus edificios en llamas, dos como máximo en cada uno; cada campesino elige el fuego más cercano a menos de 70 m y después se pone a reparar el edificio.
- **[Reparar (unidad)](../commands/repair-character.md):** arregla tus máquinas de asedio, carretas y barcos, 3 puntos de vida cada vez por 1 de madera.
- **[Sacrificio al Hombre de mimbre](../commands/wickerman-sacrifice.md):** cuando un rito pagano necesita víctimas, el campesino baila hasta morir; cada uno aporta 10 al rito.
- **Pánico:** un campesino herido que no tenga orden de atacar se aleja corriendo 15 m de su atacante.
- **Peligro de la magia:** una [súcubo](succubus.md) enemiga puede poseer a un campesino y convertirlo en hereje; sus sermones hacen que los campesinos cercanos dejen de trabajar. Un [sacerdote](priest.md) acaba con ello con la orden [Quemar a un hereje](../commands/burn-heretic.md).

## Fuerte contra <!-- #strong-against -->

- Nada. Un campesino solo lucha para defenderse.

## Débil contra <!-- #weak-against -->

- **Todo.** Lo peor son la caballería ligera y los saqueadores: un [bárbaro vandavar](vandavar.md) mata a un campesino en cuatro golpes, y si este iba cargado, el saqueador se queda con sus bienes.
- El [Arcángel](michael.md), [Abadón](abaddon.md) y el [behemot](behemoth.md) ponen en fuga a los campesinos en cuanto los ven.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Aldea](../buildings/village-wood.md), [Casa señorial](../buildings/manor.md), [Castillo imperial](../buildings/castle-celestial.md), [Castillo pagano](../buildings/castle-pagan.md), [Castillo renacentista](../buildings/castle-tech.md), [Palacio imperial](../buildings/palace-celestial.md), [Palacio pagano](../buildings/palace-pagan.md), [Palacio renacentista](../buildings/palace-tech.md), [Torreón imperial](../buildings/keep-celestial.md), [Torreón pagano](../buildings/keep-pagan.md), [Torreón renacentista](../buildings/keep-tech.md)
- **Procede de:** [Convertir en campesino](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada más que el edificio que la entrena y el coste.
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Construye:** [Casa señorial](../buildings/manor.md), [Almacén](../buildings/warehouse-stone.md), [Aldea](../buildings/village-wood.md), [Granja normal](../buildings/standard-farm.md), [Tienda](../buildings/shop-stone.md), [Banco](../buildings/bank.md), [Cuartel](../buildings/barracks-stone.md), [Muñeco de entrenamiento](../buildings/training-dummy.md), [Establo](../buildings/stables.md), [Armería](../buildings/armoury-stone.md), [Puerto](../buildings/dock-wood.md), [Puesto comercial](../buildings/trading-post.md), [Taberna](../buildings/tavern-wood.md), [Salón de los guerreros](../buildings/hall-of-warriors.md), [Herrería](../buildings/blacksmith.md), [Árbol de mayo](../buildings/maypole.md), [Casa de los gremios](../buildings/guildhall-stone.md), [Iglesia](../buildings/church-stone.md), [Arboleda sagrada](../buildings/temple.md), [Molino de viento](../buildings/windmill.md), [Aserradero](../buildings/sawmill.md), [Monasterio](../buildings/monastery.md), [Templo de la Luna](../buildings/black-mass.md), [Observatorio](../buildings/observatory.md), [Catedral](../buildings/cathedral-stone.md), [El Hombre de mimbre](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [Universidad](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Estatua del Arcángel](../buildings/michael-statue.md), [Torre de vigilancia](../buildings/watch-tower.md), [Fuerte](../buildings/fort-wood.md), [Fortaleza santa](../buildings/fort-stone.md), [Puerta de la empalizada](../buildings/stockade-gatehouse-closed.md), [Puerta del muro fortificado](../buildings/unaligned-gatehouse-closed.md), [Puerta del muro almenado](../buildings/technological-gatehouse-closed.md), [Puerta de la muralla](../buildings/celestial-gatehouse-closed.md), [Empalizada](../buildings/stockade.md), [Muro fortificado](../buildings/unaligned-wall.md), [Muro almenado](../buildings/technological-wall.md), [Muralla](../buildings/celestial-wall.md)
- **Puede convertirse en, o hacer aparecer:** [Milicia](militia.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Apagar el fuego](../commands/extinguish.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Reparar (unidad)](../commands/repair-character.md)
- [Terminar el edificio](../commands/finish-building.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Reclutar campesinos en la milicia](../commands/convert-to-militia.md)
- [Recoger materiales](../commands/chop-tree.md)
- [Extraer piedra](../commands/mine.md)
- [Extraer oro](../commands/mine-gold.md)
- [Granja](../commands/farm.md)
- [Comerciar en la tienda](../commands/shop.md)
- [Recoger el saco de recursos (campesino)](../commands/peasant-pick-up-sack.md)
- [Entregar recursos (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Sacrificio al Hombre de mimbre](../commands/wickerman-sacrifice.md)
- [Construir](../commands/build.md)
- [Reparar](../commands/repair.md)
- [Terminar el muro](../commands/finish-wall.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Al principio, no dejes de entrenar campesinos en la casa señorial y las aldeas: más trabajadores significa más de todo después.
- Cuando lleguen saqueadores, [toca la campana de la casa señorial](../commands/ring-bell.md) para que los campesinos se pongan a cubierto, o ármalos con [Reclutar campesinos en la milicia](../commands/convert-to-militia.md); sin armas pierden todos los combates.
- El campesino construye todos los edificios de la ciudad; de las máquinas de asedio y las trampas se encarga el [zapador](sapper.md).
- Contra los paganos, ten un sacerdote cerca de los campos para desenmascarar a los campesinos poseídos.
