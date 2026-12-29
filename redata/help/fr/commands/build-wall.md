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

Puts peasants or sappers to work on your unfinished walls. With the button, they look for the nearest wall piece or gatehouse still under construction and keep going from piece to piece until none are left nearby. (You lay out the wall itself with the wall's own build button, such as [Stockade](../buildings/stockade.md).)

## Fonctionnement <!-- #how-it-works -->

- **Target:** the nearest unfinished wall piece, corner or gatehouse within 50 m that has fewer than two builders. They check again after every piece, so they may move on to a nearer piece first.
- **Speed:** each builder adds a fixed share every second. One builder finishes a piece of [Stockade](../buildings/stockade.md) or [Palings](../buildings/palings.md) in 5 s, of [Fortified Wall](../buildings/unaligned-wall.md) or [Battlements](../buildings/technological-wall.md) in 10 s, of [Ramparts](../buildings/celestial-wall.md) in 15 s, and any gatehouse in 20 s. Two builders take half as long.
- **Limits:** at most two builders on one piece; the others pick the next piece.
- **Cost:** nothing more; the wall is paid when you place it.
- **When it ends:** when no unfinished piece is left within 50 m, the order ends and the workers stand idle.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Paysan](../units/peasant.md), [Sapeur](../units/sapper.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

