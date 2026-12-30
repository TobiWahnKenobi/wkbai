---
title: Salve de flèches enflammées
order: 10
translation-of: 9333fc3271ea
---

# Salve de flèches enflammées

## Rôle <!-- #role -->

La volée du [corsaire](../units/arrow-boat.md) (carreaux de baliste) et du [brûlot](../units/fire-boat.md) (flèches enflammées). Ces bateaux tirent d'eux-mêmes sur les unités ennemies qu'ils voient ; un clic droit sur une cible concentre leurs tirs sur elle.

## Fonctionnement <!-- #how-it-works -->

- **De lui-même :** quand le bateau voit des ennemis et ne tire pas déjà, il lâche 3 projectiles toutes les 4 s (le brûlot toutes les 2 s), répartis entre les 3 unités ennemies à portée les plus proches, en commençant par la moins visée.
- **Clic droit :** le bateau s'approche à portée de la cible (unité ou bâtiment) et lui envoie ses 3 projectiles toutes les 5 s, jusqu'à ce qu'elle soit détruite ou hors de portée.
- **Portée :** 70 m pour le corsaire, 35 m pour le brûlot (champ de vision × 5 m).
- **Dégâts :** corsaire 26, brûlot 30 par projectile, moins l'armure de la cible du côté touché ; au minimum 1. Les bâtiments perdent 0,1 (corsaire) ou 5 (brûlot) points de solidité par projectile. Les cibles à l'épreuve des flèches ne subissent qu'un quart des dégâts d'un carreau de corsaire ; les flèches du brûlot n'en tiennent pas compte.
- **Flèches enflammées :** malgré le feu, les flèches du brûlot infligent des dégâts ordinaires. Elles n'incendient pas les bâtiments.
- **Précision :** chaque projectile part après un délai aléatoire de 2 s au plus. La dispersion augmente avec la distance, jusqu'à 4 m environ de part et d'autre à portée maximale, et descend jusqu'à 1 m avec l'[expérience](../mechanics/experience.md).
- **Munitions :** aucune : ces bateaux ne sont jamais à court.
- **Ne pas tirer :** l'ordre [Ne pas tirer](hold-fire.md) arrête les volées, même sur une cible désignée d'un clic droit. L'ordre d'attaque désactive « Ne pas tirer ».

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Brûlot](../units/fire-boat.md), [Corsaire](../units/arrow-boat.md)
- Pas de bouton propre : l'ordre se donne par un clic droit sur la cible (voir [Donner des ordres](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

