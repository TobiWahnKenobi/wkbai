---
title: Lance-fusées
order: 10
translation-of: a64f5d62baec
---

# Lance-fusées

<!-- gen:icon -->
![Lance-fusées](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 500 bois, 500 or |
| Durée de construction | 80 s |
| Consommation de nourriture | 2 |
| Points de vie | 400 |
| Armure | 5 (avant 5, côtés 5, arrière 5) |
| Attaque au corps à corps | 20 toutes les 6 s |
| Champ de vision | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le lance-fusées tire des fusées qui ignorent l'armure. Un [sapeur](sapper.md) le construit pour 500 bois et 500 or en 80 secondes, après la recherche [Fusées de guerre](../upgrades/rocketry.md). Il a 400 points de vie et une armure de 5, et il est attelé à sa sortie : il faut le mettre en batterie pour tirer, et il ne peut alors plus se déplacer.

## Capacités <!-- #abilities -->

- **[Tirer une fusée](../commands/fire-rocket.md) :** de 25 m à 200 m. Une fusée retire 150 points de vie et 250 points de solidité à tout ce qui se trouve à moins de 10 m du point d'impact, et 60 points de vie et 80 points de solidité à tout ce qui se trouve à moins de 30 m. L'unité ou le bâtiment touché en perd encore 150 et 250. L'armure, les recherches et la résistance aux flèches ne comptent pas, et vos propres unités et celles de vos alliés sont touchées aussi.
- **Munitions :** une fusée par barre de charge pleine ; la barre se remplit en 38 secondes environ, plus vite près d'un [chariot de ravitaillement](supply-wagon.md).
- **[Atteler](../commands/limber.md)** (5 secondes) le prépare au déplacement, à une vitesse de 3 ; **[Mettre en batterie](../commands/unlimber.md)** le remet en position de tir. Il ne peut pas tirer tant qu'il est attelé.
- En batterie, les flèches ne lui font qu'un quart de leurs dégâts.

## Fort contre <!-- #strong-against -->

- **Les formations serrées** : une seule fusée peut anéantir tout un bloc d'hommes.
- **Les cibles lourdement protégées** : l'[Archange](michael.md), les géants, les éléphants et la [légion des morts-vivants](undead-legion.md) subissent tous les dégâts.
- **Les bâtiments** : 580 points de solidité au bâtiment touché.

## Faible contre <!-- #weak-against -->

- **La cavalerie** : un [chevalier](knight.md) lui inflige 24 par coup, et il ne peut ni tirer à moins de 25 m ni fuir quand il est en batterie.
- **Sa cadence lente** : une fusée toutes les 38 secondes.
- **Vos propres troupes** près de la cible.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Fusées de guerre](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Interroger](../commands/interrogate.md)
- [Atteler](../commands/limber.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Tirer une fusée](../commands/fire-rocket.md)
- [Halte](../commands/halt.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Mettre en batterie](../commands/unlimber.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Attelez-le](../commands/limber.md) pour le déplacer et [mettez-le en batterie](../commands/unlimber.md) pour tirer ; choisissez son emplacement à l'avance.
- Tirez dans les formations ennemies avant que vos troupes n'arrivent au contact, jamais dans une mêlée.
- Protégez-le de près : une fois en batterie, il ne peut pas s'échapper.
