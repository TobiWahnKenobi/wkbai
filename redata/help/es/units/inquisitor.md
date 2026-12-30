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

The inquisitor is the Imperial witch hunter from the [Cathedral](../buildings/cathedral-stone.md). He burns heretics, exorcises and banishes demons, and throws holy fire at enemies from 70 m. He has 100 hit points, armour 5 at the front and arrow armour.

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

His powers use his own charge bar of 90, which fills by itself at about 1 point a second. Supply Wagons do not fill it.

- **[Holy Flame](../commands/holy-fire.md):** 15 charge a shot, so 6 shots from full. About one shot every 5 s, range 70 m, a clear line of sight needed. 30 damage and 25 structure damage; units within 8 m of the hit take a tenth. **Against demons it does double damage.**
- **[Exorcise Demons](../commands/exorcism.md):** 15 charge, 70 m, on a demon only. 200 damage, shared among the demons of that player within 10 m of the target: a lone demon takes all 200.
- **[Banish Demon](../commands/banish.md):** 50 m, needs at least 20 charge. It costs 1 charge for every 17 hit points the demon has left; if you have enough, the demon is sent back to its owner's palace.
- **[Burn a Heretic](../commands/burn-heretic.md):** walks up to a peasant preaching heresy and burns him.
- **[Pray](../commands/pray-at-church.md)** at a Church (piety 4: worshippers bring back more) and **[Pray for Righteousness](../commands/pray-for-righteousness.md)** at a Cathedral, which fills the pool for the [Bishop](bishop.md)'s acts of God, about 0.9 a second per inquisitor.

Demons are the Gibbering Horde, Succubus, High Priestess, Arch Druid, Spider Demon, DeathWyrm, Fomorian Beast, the elementals, the Behemoth and Abaddon.

## Fuerte contra <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Pagan magic users and monsters.** Holy flame does 58 to an [Arch Druid](arch-druid.md) or a Spider Demon, 55 to a [Succubus](succubus.md) or a [High Priestess](high-priestess.md), 35 even to a Behemoth or Abaddon. An exorcism does up to 200.
- **Archers**: his arrow armour means an arrow does him nothing from the front. The game rates him well against archers and siege engines.

## Débil contra <!-- #weak-against -->

- **Ordinary soldiers.** Against a knight his holy flame does only 18, and he has 100 hit points: a knight does him 24 a blow, a bullet 15.
- **Running dry**: 6 shots, then about 15 s for each new one.

## Consejos <!-- #tips -->

- Send inquisitors after enemy succubi, druids, priestesses and monsters; that is where they pay.
- Save an exorcism for the biggest demon, or for a tight group of them.
- Keep heavy infantry in front of him; he cannot hold a line.
