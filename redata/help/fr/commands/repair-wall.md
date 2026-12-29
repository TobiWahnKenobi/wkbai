---
title: Réparer le mur
order: 10
translation-of: af224aa61494
---

# Réparer le mur

## Rôle <!-- #role -->

C'est ainsi que le [sapeur](../units/sapper.md) remet en état les murs et les portes fortifiées endommagés. Faites un clic droit sur un pan de mur ou une porte endommagés ; le curseur de réparation s'affiche.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un pan de mur, un angle ou une porte, achevé et endommagé, qui n'est pas en feu.
- **Vitesse :** chaque sapeur rend 3 points de solidité par seconde. Pour un pan de [palissade](../buildings/stockade.md) (100 points de solidité), un sapeur seul met environ 33 secondes en partant de zéro.
- **Coût :** comme pour [Réparer](repair.md) : une réparation complète coûte la moitié du prix de réparation du pan, prélevée peu à peu dans vos réserves (pour un pan de palissade : 15 matériaux).
- **À court de bois :** le sapeur attend alors, vérifie toutes les 5 secondes et se remet au travail dès que vous avez plus de 50 matériaux.
- **Ensuite :** il passe au pan de mur ou à la porte endommagés les plus proches à moins de 100 m qui occupent moins de deux travailleurs, et s'arrête quand il n'en reste plus.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Sapeur](../units/sapper.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

