---
title: Grande prêtresse
order: 10
translation-of: 777c3248eb31
---

# Grande prêtresse

<!-- gen:icon -->
![Grande prêtresse](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 or |
| Consommation de nourriture | 3 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 10 toutes les 2 s |
| Vitesse | 3,6 |
| Champ de vision | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The high priestess is the Pagan cleric from the [Sacred Grove](../buildings/temple.md). She builds the [Henge](../buildings/henge.md), turns enemy soldiers into gibbering hordes, curses the enemy, opens dark portals and can raise a ghost army. She is no fighter: 100 hit points and a 10-point blow.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Bosquet sacré](../buildings/temple.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Construit :** [Cercle de pierres](../buildings/henge.md)
- **Peut devenir ou faire apparaître :** [Horde hurlante](gibbering-horde.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Construire](../commands/build.md)
- [Halte](../commands/halt.md)
- [Créer un portail obscur](../commands/dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Brûler un infidèle](../commands/burn-unbeliever.md)
- [Réparer (grande prêtresse)](../commands/high-priestess-repair.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Métamorphoser en horde hurlante](../commands/summon-gibbering-horde.md)
- [Maudire](../commands/curse.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Armée fantôme](../commands/ghost-army.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

Her spells use a charge bar of 60 that starts empty and fills by itself at about 1 point a second, so about a minute from empty to full. Supply Wagons do not fill it. Spells reach 50 m.

- **[Build](../commands/build.md):** she builds the [Henge](../buildings/henge.md). [Repair (High Priestess)](../commands/high-priestess-repair.md) helps finish a Henge under construction, at 7.5 points a second; it does not repair a finished Henge.
- **[Polymorph to Gibbering Horde](../commands/summon-gibbering-horde.md):** a full bar (60), 60 m. The target enemy unit dies at once and a pack of [Gibbering Hordes](gibbering-horde.md) of yours appears in its place, one for every 10 hit points it had. It needs 3 free places in your population. It works on peasants, archers, spearmen, pikemen, knights, scouts, militia, monks and most other ordinary soldiers.
- **[Curse](../commands/curse.md):** 45 charge. The target and its 7 nearest comrades within 10 m do half damage for 30 s, and lose any Bless.
- **[Create Dark Portal](../commands/dark-portal.md):** 60 charge. A passage to one of your possessed peasants, open about 120 s or until units with 1200 hit points in all have gone through. Needs an [Arcanum](../buildings/arcanum.md).
- **[Ghost Army](../commands/ghost-army.md)** and **[Burn Unbeliever](../commands/burn-unbeliever.md)** (burns a peasant preaching heresy).
- **Arrow armour:** arrows and javelins do only a quarter of their damage.
- **Fizzle:** enemy spells aimed at units within 50 m of her fail.

## Fort contre <!-- #strong-against -->

- **Big single units.** Polymorph kills a knight or a pikeman outright and gives you hordes for it: the bigger the victim, the more hordes.
- **Archers**: her arrow armour and front armour 5 mean an arrow does her nothing from the front.

## Faible contre <!-- #weak-against -->

- **Gunners and cavalry.** A bullet does 15, a knight 24 a blow: she dies quickly.
- **Enemy clerics.** A [Priest](priest.md), a [Bishop](bishop.md), a king piece, a church or a temple within 50 m of her target makes her spells fail, and the charge is lost. [Inquisitors](inquisitor.md) burn her with double damage and can exorcise her.

## Conseils <!-- #tips -->

- Train one early on the Pagan path: you need her for the Henge.
- Save a full bar for the enemy's best unit, a knight or a heavy pikeman.
- Keep her behind your line; she is slow (3.6) and easy to catch.
