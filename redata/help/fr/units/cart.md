---
title: Charrette
order: 10
translation-of: 8244ef2a7335
---

# Charrette

<!-- gen:icon -->
![Charrette](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 50 nourriture, 50 bois |
| Points de vie | 400 |
| Armure | 5 (avant 5, côtés 3,5, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Vitesse | 5 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La charrette transporte des marchandises : jusqu'à 500 de nourriture, de bois et d'or en tout, d'un village ou d'un port vers vos réserves, ou vers un bâtiment qui accepte les livraisons. Elle a 400 points de vie et une armure de 5 à l'avant, mais son coup à 15 n'est pas une vraie défense.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Château de la Renaissance](../buildings/castle-tech.md), [Château impérial](../buildings/castle-celestial.md), [Château païen](../buildings/castle-pagan.md), [Donjon de la Renaissance](../buildings/keep-tech.md), [Donjon impérial](../buildings/keep-celestial.md), [Donjon païen](../buildings/keep-pagan.md), [Manoir](../buildings/manor.md), [Palais de la Renaissance](../buildings/palace-tech.md), [Palais impérial](../buildings/palace-celestial.md), [Palais païen](../buildings/palace-pagan.md), [Village](../buildings/village-wood.md)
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
- [Interroger](../commands/interrogate.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Transporter les ressources du village vers les réserves](../commands/transport-resources-from-village-to-global-stocks.md)
- [Livrer les ressources (charrette, retour au village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Transporter les ressources du village vers les réserves](../commands/transport-resources-from-village-to-global-stocks.md) :** faites un clic droit sur un village ou un port. La charrette attend qu'il contienne au moins 50 marchandises, les charge, les conduit à la destination de la ligne de ravitaillement du village ou au palais, à l'entrepôt ou au village le plus proche, puis revient. Elle continue ainsi jusqu'à ce que vous lui donniez un autre ordre.
- **[Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)** et **[Livrer les ressources (charrette, retour au village)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md) :** elle porte son chargement à un bâtiment qui accepte les livraisons.
- **Perte du conducteur.** Quand il ne reste à la charrette que le quart de ses points de vie (100), son conducteur est tué. Elle s'arrête, garde son chargement et n'a plus que 40 points de vie. Tout soldat qui dispose de l'ordre [Prendre la charrette](../commands/take-cart.md) (archers, mousquetaires, lanceurs de javelot, barbares, chevaliers et d'autres) peut y monter : elle passe alors à son joueur, avec tous ses points de vie et son chargement.
- Une [cogue](cog.md) peut la transporter ; elle y prend la place de 3 soldats.

## Fort contre <!-- #strong-against -->

- Rien : c'est un moyen de transport.

## Faible contre <!-- #weak-against -->

- **Pillards.** La cavalerie, les barbares et les lanceurs de javelot tuent vite le conducteur ; une flèche lui inflige 10.

## Conseils <!-- #tips -->

- Les villages éloignés du manoir ont besoin de charrettes pour acheminer leurs marchandises : gardez la route qui les relie.
- Si une charrette ennemie perd son conducteur, envoyez un archer ou un cavalier la prendre, chargement compris.
- Ne laissez pas de charrettes seules près du front.
