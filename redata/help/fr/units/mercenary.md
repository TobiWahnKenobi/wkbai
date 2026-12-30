---
title: Mercenaire
order: 10
translation-of: 8ab09b0dc874
---

# Mercenaire

<!-- gen:icon -->
![Mercenaire](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 20 or |
| Points de vie | 120 |
| Armure | 8 (avant 10, côtés 5, arrière 2) |
| Attaque au corps à corps | 25 toutes les 3 s |
| Vitesse | 3 |
| Champ de vision | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le mercenaire se paie uniquement en or (20 or à la [taverne](../buildings/tavern-wood.md)) et ne consomme pas de nourriture, ce qui le rend précieux quand les vivres manquent. Il fait partie de l'infanterie lourde : 120 points de vie, un coup à 25 toutes les 3 secondes et une armure de 10 à l'avant, 5 sur les côtés et 2 à l'arrière. Il peut aussi mettre le feu aux bâtiments.

## Capacités <!-- #abilities -->

- **[Incendier](../commands/arson.md) :** le mercenaire reste 15 secondes devant un bâtiment ennemi et y met le feu. S'il est interrompu, rien ne brûle. Un feu qui prend retire aussitôt 5 points de solidité, puis continue de brûler, s'intensifie et gagne les bâtiments à moins de 25 m jusqu'à ce que des paysans l'éteignent. Une formation qui reçoit cet ordre se disperse, et chacun de ses membres allume un feu.

## Fort contre <!-- #strong-against -->

- **Les bâtiments**, par l'incendie : le feu fait bien plus que ses 0,1 point de solidité par coup.
- **L'infanterie légère** : 23 par coup contre un [archer](archer.md) ou un [mousquetaire](gunner.md).

## Faible contre <!-- #weak-against -->

- **L'infanterie lourde régulière.** Il inflige 17 toutes les 3 secondes à un [lancier](spearman.md) ; celui-ci lui rend 20 toutes les 2,5 secondes.
- **La cavalerie** : un [chevalier](knight.md) lui inflige 19 par coup et n'en reçoit que 13.
- **L'[Archange](michael.md), [Abaddon](abaddon.md) et le [béhémoth](behemoth.md)** : les mercenaires inactifs s'enfuient devant eux.
- Il voit peu (champ de vision de 3) et se déplace lentement (vitesse de 3).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Taverne](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Interroger](../commands/interrogate.md)
- [Incendier](../commands/arson.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Engagez des mercenaires quand vos fermes ne peuvent plus nourrir davantage de soldats.
- Envoyez-les brûler les bâtiments isolés de l'ennemi pendant que votre armée l'occupe.
- Associez-les à des unités plus rapides qui repèrent les cibles pour eux.
