---
title: Abaddon
order: 10
translation-of: af20b6aa1322
---

# Abaddon

<!-- gen:facts -->
```facts
blueprint: Abaddon
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 500 nourriture, 250 or |
| Consommation de nourriture | 20 |
| Points de vie | 800 |
| Armure | 50 (avant 25, côtés 15, arrière 15) |
| Attaque au corps à corps | 100 toutes les 2 s |
| Dégâts aux bâtiments | 150 par coup |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Abaddon est le seigneur démon de la voie païenne pure, la réponse païenne à [l'Archange](michael.md). Il sort de [l'Homme d'osier](../buildings/wickerman.md) après la recherche [Invoquer Abaddon](../upgrades/sacrifice-for-abaddon.md) : 800 points de vie, une armure de 25 à l'avant et de 15 sur les autres côtés, des coups à 100 et 150 points de dégâts aux bâtiments par coup. Il est lent (vitesse 4), ne peut être ni soigné, ni possédé, ni transporté par bateau, et vous ne pouvez en avoir qu'un à la fois.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** construire : [L'Homme d'osier](../buildings/wickerman.md)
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
- [Abaddon : attaquer le joueur de la cible](../commands/abaddon-attack-player-of-target.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Il combat de son propre chef.** Dès son apparition, il forme sa propre armée et attaque sans ordre les ennemis à moins de 100 m. Il s'en prend d'abord aux bâtiments religieux (cathédrale, église, saint chapitre, scriptorium, monastère), puis à tout le reste. L'ordre [Abaddon : attaquer le joueur de la cible](../commands/abaddon-attack-player-of-target.md) désigne le joueur ennemi qu'il doit poursuivre.
- **Coups balayants.** Chaque coup touche aussi jusqu'à 4 autres unités ennemies à moins de 5 m de sa victime, avec tous ses dégâts.
- **Piétinement.** Quand sa barre de charge est pleine (80 points, soit environ 76 s) et que des ennemis sont en vue, il frappe le sol du pied : chaque unité et chaque bâtiment ennemis à moins de 15 m subissent 16 points de dégâts par mètre à l'intérieur de ce cercle, jusqu'à 240 juste à côté de lui. L'armure ne compte pas. La barre se vide ensuite.
- **Il brûle les infidèles.** La première fois qu'il voit une unité ennemie, un éclair lui inflige 85 points de dégâts. Si elle en meurt, elle s'embrase.
- **Terreur.** Les paysans, ainsi que les miliciens, lanciers, éclaireurs, barbares, mercenaires, marchands, lanceurs de javelot, écuyers et cavaliers de bataille inactifs, s'enfuient à sa vue. Il ne peut effrayer de nouveau chacun d'eux qu'au bout de 60 s.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Tout ce qui va à pied ou à cheval.** À 100 par coup, il tue un archer ou un paysan sur-le-champ et un chevalier en deux coups (88 par coup), et le balayage touche aussi leurs voisins.
- **Flèches et javelots.** Il est protégé contre les petits projectiles : flèches et javelots n'infligent que le quart de leurs dégâts, et face à son armure de 15–25, il n'en reste rien du tout.
- **Bâtiments religieux et villes.** 150 points de dégâts aux bâtiments par coup, plus le piétinement.

## Faible contre <!-- #weak-against -->

- **Pouvoir sacré.** L'ordre [Exorciser les démons](../commands/exorcism.md) d'un [inquisiteur](inquisitor.md) inflige jusqu'à 200 points de dégâts à un démon, et sa [flamme sacrée](../commands/holy-fire.md) fait double effet sur les démons (60 avant armure, donc 35 par tir).
- **[L'Archange](michael.md)** (75 par coup, 50 après armure) et les engins lourds. Un boulet de [bombarde](bombard.md) inflige encore 20, une balle de mousquetaire seulement 1.
- **Lenteur et taille.** À la vitesse 4, il ne peut ni rattraper la cavalerie ni poursuivre les archers, et les projectiles l'usent peu à peu.

## Conseils <!-- #tips -->

- Envoyez-le contre les églises et la cathédrale de l'ennemi, et faites suivre votre armée derrière son piétinement.
- Tenez-le loin des inquisiteurs : faites-les d'abord tuer par vos propres troupes.
- Contre Abaddon, ne gaspillez pas vos flèches. Employez des mousquetaires, des bombardes, des inquisiteurs et de l'infanterie lourde sur les côtés, et gardez les paysans hors de sa vue.
