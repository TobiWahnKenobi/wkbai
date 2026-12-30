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

The peasant is the worker of your town. Peasants gather food, wood, stone and gold, carry it to a store (10 at a time), put up every building and repair what is damaged. At 50 food each they are cheap, and they cost no food upkeep, but with 80 hit points, armour 1 at the front and none elsewhere and a 5-point blow they die quickly to any soldier.

![Peasants chopping wood and farming](shot:gamedata-peasants-at-work)

## Habilidades <!-- #abilities -->

- **[Conscript Peasant into Militia](../commands/convert-to-militia.md):** the peasant walks to your nearest Manor or Village and becomes [Militia](militia.md), at no cost.
- **[Extinguish Fire](../commands/extinguish.md):** peasants put out your burning buildings, two at most on each; a peasant picks the nearest fire within 70 m and then goes on to repair the building.
- **[Repair (Character)](../commands/repair-character.md):** mends your siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Wickerman Sacrifice](../commands/wickerman-sacrifice.md):** for a Pagan rite that needs victims, the peasant dances to its death; each one adds 10 to the rite.
- **Panic:** a peasant that is hurt, and not under an attack order, runs 15 m away from its attacker.
- **Danger from magic:** an enemy [Succubus](succubus.md) can possess a peasant and turn it into a heretic, whose preaching makes nearby peasants stop work. A [Priest](priest.md) ends it with [Burn a Heretic](../commands/burn-heretic.md).

## Fuerte contra <!-- #strong-against -->

- Nothing. A peasant fights only to defend itself.

## Débil contra <!-- #weak-against -->

- **Everything.** Light cavalry and raiders are the worst: a [Vandavar Barbarian](vandavar.md) kills one in four blows, and kills of loaded workers hand their goods to the raider.
- The [Archangel](michael.md), [Abaddon](abaddon.md) and the [Behemoth](behemoth.md) make peasants flee on sight.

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

- Keep the Manor and Villages training peasants early on: more workers means more of everything later.
- When raiders come, [ring the Manor's bell](../commands/ring-bell.md) so the peasants take shelter, or arm them with [Conscript Peasant into Militia](../commands/convert-to-militia.md); bare peasants lose every fight.
- A peasant builds every town building; the [Sapper](sapper.md) builds the siege engines and traps instead.
- Against Pagans, keep a priest near the fields to unmask possessed peasants.
