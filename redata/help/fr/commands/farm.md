---
title: Cultiver
order: 10
translation-of: 2d881a4eab21
---

# Cultiver

<!-- gen:icon -->
![Cultiver](game:interface/icons/sic_farm.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Envoie un [paysan](../units/peasant.md) cultiver un champ pour produire de la nourriture. Faites un clic droit sur une ferme ; le curseur de nourriture apparaît. Un fermier augmente aussi votre ravitaillement, qui détermine la taille de l'armée que vous pouvez nourrir.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** une ferme à vous ou à un allié où personne ne travaille. Un seul fermier par ferme : si elle est prise, il cherche la plus proche de vos fermes libres qu'il peut atteindre et renonce s'il n'y en a pas.
- **Rendement :** chaque coup de houe rapporte de la nourriture selon le sol de la ferme : 1,5 sur une ferme fertile, 1 sur une [ferme ordinaire](../buildings/standard-farm.md), 0,5 sur une ferme aride. Son chargement est complet à 10.
- **Moulin à vent :** si un [moulin à vent](../buildings/windmill.md) à vous ou à un allié se trouve à moins de 40 m sur le chemin du retour, il s'y arrête 6 secondes et son chargement compte double (×2,5 après la recherche [Moulin à vent perfectionné](../upgrades/advanced-windmill.md)).
- **Arbre de mai :** un fermier qui, son jour de repos (tous les sept trajets), danse autour d'un [arbre de mai](../buildings/maypole.md) à moins de 50 m cultive ensuite 1,5 fois plus vite (1,8 après la [Fête de Beltaine](../upgrades/festival-of-beltane.md), 2,2 après la [Fête de Samain](../upgrades/festival-of-samhain.md), 2,5 après les [Bénédictions de la Déesse](../upgrades/sacrifice-for-fertility.md)). S'il prie à une église à la place, cet avantage est perdu ([église et arbre de mai](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Ravitaillement :** tant qu'il cultive, chaque fermier couvre 4 nourriture de la consommation de l'armée (6 après la [Charrue lourde](../upgrades/heavy-plough.md), 10 après le [Harnais de cheval](../upgrades/horse-harness.md), 15 après la [Rotation des cultures](../upgrades/crop-rotation.md)). Voir [nourriture, population et entretien](../mechanics/population-and-food.md).
- **Retenue à la livraison :** une partie de chaque chargement va nourrir votre armée : la part de votre ravitaillement que prend la consommation de l'armée ([la retenue pour l'armée](../mechanics/population-and-food.md#the-upkeep-penalty)).
- **Limites :** une unité sous l'emprise de [Posséder](possess.md) ne peut pas recevoir cet ordre.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

## Conseils <!-- #tips -->

- Quand une ferme est terminée, l'un de ses bâtisseurs se met de lui-même à la cultiver.
- Les fermiers comptent plus par le ravitaillement qu'ils assurent que par la nourriture elle-même : gardez-en assez au travail avant de bâtir une armée.
- Un sol fertile donne trois fois plus de nourriture qu'un sol aride ; placez vos fermes là où la terre est bonne ([les fermes et le sol](../mechanics/resources.md#farms-and-the-ground)).
