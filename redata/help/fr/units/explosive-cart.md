---
title: Charrette explosive
order: 10
translation-of: fc811a45e4cc
---

# Charrette explosive

<!-- gen:icon -->
![Charrette explosive](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 50 or |
| Consommation de nourriture | 3 |
| Points de vie | 200 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 10 toutes les 2 s |
| Vitesse | 5 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La charrette explosive est une bombe roulante : conduisez-la près d'une cible et donnez l'ordre [Faire exploser](../commands/trigger-explosives.md). Elle coûte 200 nourriture et 50 or à l'[armurerie](../buildings/armoury-stone.md) et nécessite un [observatoire](../buildings/observatory.md). Elle a 200 points de vie et une protection contre les flèches, mais aucune attaque.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Armurerie](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Observatoire](../buildings/observatory.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Faire exploser](../commands/trigger-explosives.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Faire exploser](../commands/trigger-explosives.md) :** allume une mèche de 30 secondes ; la barre de charge montre le compte à rebours. Tant que la mèche brûle, la charrette accélère de 5 à 8. Puis elle explose et disparaît.
- **L'explosion** touche chaque unité et chaque bâtiment à moins de 30 m, les vôtres compris, à travers toute armure : jusqu'à 480 points de vie et 300 points de solidité juste à côté, et de moins en moins jusqu'à zéro à 30 m. Le cercle affiché quand vous la sélectionnez n'est que de 20 m.
- **Les flèches enflammées** des archers ou des brûlots la font exploser aussitôt, deux fois sur trois, que la mèche soit allumée ou non.
- **Sur un navire :** si elle explose à bord d'une [cogue](cog.md), la cogue est détruite aussi.
- **Protection contre les flèches :** flèches et javelots n'infligent que le quart de leurs dégâts.

## Fort contre <!-- #strong-against -->

- **Portes fortifiées, murs et bâtiments** : 300 points de solidité au centre.
- **Formations serrées** : 480 au centre tuent tout, sauf les plus gros monstres.

## Faible contre <!-- #weak-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Être interceptée en chemin.** Un chevalier lui inflige 24 par coup, et elle ne peut pas riposter.
- **Flèches enflammées**, qui peuvent la faire sauter au milieu de vos propres troupes.

## Conseils <!-- #tips -->

- Allumez la mèche environ 30 s avant qu'elle n'atteigne la cible, et gardez vos propres troupes à plus de 30 m.
- Employez-la contre les portes fortifiées et les formations serrées.
- Tenez-la loin des archers ennemis qui ont des flèches enflammées.
