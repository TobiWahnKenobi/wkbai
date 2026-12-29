---
title: Brûlot
order: 10
translation-of: 7a6e6c8c6365
---

# Brûlot

<!-- gen:icon -->
![Brûlot](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 200 bois |
| Consommation de nourriture | 2 |
| Points de vie | 70 |
| Armure | 10 (avant 1, côtés 1, arrière 1) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Attaque à distance | 30 toutes les 2 s, portée 35 m |
| Dégâts aux bâtiments | 5 par projectile |
| Vitesse | 10 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le brûlot est un navire rapide (vitesse 10) mais fragile, avec 70 points de vie et une armure de 1, qui arrose les navires et le rivage de flèches enflammées : trois toutes les 2 secondes, à 30 points de dégâts chacune. Il coûte 100 nourriture et 200 bois au [port](../buildings/dock-wood.md).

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

- **[Salve de flèches enflammées](../commands/arrow-boat-attack.md) :** toutes les 2 s, il tire 3 flèches enflammées sur les ennemis à moins de 35 m : 30 points de dégâts et 5 aux bâtiments chacune. Ce ne sont pas des flèches ordinaires : la protection contre les flèches n'y peut rien. Elles ne mettent pas le feu aux bâtiments, mais peuvent faire exploser une [charrette explosive](explosive-cart.md).
- **[Réparer (au port)](../commands/docking.md) :** à moins de 25 m de votre port, le navire récupère 10 points de vie par seconde, pour 1 bois par seconde.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Navires à courte distance.** 22 par flèche à un [corsaire](arrow-boat.md), 20 au flanc d'une [cogue](cog.md), et même 8 à une [galéasse](bombard-boat.md), à raison de trois flèches toutes les 2 s.
- **Troupes sur le rivage**, y compris les engins de siège et le clergé protégés contre les flèches : 18 contre l'avant d'un chevalier, 25 contre celui d'un mangonneau.

## Faible contre <!-- #weak-against -->

- **Corsaires.** Une salve de trois traits (25 chacun) le coule.
- **Tout ce qui riposte** : 70 points de vie ne résistent qu'à deux boulets de galéasse ou à cinq flèches.
- **Portée** : avec 35 m, il doit s'approcher.

## Conseils <!-- #tips -->

- Envoyez-en plusieurs à la fois : ils brûlent vite et meurent vite.
- Profitez de leur vitesse pour fondre sur les galéasses et les cogues, et évitez les corsaires.
