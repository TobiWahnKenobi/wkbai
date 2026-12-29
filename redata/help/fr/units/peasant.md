---
title: Paysan
order: 10
translation-of: 99d7b425cef8
---

# Paysan

<!-- gen:icon -->
![Paysan](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 50 nourriture |
| Points de vie | 80 |
| Armure | 5 (avant 1, côtés 0, arrière 0) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The peasant is the worker of your town. Peasants gather food, wood, stone and gold, carry it to a store (10 at a time), put up every building and repair what is damaged. At 50 food each they are cheap, and they cost no food upkeep, but with 80 hit points, armour 1 at the front and none elsewhere and a 5-point blow they die quickly to any soldier.

![Peasants chopping wood and farming](shot:gamedata-peasants-at-work)

## Capacités <!-- #abilities -->

- **[Conscript Peasant into Militia](../commands/convert-to-militia.md):** the peasant walks to your nearest Manor or Village and becomes [Militia](militia.md), at no cost.
- **[Extinguish Fire](../commands/extinguish.md):** peasants put out your burning buildings, two at most on each; a peasant picks the nearest fire within 70 m and then goes on to repair the building.
- **[Repair (Character)](../commands/repair-character.md):** mends your siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Wickerman Sacrifice](../commands/wickerman-sacrifice.md):** for a Pagan rite that needs victims, the peasant dances to its death; each one adds 10 to the rite.
- **Panic:** a peasant that is hurt, and not under an attack order, runs 15 m away from its attacker.
- **Danger from magic:** an enemy [Succubus](succubus.md) can possess a peasant and turn it into a heretic, whose preaching makes nearby peasants stop work. A [Priest](priest.md) ends it with [Burn a Heretic](../commands/burn-heretic.md).

## Fort contre <!-- #strong-against -->

- Nothing. A peasant fights only to defend itself.

## Faible contre <!-- #weak-against -->

- **Everything.** Light cavalry and raiders are the worst: a [Vandavar Barbarian](vandavar.md) kills one in four blows, and kills of loaded workers hand their goods to the raider.
- The [Archangel](michael.md) and similar demons make peasants flee on sight.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Château de la Renaissance](../buildings/castle-tech.md), [Château impérial](../buildings/castle-celestial.md), [Château païen](../buildings/castle-pagan.md), [Donjon de la Renaissance](../buildings/keep-tech.md), [Donjon impérial](../buildings/keep-celestial.md), [Donjon païen](../buildings/keep-pagan.md), [Manoir](../buildings/manor.md), [Palais de la Renaissance](../buildings/palace-tech.md), [Palais impérial](../buildings/palace-celestial.md), [Palais païen](../buildings/palace-pagan.md), [Village](../buildings/village-wood.md)
- **Provient de :** [Renvoyer aux champs](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Construit :** [Manoir](../buildings/manor.md), [Entrepôt](../buildings/warehouse-stone.md), [Village](../buildings/village-wood.md), [Ferme ordinaire](../buildings/standard-farm.md), [Boutique](../buildings/shop-stone.md), [Banque](../buildings/bank.md), [Caserne](../buildings/barracks-stone.md), [Mannequin d'entraînement](../buildings/training-dummy.md), [Écurie](../buildings/stables.md), [Armurerie](../buildings/armoury-stone.md), [Port](../buildings/dock-wood.md), [Comptoir](../buildings/trading-post.md), [Taverne](../buildings/tavern-wood.md), [Salle des guerriers](../buildings/hall-of-warriors.md), [Forge](../buildings/blacksmith.md), [Arbre de mai](../buildings/maypole.md), [Maison des guildes](../buildings/guildhall-stone.md), [Église](../buildings/church-stone.md), [Bosquet sacré](../buildings/temple.md), [Moulin à vent](../buildings/windmill.md), [Scierie](../buildings/sawmill.md), [Monastère](../buildings/monastery.md), [Temple de la Lune](../buildings/black-mass.md), [Observatoire](../buildings/observatory.md), [Cathédrale](../buildings/cathedral-stone.md), [L'Homme d'osier](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [Université](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Statue de l'Archange](../buildings/michael-statue.md), [Tour de guet](../buildings/watch-tower.md), [Fort](../buildings/fort-wood.md), [Forteresse sainte](../buildings/fort-stone.md), [Porte de la palissade](../buildings/stockade-gatehouse-closed.md), [Porte du mur fortifié](../buildings/unaligned-gatehouse-closed.md), [Porte du mur crénelé](../buildings/technological-gatehouse-closed.md), [Porte du rempart](../buildings/celestial-gatehouse-closed.md), [Palissade](../buildings/stockade.md), [Mur fortifié](../buildings/unaligned-wall.md), [Mur crénelé](../buildings/technological-wall.md), [Rempart](../buildings/celestial-wall.md)
- **Peut devenir ou faire apparaître :** [Milice](militia.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Éteindre le feu](../commands/extinguish.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Réparer (unité)](../commands/repair-character.md)
- [Terminer le bâtiment](../commands/finish-building.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Enrôler les paysans dans la milice](../commands/convert-to-militia.md)
- [Récolter des matériaux](../commands/chop-tree.md)
- [Extraire de la pierre](../commands/mine.md)
- [Extraire de l'or](../commands/mine-gold.md)
- [Cultiver](../commands/farm.md)
- [Commercer à la boutique](../commands/shop.md)
- [Ramasser le sac de ressources (paysan)](../commands/peasant-pick-up-sack.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Sacrifice à l'Homme d'osier](../commands/wickerman-sacrifice.md)
- [Construire](../commands/build.md)
- [Réparer](../commands/repair.md)
- [Terminer le mur](../commands/finish-wall.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Keep the Manor and Villages training peasants early on: more workers means more of everything later.
- When raiders come, [ring the Manor's bell](../commands/ring-bell.md) so the peasants take shelter, or arm them with [Conscript Peasant into Militia](../commands/convert-to-militia.md); bare peasants lose every fight.
- A peasant builds every town building; the [Sapper](sapper.md) builds the siege engines and traps instead.
- Against Pagans, keep a priest near the fields to unmask possessed peasants.
