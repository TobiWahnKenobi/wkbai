---
title: Caraque
order: 10
translation-of: 564d4cf048fc
---

# Caraque

<!-- gen:icon -->
![Caraque](game:interface/icons/characters/unaligned_Mangonel_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 600 bois, 70 or |
| Consommation de nourriture | 3 |
| Points de vie | 600 |
| Armure | 15 (avant 19, côtés 19, arrière 19) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 35 toutes les 8 s, portée 150 m |
| Dégâts aux bâtiments | 25 par projectile |
| Vitesse | 6 |
| Champ de vision | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La caraque est un navire de guerre armé d'une catapulte : 600 points de vie, une armure de 19 sur toutes les faces et des pierres à 35 (25 contre les bâtiments) toutes les 8 secondes environ, de 15 m à 150 m. Elle se construit au [port](../buildings/dock-wood.md) pour 600 bois et 70 or. Elle ne transporte pas de passagers.

## Capacités <!-- #abilities -->

- **[Feu (mangonneau)](../commands/fire-mangonel.md) :** elle n'est jamais à court de pierres. Chaque pierre blesse aussi toutes les unités à moins de 8 m du point d'impact, y compris les vôtres et celles de vos alliés : un dixième de ses dégâts, moins l'armure de chacune.
- **[Réparer (au port)](../commands/docking.md) :** dans votre port ou celui d'un allié, une caraque endommagée récupère 10 points de vie par seconde, pour 1 bois chacun, jusqu'à être remise à neuf.

## Fort contre <!-- #strong-against -->

- **Les bâtiments et les troupes le long du rivage**, à 150 m de distance, hors de portée de la plupart des tours.
- **Les archers à terre** : les flèches n'ont guère d'effet sur une armure de 19.

## Faible contre <!-- #weak-against -->

- **Les tirs ennemis à courte distance** : elle ne peut rien toucher à moins de 15 m.
- Elle se bat mal bord à bord : au corps à corps, son coup n'est que de 20.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Port](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Arcanum](../buildings/arcanum.md) ou construire : [Armurerie](../buildings/armoury-stone.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Feu (mangonneau)](../commands/fire-mangonel.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Réparer (au port)](../commands/docking.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Servez-vous-en pour pilonner les bâtiments du rivage en restant hors de leur portée.
- Ramenez-la au port pour la réparer entre deux attaques.
- Attention aux éclats quand vos propres troupes combattent sur la plage.
