---
title: Inquisiteur
order: 10
translation-of: baeb7710b483
---

# Inquisiteur

<!-- gen:icon -->
![Inquisiteur](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 50 or |
| Consommation de nourriture | 6 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Attaque à distance | 30 toutes les 5 s, portée 70 m |
| Dégâts aux bâtiments | 25 par projectile |
| Vitesse | 4 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The inquisitor is the Imperial witch hunter from the [Cathedral](../buildings/cathedral-stone.md). He burns heretics, exorcises and banishes demons, and throws holy fire at enemies from 70 m. He has 100 hit points, armour 5 at the front and arrow armour.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cathédrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Statue de l'Archange](../buildings/michael-statue.md) ou construire : [Observatoire](../buildings/observatory.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Brûler un hérétique](../commands/burn-heretic.md)
- [Exorciser les démons](../commands/exorcism.md)
- [Bannir le démon](../commands/banish.md)
- [Interroger](../commands/interrogate.md)
- [Flamme sacrée](../commands/holy-fire.md)
- [Prier](../commands/pray-at-church.md)
- [Prier pour la vertu](../commands/pray-for-righteousness.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

His powers use his own charge bar of 90, which fills by itself at about 1 point a second. Supply Wagons do not fill it.

- **[Holy Flame](../commands/holy-fire.md):** 15 charge a shot, so 6 shots from full. About one shot every 5 s, range 70 m, a clear line of sight needed. 30 damage and 25 structure damage; units within 8 m of the hit take a tenth. **Against demons it does double damage.**
- **[Exorcise Demons](../commands/exorcism.md):** 15 charge, 70 m, on a demon only. 200 damage, shared among the demons of that player within 10 m of the target: a lone demon takes all 200.
- **[Banish Demon](../commands/banish.md):** 50 m, needs at least 20 charge. It costs 1 charge for every 17 hit points the demon has left; if you have enough, the demon is sent back to its owner's palace.
- **[Burn a Heretic](../commands/burn-heretic.md):** walks up to a peasant preaching heresy and burns him.
- **[Pray](../commands/pray-at-church.md)** at a Church (piety 4: worshippers bring back more) and **[Pray for Righteousness](../commands/pray-for-righteousness.md)** at a Cathedral, which fills the pool for the [Bishop](bishop.md)'s acts of God, about 0.9 a second per inquisitor.

Demons are the Gibbering Horde, Succubus, High Priestess, Arch Druid, Spider Demon, DeathWyrm, Fomorian Beast, the elementals, the Behemoth and Abaddon.

## Fort contre <!-- #strong-against -->

Damage numbers below are per blow or per shot, before research, experience, height and formation bonuses: the attack minus the armour on the side that is hit (see [Combat](../mechanics/combat.md)).

- **Pagan magic users and monsters.** Holy flame does 58 to an [Arch Druid](arch-druid.md) or a Spider Demon, 55 to a [Succubus](succubus.md) or a [High Priestess](high-priestess.md), 35 even to a Behemoth or Abaddon. An exorcism does up to 200.
- **Archers**: his arrow armour means an arrow does him nothing from the front. The game rates him well against archers and siege engines.

## Faible contre <!-- #weak-against -->

- **Ordinary soldiers.** Against a knight his holy flame does only 18, and he has 100 hit points: a knight does him 24 a blow, a bullet 15.
- **Running dry**: 6 shots, then about 15 s for each new one.

## Conseils <!-- #tips -->

- Send inquisitors after enemy succubi, druids, priestesses and monsters; that is where they pay.
- Save an exorcism for the biggest demon, or for a tight group of them.
- Keep heavy infantry in front of him; he cannot hold a line.
