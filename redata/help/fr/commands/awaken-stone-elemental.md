---
title: Éveiller l'élémentaire de pierre
order: 10
translation-of: e3f70df3f407
---

# Éveiller l'élémentaire de pierre

## Rôle <!-- #role -->

L'[archidruide](../units/arch-druid.md) éveille un gisement de pierre et le change en [élémentaire de pierre](../units/stone-elemental-large.md). Il faut un [arcanum](../buildings/arcanum.md).

## Fonctionnement <!-- #how-it-works -->

- **Cible :** un gisement de pierre. Faites un clic droit dessus ; le curseur change quand vous avez construit un arcanum et que l'archidruide a assez de mana.
- **Portée :** il s'en approche à pied (à moins de 5 m).
- **Effet :** le gisement de pierre disparaît et l'élémentaire se dresse à sa place. Sa taille dépend de la pierre qui restait : un gisement plein (200) donne un élémentaire de taille maximale, un gisement presque vide un petit (au moins un cinquième de la taille maximale). Les points de vie, l'allonge, les dégâts au corps à corps et les dégâts aux bâtiments augmentent avec la taille ; les petits élémentaires sont un peu plus rapides. À mesure qu'il est blessé, il rétrécit.
- **Coût :** autant de mana qu'il reste de pierre dans le gisement : de 10 à 200. La barre de mana de l'archidruide contient 200 points. Elle remonte de 2 toutes les 1,9 s (environ 3 minutes de vide à pleine), moins vite tant que ses élémentaires vivent (voir [Éveiller l'élémentaire de bois](awaken-wood-elemental.md)). Les chariots de ravitaillement ne la remplissent pas.
- **Entretien :** tant que l'élémentaire vit, la barre remonte un tiers moins vite (1,34 au lieu de 2 toutes les 1,9 s). Le rythme normal revient à sa mort.
- **Limites :** si l'archidruide meurt, ses élémentaires de pierre s'effondrent en pierre que les paysans peuvent ramasser.

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Archidruide](../units/arch-druid.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

