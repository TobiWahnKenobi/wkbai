---
title: Corsaire
order: 10
translation-of: 84496ca1d322
---

# Corsaire

<!-- gen:icon -->
![Corsaire](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 400 bois |
| Consommation de nourriture | 3 |
| Points de vie | 300 |
| Armure | 10 (avant 8, côtés 8, arrière 8) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 26 toutes les 4 s, portée 70 m |
| Vitesse | 8 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le corsaire est un navire de guerre rempli d'archers : 300 points de vie, une armure de 8 de tous côtés et des salves de trois traits, à 26 chacun. Il coûte 100 nourriture et 400 bois au [port](../buildings/dock-wood.md). Il n'est jamais à court de traits.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Port](../buildings/dock-wood.md)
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
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Salve de flèches enflammées](../commands/arrow-boat-attack.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Réparer (au port)](../commands/docking.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Salve de flèches enflammées](../commands/arrow-boat-attack.md) :** livré à lui-même, il tire 3 traits toutes les 4 s sur les ennemis les plus proches, 3 au plus, à moins de 70 m. Si vous lui désignez une cible, il lui envoie les 3 traits toutes les 5 s.
- Ses traits comptent comme des flèches : tout ce qui est protégé contre les flèches ne subit que le quart des dégâts.
- **[Réparer (au port)](../commands/docking.md) :** à moins de 25 m de votre port, le navire récupère 10 points de vie par seconde, pour 1 bois par seconde.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Brûlots.** Trois traits infligent 25 chacun à un brûlot, qui n'a que 70 points de vie : une salve le coule.
- **Troupes sur le rivage.** 24 par trait à un archer, 14 à un chevalier, trois traits à la fois.
- **Cogues de côté** (16 par trait) et tout ce qui n'a pas d'armure.

## Faible contre <!-- #weak-against -->

- **[Galéasses](bombard-boat.md)** : leur armure de 22 ne laisse passer que 4 de chaque trait, alors que chaque boulet de galéasse inflige 42.
- **Engins de siège et clergé sur le rivage**, protégés contre les flèches.
- **Brûlots en masse**, s'il ne peut pas les couler d'abord : chacun inflige 22 par flèche, à raison de trois flèches toutes les 2 s.

## Conseils <!-- #tips -->

- Éliminez les navires ennemis et les troupes du rivage avant que vos cogues n'accostent.
- Chassez les brûlots avec lui ; laissez les galéasses à vos propres galéasses.
- Entre deux combats, renvoyez-le au port pour le réparer.
