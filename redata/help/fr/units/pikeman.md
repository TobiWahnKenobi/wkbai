---
title: Homme d'armes
order: 10
translation-of: 44d3f8a6d247
---

# Homme d'armes

<!-- gen:icon -->
![Homme d'armes](game:interface/icons/characters/unaligned_pikeman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pikeman
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 60 nourriture, 30 bois |
| Consommation de nourriture | 1 |
| Points de vie | 150 |
| Armure | 15 (avant 12, côtés 6, arrière 1) |
| Attaque au corps à corps | 35 toutes les 2,5 s |
| Vitesse | 3 |
| Champ de vision | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'homme d'armes est le fantassin plus lourd du camp impérial : 150 points de vie, un coup à 35 toutes les 2,5 secondes et une armure de 12 à l'avant, 6 sur les côtés et 1 à l'arrière. Il coûte 60 nourriture et 30 bois, et la [caserne](../buildings/barracks-stone.md) ne peut le former qu'après la recherche [Chevalerie](../upgrades/chivalry.md) (ou avec une [statue de l'Archange](../buildings/michael-statue.md)). C'est une infanterie lourde, l'enclume d'une armée impériale.

## Fort contre <!-- #strong-against -->

- **La cavalerie lourde, de face.** Il inflige 23 par coup à un [chevalier](knight.md) et en encaisse 17. Contre un [écuyer](mounted-spearman.md), c'est 27 contre 13.
- **La cavalerie qui charge une ligne en formation.** La cavalerie lourde qui frappe de face une infanterie lourde en formation se cabre et s'éloigne après un seul coup, sauf si elle attaque en coin.
- **Les fantassins plus légers.** Il inflige 27 à un [lancier](spearman.md) et en encaisse 18 ; un homme de la [milice](militia.md) ne tient que trois coups.
- **Les flèches, de face.** La flèche à 15 d'un [archer](archer.md) n'inflige que 3 à travers une armure de 12.

## Faible contre <!-- #weak-against -->

- **Les archers et les tireurs montés**, que le jeu considère comme ses pires ennemis : ils le distancent (vitesse de 12 contre 3) et lui tirent dans le flanc (armure de 6) et dans le dos (armure de 1).
- **Les attaques de flanc et de dos.** Un chevalier dans son dos lui inflige 28 par coup.
- **Les pierres de siège** : un [mangonneau](mangonel.md) inflige 18 de face, et les éclats blessent tout le monde à moins de 8 m.
- **Une infanterie lourde plus puissante** : un [guerrier du soleil](pagan-pikeman.md) lui inflige 28 et en encaisse 17.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Caserne](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Chevalerie](../upgrades/chivalry.md) ou construire : [Statue de l'Archange](../buildings/michael-statue.md)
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
- [Mettre en garnison](../commands/garrison.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Monter à bord](../commands/board-vessel.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Disposez les hommes d'armes en [ligne](../commands/formation.md) devant vos archers ; cela augmente leur attaque et leur armure d'un cinquième.
- Tournez la ligne vers la menace : l'avant est 12 fois mieux protégé que le dos.
- Ils sont lents (vitesse de 3) : laissez la cavalerie mener la poursuite.
- La construction d'une [statue de l'Archange](../buildings/michael-statue.md) transforme vos hommes d'armes en [piquiers impériaux](man-at-arms.md).
