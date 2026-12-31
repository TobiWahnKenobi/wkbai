---
title: Tour de siège
order: 10
translation-of: cb16bbfa7590
---

# Tour de siège

<!-- gen:icon -->
![Tour de siège](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 30 s |
| Consommation de nourriture | 1 |
| Points de vie | 600 |
| Armure | 5 (avant 15, côtés 15, arrière 15) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Vitesse | 3,5 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La tour de siège fait passer les fantassins par-dessus un mur. Un [sapeur](sapper.md) la construit en 30 secondes. Elle a 600 points de vie, une armure de 15 sur toutes les faces tant qu'elle est fermée, et ne subit qu'un quart des dégâts d'une flèche.

## Capacités <!-- #abilities -->

- **[Placer la tour de siège contre le mur](../commands/siege-tower-dock-with-wall.md) :** désignez une section de palissade ou de mur en pierre. La tour s'en approche, s'ouvre et se tourne vers le mur. Si une autre tour occupe déjà cette section, elle choisit la section libre la plus proche à moins de 25 m.
- **Tant qu'elle est ouverte**, elle ne peut pas bouger et son armure tombe à 5 sur toutes les faces.
- **[Gravir la tour de siège](../commands/scale-siege-tower.md) :** vos fantassins gravissent la tour ouverte l'un après l'autre et redescendent environ 10 m plus loin, de l'autre côté du mur. Les archers, chasseresses, mousquetaires, lanciers, hommes d'armes, guerrières, mercenaires, barbares, sapeurs et aussi les éclaireurs peuvent grimper ; pas les cavaliers. Seules les troupes du propriétaire de la tour peuvent s'en servir.
- **[Fermer la tour de siège](../commands/close-siege-tower.md)** la referme pour qu'elle puisse de nouveau se déplacer.

## Fort contre <!-- #strong-against -->

- **Les murs** : elle fait passer des troupes derrière un mur sans le détruire.

## Faible contre <!-- #weak-against -->

- **Toute attaque tant qu'elle est ouverte** (armure de 5).
- **Les engins de siège lourds** : pierres de trébuchet, fusées et mines.
- Elle n'a pas de véritable attaque (5 par coup).

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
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
- [Halte](../commands/halt.md)
- [Placer la tour de siège contre le mur](../commands/siege-tower-dock-with-wall.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Fermer la tour de siège](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Éliminez les défenseurs du mur avec des troupes de tir avant d'y envoyer vos hommes.
- Envoyez les hommes en flot continu et regroupez-les de l'autre côté du mur avant de combattre.
- Utilisez [Fermer la tour de siège](../commands/close-siege-tower.md) dès que les troupes sont passées, pour lui rendre son armure.
