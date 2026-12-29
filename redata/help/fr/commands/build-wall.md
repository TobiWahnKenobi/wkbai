---
title: Construire un mur
order: 10
translation-of: b79ccfaf240a
---

# Construire un mur

<!-- gen:icon -->
![Construire un mur](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

Met des paysans ou des sapeurs au travail sur vos murs inachevés. Avec le bouton, ils cherchent le tronçon de mur ou la porte en construction les plus proches et vont de l'un à l'autre jusqu'à ce qu'il n'en reste plus dans les environs. (Le mur lui-même se trace avec son propre bouton de construction, par exemple celui de la [palissade](../buildings/stockade.md).)

## Fonctionnement <!-- #how-it-works -->

- **Cible :** le tronçon, l'angle ou la porte inachevés les plus proches à moins de 50 m où travaillent moins de deux bâtisseurs. Ils cherchent de nouveau après chaque tronçon et peuvent donc passer d'abord à un tronçon plus proche.
- **Vitesse :** chaque bâtisseur ajoute une part fixe par seconde. Seul, il termine un tronçon de [palissade](../buildings/stockade.md) ou de [clôture de pieux](../buildings/palings.md) en 5 s, de [mur fortifié](../buildings/unaligned-wall.md) ou de [mur crénelé](../buildings/technological-wall.md) en 10 s, de [rempart](../buildings/celestial-wall.md) en 15 s, et n'importe quelle porte en 20 s. À deux, il leur faut moitié moins de temps.
- **Limites :** deux bâtisseurs au plus par tronçon ; les autres prennent le suivant.
- **Coût :** rien de plus ; le mur est payé quand vous le placez.
- **Fin :** quand il ne reste plus de tronçon inachevé à moins de 50 m, l'ordre prend fin et les travailleurs restent inactifs.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md), [Sapeur](../units/sapper.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

