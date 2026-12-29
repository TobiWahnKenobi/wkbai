---
title: Extraire de la pierre
order: 10
translation-of: cb998b80a763
---

# Extraire de la pierre

<!-- gen:icon -->
![Extraire de la pierre](game:interface/icons/sic_mine.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Envoie des [paysans](../units/peasant.md) tailler de la pierre dans un gisement. Faites un clic droit sur le gisement ; le curseur d'extraction s'affiche. La pierre n'a pas de réserve à elle : chaque pierre livrée ajoute 2 matériaux.

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un gisement qui contient encore de la pierre. Il n'y a pas de bouton pour cela : l'ordre se donne par un clic droit.
- **Vitesse :** 1 pierre par coup de pioche. La charge est complète à 10 pierres, soit 20 matériaux à la livraison.
- **Le gisement :** il rapetisse à mesure qu'on l'exploite et disparaît une fois vide. Le mineur passe alors au gisement de pierre le plus proche à moins de 30 m de l'ancien, ou à défaut à moins de 70 m de lui-même.
- **Retour :** comme tous ceux qui récoltent, vers votre résidence, votre [entrepôt](../buildings/warehouse-stone.md) ou votre [village](../buildings/village-wood.md) le plus proche ([Livrer les ressources](deliver-resources-to-deliverable-building.md)). La pierre ne profite d'aucun bonus de moulin.
- **Jour de repos :** tous les sept voyages, il se rend dans une église des environs ([église et arbre de mai](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Limites :** une unité [possédée](possess.md) ne peut pas recevoir cet ordre.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

