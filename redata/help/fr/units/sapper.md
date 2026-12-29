---
title: Sapeur
order: 10
translation-of: 873e65f8e7b7
---

# Sapeur

<!-- gen:icon -->
![Sapeur](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 150 nourriture, 25 or |
| Consommation de nourriture | 1 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Dégâts aux bâtiments | 20 par coup |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The sapper is the army's engineer. It puts up siege engines ([Battering Rams](battering-ram.md), [Siege Towers](siege-tower.md), [Trebuchets](trebuchet.md), [Rocket Launchers](rocket-launcher.md)), wooden [Palings](../buildings/palings.md), [Training Dummies](../buildings/training-dummy.md) and explosive mines, and repairs engines in the field. It costs 150 food and 25 gold at the [Armoury](../buildings/armoury-stone.md) and has 100 hit points; its own blows do 20 structural damage to buildings.

## Capacités <!-- #abilities -->

- **Explosive mine:** after the [Explosive Mine](../upgrades/explosive-mine.md) research (100 gold at the Armoury) each sapper can plant one [mine](../buildings/explosive-mine.md), free and in half a second. Planting a new one removes its old one, and the mine goes when the sapper dies.
- **[Explosive Mine](../commands/detonate-mine.md) (detonate):** the sapper lights a fuse that runs to the mine. The blast hits every unit and building within 30 m, of any side, for up to 480 hit points and 300 structure at the centre, less farther out. The sapper can then plant another.
- **[Defuse](../commands/defuse-mine.md):** 5 seconds next to any mine remove it.
- **[Repair (Character)](../commands/repair-character.md):** mends siege engines, carts and boats, 3 hit points at a time for 1 wood.
- **[Repair (Sapper)](../commands/sapper-repair.md):** speeds up building your Palings.
- **Palings** (20 wood, 5 seconds to build) are a fence no unit can cross. Your archers don't skirmish away from enemies when Palings stand in front of them.

## Fort contre <!-- #strong-against -->

- **Walls and buildings**, through the engines it builds and its mines.
- **Packed troops** that walk over a mine.

## Faible contre <!-- #weak-against -->

- **Any soldier**: it has 100 hit points and armour 5.
- **Your own troops** near its mine: the blast spares no one.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Armurerie](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Construit :** [Mine explosive](../buildings/explosive-mine.md), [Mannequin d'entraînement](../buildings/training-dummy.md), [Clôture de pieux](../buildings/palings.md), [Bélier](battering-ram.md), [Tour de siège](siege-tower.md), [Trébuchet](trebuchet.md), [Lance-fusées](rocket-launcher.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Mine explosive](../commands/detonate-mine.md)
- [Désamorcer](../commands/defuse-mine.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Réparer (unité)](../commands/repair-character.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Construire](../commands/build.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Réparer (sapeur)](../commands/sapper-repair.md)
- [Terminer le bâtiment](../commands/finish-building.md)
- [Terminer le mur](../commands/finish-wall.md)
- [Réparer le mur](../commands/repair-wall.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Aborder le navire](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Take sappers with the army: the siege engines are built on the spot, close to the walls you want to break.
- Plant a mine in a gateway or a narrow pass, pull your men back past 30 m, and detonate when the enemy is on it.
- Ring your archers with Palings so cavalry can't reach them.
