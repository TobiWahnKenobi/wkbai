---
title: Guerrier saint
order: 10
translation-of: 8a8197dd9685
---

# Guerrier saint

<!-- gen:icon -->
![Guerrier saint](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 20 or |
| Consommation de nourriture | 2 |
| Points de vie | 180 |
| Armure | 12 (avant 16, côtés 9, arrière 6) |
| Attaque au corps à corps | 37 toutes les 2,5 s |
| Vitesse | 8,5 |
| Champ de vision | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The Holy Warrior is a holy knight from the [Holy Chapter](../buildings/holy-chapter.md): 180 hit points, a 37-point blow every 2.5 seconds, speed 8.5 and good armour all round (16 at the front, 9 on the sides, 6 behind), for 100 food and 20 gold. It is heavy cavalry that also heals and fights demons.

## Capacités <!-- #abilities -->

- **[Heal](../commands/monastic-knight-heal.md):** costs 10 charge a second and heals one ally within 5 m by 15 hit points a second (25 after [Surgery](../upgrades/surgery.md)). A full charge bar (30) gives three ticks, 45 hit points. When the patient is whole it moves on to the nearest wounded ally within 30 m. Siege engines and other repairable units can't be healed this way.
- **Heals itself** when it stands idle, hurt and with no enemy within 30 m, as long as it has charge.
- **[Exorcise Demons](../commands/exorcism.md):** 20 damage to a demonic unit within 70 m, shared with the target's demonic comrades within 10 m. It costs 15 charge.
- **Holy protection:** enemy spells fail on your units within 50 m of a Holy Warrior (Charm, Possess, Berserker Rage). It can't be charmed itself.
- The charge bar refills by about 1 a second.

## Fort contre <!-- #strong-against -->

- **Archers and gunners**: 35 a blow to an [Archer](archer.md); 32 to a [Mangonel](mangonel.md).
- **Missiles**: arrows do little through armour 16 (an [Archer](archer.md) does 1, a [Huntress of the Dawn](pagan-archer.md) 4).
- **Pagan casters and demons** such as the [Succubus](succubus.md), which it hits hard and whose spells it blocks.

## Faible contre <!-- #weak-against -->

- **Formed pikes from the front**: a [Warrior of the Sun](pagan-pikeman.md) does 24 a blow, and a formed line makes it break off after one blow unless it is in a Wedge.
- **Monsters and giants**: a [Stone Elemental](stone-elemental-large.md) or the [Imperial War Elephant](war-elephant.md) outclass it.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Saint chapitre](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Saint chapitre](../buildings/holy-chapter.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](../buildings/maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Distribuer des rations (baron Artos, formation)](../commands/artos-formation-supply.md)
- [Soigner](../commands/monastic-knight-heal.md)
- [Exorciser les démons](../commands/exorcism.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Use [Heal](../commands/monastic-knight-heal.md) between fights to patch up the army; leave it idle out of reach of the enemy and it heals itself.
- Ride with your army against Pagans: its presence makes enemy succubus spells fail.
- Charge archers and engines in a [Wedge](../commands/formation.md) for a triple first blow.
