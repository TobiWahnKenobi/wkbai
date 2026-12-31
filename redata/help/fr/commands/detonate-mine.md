---
title: Mine explosive
order: 10
translation-of: 2ddb58de6d41
---

# Mine explosive

<!-- gen:icon -->
![Mine explosive](game:interface/icons/SIC_Detonate.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Fait sauter la [mine explosive](../buildings/explosive-mine.md) que votre [sapeur](../units/sapper.md) a posée.

## Fonctionnement <!-- #how-it-works -->

- **Bouton :** il apparaît une fois la mine du sapeur posée. Chaque sapeur n'a qu'une mine à la fois.
- **Déroulement :** le sapeur allume une mèche. Au bout de 1 seconde, une mèche enflammée apparaît à 2 m devant lui et court sur le sol jusqu'à la mine. Quand elle s'arrête à moins de 10 m de la mine, celle-ci explose.
- **Dégâts :** toutes les unités et tous les bâtiments à moins de 30 m, les vôtres et ceux de vos alliés aussi. Plus on est près, plus c'est violent : tout contre la mine, environ 480 dégâts aux unités et 300 aux bâtiments, puis de moins en moins, jusqu'à rien à 30 m.
- **Vision :** l'explosion éclaire les environs sur 40 m pendant 5 secondes.
- **Échec :** si la mèche ne peut pas arriver à moins de 10 m de la mine, elle s'éteint et le bouton revient.
- **Ensuite :** le sapeur peut poser une nouvelle mine.
- **Parade :** un sapeur ennemi peut d'abord la [désamorcer](defuse-mine.md). Si la mine est enlevée pendant que la mèche brûle, la mèche s'éteint aussi.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Sapeur](../units/sapper.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Tenez le sapeur et vos propres troupes à plus de 30 m de la mine quand vous la faites sauter.
