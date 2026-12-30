---
title: Horda aullante
order: 10
translation-of: 80269b601531
---

# Horda aullante

<!-- gen:icon -->
![Horda aullante](game:interface/icons/characters/pagan_gibbering_horde.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gibbering Horde
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 30 comida |
| Consumo de comida | 2 |
| Puntos de vida | 40 |
| Armadura | 5 (frente 4, costados 2, retaguardia 0) |
| Ataque cuerpo a cuerpo | 30 cada 2,5 s |
| Velocidad | 5 |
| Campo de visión | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

The gibbering horde is a cheap Pagan creature from the [Henge](../buildings/henge.md): 30 food, 40 hit points, armour 4 at the front and 0 at the rear, but a 30-point blow every 2.5 seconds. A [High Priestess](high-priestess.md) can also turn an enemy unit into a pack of them. Hordes multiply by eating the land.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Círculo de piedras](../buildings/henge.md)
- **Procede de:** [Metamorfosear en horda aullante](../commands/summon-gibbering-horde.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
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
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Devorar](../commands/devour.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Devour](../commands/devour.md):** the horde eats a tree, a farm, a rock or a gold deposit, a little every 3 s. Gold is worth the most, then farms and rock, then trees. At 40 points (the charge bar shows them), and if you are below your population limit, a new horde splits off and goes to eat the nearest food within 100 m. Eating does not heal it.
- **Demonic:** holy fire does it double damage and [Exorcise Demons](../commands/exorcism.md) works on it.

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Cheap damage.** 30 a blow: 28 against an archer, 18 against a knight's front, 29 against its rear.
- **Siege engines and isolated cavalry**: the game rates it well against both.
- **The enemy economy**: hordes left alone eat farms, forests and mines and keep multiplying.

## Débil contra <!-- #weak-against -->

- **Everything that hits it.** 40 hit points: a knight kills it in two blows (25 each), an arrow does 11.
- **Light cavalry**: javelin riders and mounted archers shoot it down; the game rates them well against it.
- **[Inquisitors](inquisitor.md)**: holy flame does 56 to it.

## Consejos <!-- #tips -->

- Throw hordes at the enemy in numbers to soak up his attacks while your real army moves in.
- Set a few to devour gold or farms near your base to breed more for free.
- Against hordes, hunt the ones eating your land early, before they split.
