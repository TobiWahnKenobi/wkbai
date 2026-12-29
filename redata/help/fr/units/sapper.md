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

Le sapeur est l'ingénieur de l'armée. Il construit les engins de siège ([béliers](battering-ram.md), [tours de siège](siege-tower.md), [trébuchets](trebuchet.md), [lance-fusées](rocket-launcher.md)), des [clôtures de pieux](../buildings/palings.md) en bois, des [mannequins d'entraînement](../buildings/training-dummy.md) et des mines explosives, et il répare les engins sur le terrain. Il coûte 150 nourriture et 25 or à l'[armurerie](../buildings/armoury-stone.md) et a 100 points de vie ; ses propres coups retirent 20 points de solidité aux bâtiments.

## Capacités <!-- #abilities -->

- **Mine explosive :** après la recherche [Mine explosive](../upgrades/explosive-mine.md) (100 or à l'armurerie), chaque sapeur peut poser une [mine](../buildings/explosive-mine.md), gratuitement et en une demi-seconde. En poser une nouvelle retire l'ancienne, et la mine disparaît à la mort du sapeur.
- **[Mine explosive](../commands/detonate-mine.md) (mise à feu) :** le sapeur allume une mèche qui court jusqu'à la mine. L'explosion touche toutes les unités et tous les bâtiments à moins de 30 m, quel que soit leur camp : jusqu'à 480 points de vie et 300 points de solidité au centre, moins en s'éloignant. Le sapeur peut ensuite en poser une autre.
- **[Désamorcer](../commands/defuse-mine.md) :** 5 secondes à côté de n'importe quelle mine suffisent à la retirer.
- **[Réparer (unité)](../commands/repair-character.md) :** répare les engins de siège, les charrettes et les navires, 3 points de vie à la fois pour 1 bois.
- **[Réparer (sapeur)](../commands/sapper-repair.md) :** accélère la construction de vos clôtures de pieux.
- **Les clôtures de pieux** (20 bois, 5 secondes de construction) sont une barrière qu'aucune unité ne peut franchir. Vos archers ne reculent pas devant l'ennemi quand des clôtures de pieux se dressent devant eux.

## Fort contre <!-- #strong-against -->

- **Les murs et les bâtiments**, grâce aux engins qu'il construit et à ses mines.
- **Les troupes serrées** qui marchent sur une mine.

## Faible contre <!-- #weak-against -->

- **N'importe quel soldat** : il a 100 points de vie et une armure de 5.
- **Vos propres troupes** près de sa mine : l'explosion n'épargne personne.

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
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Emmenez des sapeurs avec l'armée : les engins de siège se construisent sur place, près des murs que vous voulez abattre.
- Posez une mine dans l'ouverture d'une porte ou un passage étroit, ramenez vos hommes à plus de 30 m et faites-la exploser quand l'ennemi est dessus.
- Entourez vos archers de clôtures de pieux pour que la cavalerie ne puisse pas les atteindre.
