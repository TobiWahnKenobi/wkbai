---
title: Marchand
order: 10
translation-of: 5feb42ec389e
---

# Marchand

<!-- gen:icon -->
![Marchand](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 20 or |
| Consommation de nourriture | 2 |
| Points de vie | 80 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 8 toutes les 1,5 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le marchand transforme votre bois en or. Formé à l'[entrepôt](../buildings/warehouse-stone.md) pour 100 nourriture et 20 or, il tient une [boutique](../buildings/shop-stone.md) avec un rendement supérieur de moitié à celui d'un paysan, puis rapporte l'argent. Il a 80 points de vie et ne vaut rien au combat.

## Capacités <!-- #abilities -->

- **[Commercer à la boutique](../commands/shop.md) :** dans une de vos boutiques que personne d'autre n'occupe, chaque transaction (environ 2,75 secondes) consomme 1 bois de vos réserves et rapporte 0,42 or (0,28 pour un paysan). Le marchand porte jusqu'à 20 or, soit la valeur d'environ 48 bois.
- **Banques :** sur le chemin du retour, il s'arrête à votre [banque](../buildings/bank.md) s'il y en a une à moins de 60 m (ou plus proche que le village), ce qui augmente son chargement de moitié : 30 or.
- Il s'arrête quand vous n'avez plus de bois ou que le commerce de la boutique est suspendu.

## Fort contre <!-- #strong-against -->

- Rien : il ne se bat que pour se défendre (coups à 8).

## Faible contre <!-- #weak-against -->

- **Tout.** Les pillards et la cavalerie légère tuent vite les marchands ; l'[Archange](michael.md), [Abaddon](abaddon.md) et le [béhémoth](behemoth.md) les mettent en fuite.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Entrepôt](../buildings/warehouse-stone.md)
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
- [Changer les marchandises en or](../commands/convert-goods-to-gold.md)
- [Commercer à la boutique](../commands/shop.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Les marchands sont une source d'or régulière quand vos mines s'épuisent, tant que vous avez du bois à revendre.
- Construisez une banque tout près de vos boutiques : elle ajoute la moitié à chaque chargement.
- Veillez à ce que leur trajet soit court et à l'écart des patrouilles ennemies.
