---
title: Paysan
order: 10
translation-of: cd5a37419540
---

# Paysan

<!-- gen:icon -->
![Paysan](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 50 nourriture |
| Points de vie | 80 |
| Armure | 5 (avant 1, côtés 0, arrière 0) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le paysan est le travailleur de votre ville. Les paysans récoltent nourriture, bois, pierre et or, les portent à un dépôt (10 à la fois), construisent tous les bâtiments et réparent ce qui est endommagé. À 50 nourriture chacun, ils sont bon marché et ne consomment pas de nourriture, mais avec 80 points de vie, une armure de 1 à l'avant et nulle ailleurs et un coup à 5, ils succombent vite face à n'importe quel soldat.

![Des paysans abattent des arbres et cultivent les champs](shot:gamedata-peasants-at-work)

## Capacités <!-- #abilities -->

- **[Enrôler les paysans dans la milice](../commands/convert-to-militia.md) :** le paysan se rend au manoir ou au village le plus proche et rejoint la [milice](militia.md), sans frais.
- **[Éteindre le feu](../commands/extinguish.md) :** les paysans éteignent vos bâtiments en flammes, à deux au plus sur chacun ; un paysan choisit le feu le plus proche à moins de 70 m, puis se met à réparer le bâtiment.
- **[Réparer (unité)](../commands/repair-character.md) :** répare vos engins de siège, charrettes et navires, 3 points de vie à la fois pour 1 bois.
- **[Sacrifice à l'Homme d'osier](../commands/wickerman-sacrifice.md) :** pour un rite païen qui réclame des victimes, le paysan danse jusqu'à la mort ; chacun ajoute 10 au rite.
- **Panique :** un paysan blessé qui n'a pas reçu l'ordre d'attaquer s'enfuit à 15 m de son agresseur.
- **Le danger de la magie :** une [succube](succubus.md) ennemie peut posséder un paysan et en faire un hérétique, dont les prêches détournent du travail les paysans alentour. Un [prêtre](priest.md) y met fin avec [Brûler un hérétique](../commands/burn-heretic.md).

## Fort contre <!-- #strong-against -->

- Rien. Un paysan ne se bat que pour se défendre.

## Faible contre <!-- #weak-against -->

- **Tout.** La cavalerie légère et les pillards sont les pires : un [barbare vandavar](vandavar.md) en tue un en quatre coups, et un travailleur chargé qui est tué laisse ses marchandises au pillard.
- L'[Archange](michael.md), [Abaddon](abaddon.md) et le [béhémoth](behemoth.md) font fuir les paysans dès qu'ils les voient.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Château de la Renaissance](../buildings/castle-tech.md), [Château impérial](../buildings/castle-celestial.md), [Château païen](../buildings/castle-pagan.md), [Donjon de la Renaissance](../buildings/keep-tech.md), [Donjon impérial](../buildings/keep-celestial.md), [Donjon païen](../buildings/keep-pagan.md), [Manoir](../buildings/manor.md), [Palais de la Renaissance](../buildings/palace-tech.md), [Palais impérial](../buildings/palace-celestial.md), [Palais païen](../buildings/palace-pagan.md), [Village](../buildings/village-wood.md)
- **Provient de :** [Renvoyer aux champs](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Construit :** [Manoir](../buildings/manor.md), [Entrepôt](../buildings/warehouse-stone.md), [Village](../buildings/village-wood.md), [Ferme ordinaire](../buildings/standard-farm.md), [Boutique](../buildings/shop-stone.md), [Banque](../buildings/bank.md), [Caserne](../buildings/barracks-stone.md), [Mannequin d'entraînement](../buildings/training-dummy.md), [Écurie](../buildings/stables.md), [Armurerie](../buildings/armoury-stone.md), [Port](../buildings/dock-wood.md), [Comptoir](../buildings/trading-post.md), [Taverne](../buildings/tavern-wood.md), [Salle des guerriers](../buildings/hall-of-warriors.md), [Forge](../buildings/blacksmith.md), [Arbre de mai](../buildings/maypole.md), [Maison des guildes](../buildings/guildhall-stone.md), [Église](../buildings/church-stone.md), [Bosquet sacré](../buildings/temple.md), [Moulin à vent](../buildings/windmill.md), [Scierie](../buildings/sawmill.md), [Monastère](../buildings/monastery.md), [Temple de la Lune](../buildings/black-mass.md), [Observatoire](../buildings/observatory.md), [Cathédrale](../buildings/cathedral-stone.md), [L'Homme d'osier](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [Université](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Statue de l'Archange](../buildings/michael-statue.md), [Tour de guet](../buildings/watch-tower.md), [Fort](../buildings/fort-wood.md), [Forteresse sainte](../buildings/fort-stone.md), [Porte de la palissade](../buildings/stockade-gatehouse-closed.md), [Porte du mur fortifié](../buildings/unaligned-gatehouse-closed.md), [Porte du mur crénelé](../buildings/technological-gatehouse-closed.md), [Porte du rempart](../buildings/celestial-gatehouse-closed.md), [Palissade](../buildings/stockade.md), [Mur fortifié](../buildings/unaligned-wall.md), [Mur crénelé](../buildings/technological-wall.md), [Rempart](../buildings/celestial-wall.md)
- **Peut devenir ou faire apparaître :** [Milice](militia.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Éteindre le feu](../commands/extinguish.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Réparer (unité)](../commands/repair-character.md)
- [Terminer le bâtiment](../commands/finish-building.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Enrôler les paysans dans la milice](../commands/convert-to-militia.md)
- [Récolter des matériaux](../commands/chop-tree.md)
- [Extraire de la pierre](../commands/mine.md)
- [Extraire de l'or](../commands/mine-gold.md)
- [Cultiver](../commands/farm.md)
- [Commercer à la boutique](../commands/shop.md)
- [Ramasser le sac de ressources (paysan)](../commands/peasant-pick-up-sack.md)
- [Livrer les ressources (à un bâtiment)](../commands/deliver-resources-to-deliverable-building.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Sacrifice à l'Homme d'osier](../commands/wickerman-sacrifice.md)
- [Construire](../commands/build.md)
- [Réparer](../commands/repair.md)
- [Terminer le mur](../commands/finish-wall.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- En début de partie, faites former des paysans sans relâche au manoir et dans les villages : plus de travailleurs, c'est plus de tout par la suite.
- Quand des pillards arrivent, [sonnez la cloche du manoir](../commands/ring-bell.md) pour que les paysans se mettent à l'abri, ou armez-les avec [Enrôler les paysans dans la milice](../commands/convert-to-militia.md) ; sans armes, ils perdent tous les combats.
- Le paysan construit tous les bâtiments de la ville ; les engins de siège et les pièges sont l'affaire du [sapeur](sapper.md).
- Contre les Païens, gardez un prêtre près des champs pour démasquer les paysans possédés.
