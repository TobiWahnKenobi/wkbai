---
title: Réparer
order: 10
translation-of: 32c791aae526
---

# Réparer

<!-- gen:icon -->
![Réparer](game:interface/icons/sic_repair.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Des paysans remettent en état un bâtiment endommagé, et la réparation est payée sur vos réserves. Sélectionnez-les et faites un clic droit sur un bâtiment endommagé ; le curseur de réparation s'affiche. Le [roi Artos](../units/hero-technological.md) peut réparer aussi.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un bâtiment achevé et endommagé, à vous ou à un allié, qui n'est pas en feu (murs et portes fortifiées compris). Les unités et les fondations inachevées ne peuvent pas être réparées ainsi.
- **Distance :** le réparateur travaille jusqu'à 6,5 m du bâtiment.
- **Vitesse :** chaque réparateur rend 3 points de solidité par seconde. Pour les manoirs, donjons, châteaux et palais, c'est 2 par seconde ; pour le [fort](../buildings/fort-wood.md) et la [forteresse sainte](../buildings/fort-stone.md), 1 par seconde. Les efforts de plusieurs réparateurs s'additionnent.
- **Coût :** une réparation complète en partant de zéro coûte la moitié du prix de réparation du bâtiment, et chaque seconde de travail en coûte sa part. Le prix de réparation se paie en bois (matériaux) ; quelques bâtiments demandent aussi de la nourriture. La part d'or d'un prix de réparation n'est pas prélevée. Exemple : un [village](../buildings/village-wood.md) a un prix de réparation de 300 ; le remettre à neuf quand il est en ruine demande donc environ 150 matériaux.
- **À court de ressources :** un réparateur qui ne peut pas payer l'étape suivante s'arrête et vérifie de nouveau toutes les 3 secondes.
- **Incendie :** si le bâtiment brûle, le réparateur laisse la réparation et va [éteindre le feu](extinguish.md).
- **Ensuite :** quand le bâtiment est remis à neuf, le réparateur passe au plus proche de vos bâtiments endommagés à moins de 50 m où deux autres au plus sont déjà à l'œuvre. Quand il n'en reste plus, il s'arrête.
- **Limites :** une unité [possédée](possess.md) ne peut pas réparer.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md), [Roi Artos](../units/hero-technological.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Trois réparateurs remettent un bâtiment en état trois fois plus vite pour le même prix total : envoyez-en plusieurs vers un bâtiment important qu'on attaque.
