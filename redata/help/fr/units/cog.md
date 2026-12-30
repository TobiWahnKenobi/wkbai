---
title: Cogue
order: 10
translation-of: 11258b803fbc
---

# Cogue

<!-- gen:icon -->
![Cogue](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 25 nourriture, 150 bois, 10 or |
| Consommation de nourriture | 1 |
| Points de vie | 700 |
| Armure | 5 (avant 25, côtés 10, arrière 5) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Vitesse | 6 |
| Champ de vision | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La cogue est le navire de transport : elle fait traverser l'eau aux troupes, aux charrettes et aux engins, et peut acheminer des marchandises entre les ports. Elle a 700 points de vie et une armure de 25 à la proue, de 10 sur les flancs et de 5 à la poupe, mais aucune arme. Elle coûte 25 nourriture, 150 bois et 10 or au [port](../buildings/dock-wood.md).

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
- [Livrer les ressources (cogue, port de destination)](../commands/cog-set-up-drop-off-dock.md)
- [Réparer (au port)](../commands/docking.md)
- [Embarquer la prochaine unité sélectionnée](../commands/pick-up-passenger.md)
- [Débarquer](../commands/unload-passengers.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Passagers.** Elle offre 40 places : un soldat ou un cavalier compte pour 1, une charrette pour 3, un bélier, une bombarde ou une charrette explosive pour 5. Les autres navires, l'Archange et Abaddon ne peuvent pas embarquer.
  - **[Monter à bord](../commands/board-vessel.md)** (sur l'unité) ou **[Embarquer la prochaine unité sélectionnée](../commands/pick-up-passenger.md)** (sur la cogue) : les unités montent à bord à moins de 6 m ; la cogue attend celles qui se trouvent jusqu'à 40 m.
  - **[Débarquer](../commands/unload-passengers.md) :** chaque passager est déposé sur la terre la plus proche. La cogue doit se trouver contre une terre où les troupes peuvent marcher.
  - **Naufrage.** Si la cogue coule en mer, tous ses passagers se noient ; près du rivage, ils sont déposés à terre.
- **[Livrer les ressources (cogue, port de destination)](../commands/cog-set-up-drop-off-dock.md) :** une ligne de ravitaillement par mer. La cogue attend à votre port qu'il contienne au moins 50 marchandises, en charge jusqu'à 500, les porte au dépôt d'outre-mer de ce port (ou à votre port le plus proche relié au palais par une route), et recommence.
- **[Réparer (au port)](../commands/docking.md) :** à moins de 25 m de votre port, le navire récupère 10 points de vie par seconde, pour 1 bois par seconde.

## Fort contre <!-- #strong-against -->

- Rien : elle n'a pas d'attaque.

## Faible contre <!-- #weak-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Navires de guerre.** Un boulet de [galéasse](bombard-boat.md) inflige 25 à sa proue et 40 à son flanc ; un [brûlot](fire-boat.md) inflige 20 par flèche à son flanc, à raison de trois flèches toutes les 2 s.
- **Charrettes explosives à bord** : si l'une d'elles explose, la cogue est détruite.

## Conseils <!-- #tips -->

- Dégagez les eaux avec des navires de guerre avant d'envoyer une cogue chargée.
- Tournez sa proue vers l'ennemi : une armure de 25 à l'avant contre 10 sur les flancs.
- Débarquez les troupes là où le rivage est plat et dégagé, sinon elles ne peuvent pas descendre.
