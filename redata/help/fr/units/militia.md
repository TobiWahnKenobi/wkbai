---
title: Milice
order: 10
translation-of: 574bcabdf17f
---

# Milice

<!-- gen:facts -->
```facts
blueprint: Militia
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 75 nourriture |
| Points de vie | 80 |
| Armure | 10 (avant 7, côtés 2, arrière 0) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La milice, ce sont des paysans en armes. Vous l'obtenez en [enrôlant un paysan](../commands/convert-to-militia.md) : il se rend au manoir ou au [village](../buildings/village-wood.md) le plus proche et y prend les armes, sans frais. La milice ne consomme pas de nourriture. Avec 80 points de vie, un coup à 20 toutes les 2 secondes et une armure de 7 à l'avant (2 sur les côtés, aucune à l'arrière), les miliciens comptent comme infanterie lourde, mais ils arrêtent des pillards, pas une véritable armée. Ils ne reprennent pas le travail d'eux-mêmes.

## Capacités <!-- #abilities -->

- **[Renvoyer aux champs](../commands/convert-to-peasant.md) :** désignez votre manoir ou un de vos villages. Le milicien s'y rend, attend 2 secondes et redevient paysan.

## Fort contre <!-- #strong-against -->

- **Les pillards et l'infanterie légère** : 18 par coup contre un [archer](archer.md), 15 contre un [barbare vandavar](vandavar.md).
- **Les paysans et les autres civils**, qui n'ont presque pas d'armure.

## Faible contre <!-- #weak-against -->

- **Les vrais soldats.** Un [lancier](spearman.md) inflige 23 à un milicien et en encaisse 12 ; un [chevalier](knight.md) en tue un en quatre coups.
- **Les attaques dans le dos**, où l'armure est de 0.
- L'[Archange](michael.md), [Abaddon](abaddon.md) et le [béhémoth](behemoth.md) mettent en fuite les miliciens inactifs.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** [Enrôler les paysans dans la milice](../commands/convert-to-militia.md)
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
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Renvoyer aux champs](../commands/convert-to-peasant.md)
- [Attaquer](../commands/attack.md)
- [Mettre en garnison](../commands/garrison.md)
- [Se mettre en formation](../commands/formation.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Levez la milice quand la ville est attaquée, puis renvoyez-la au travail avec [Renvoyer aux champs](../commands/convert-to-peasant.md).
- Chaque paysan sous les armes est un paysan qui ne récolte pas : que cela ne dure pas.
- Les miliciens peuvent [se mettre en formation](../commands/formation.md) comme le reste de l'infanterie lourde ; la ligne les rend un peu plus solides.
