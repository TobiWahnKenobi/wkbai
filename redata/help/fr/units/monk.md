---
title: Moine
order: 10
translation-of: e32dd917e806
---

# Moine

<!-- gen:icon -->
![Moine](game:interface/icons/characters/celestial_monk.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monk
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 10 nourriture |
| Points de vie | 80 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 8 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le moine est un guérisseur. Un [monastère](../buildings/monastery.md) ou un [saint chapitre](../buildings/holy-chapter.md) achevé amène un moine avec lui ; aucun bouton ne permet d'en former d'autres, si bien qu'un moine mort n'est pas remplacé. Les moines n'acceptent aucun ordre : ils agissent d'eux-mêmes.

## Capacités <!-- #abilities -->

- **Soins :** toutes les 4 secondes, les moines d'un monastère cherchent les alliés blessés à moins de 50 m de celui-ci, vont les trouver et les soignent rapidement (15 points de vie par demi-seconde, 25 après la recherche [Chirurgie](../upgrades/surgery.md)), gratuitement. Quand tout le monde est rétabli, ils retournent au monastère.
- **Mise à l'abri :** quand un soldat ennemi approche à moins de 50 m, les moines s'enferment dans le monastère jusqu'à ce que le danger soit passé.
- **Protection sacrée :** les sorts ennemis (Charmer, Posséder, Rage du berserker) échouent sur vos unités à moins de 50 m d'un moine.

## Fort contre <!-- #strong-against -->

- Rien au combat (un coup à 8).

## Faible contre <!-- #weak-against -->

- **N'importe quel assaillant.** Il a 80 points de vie.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Monastère](../buildings/monastery.md), [Saint chapitre](../buildings/holy-chapter.md)
- **Provient de :** construire : [Saint chapitre](../buildings/holy-chapter.md), construire : [Monastère](../buildings/monastery.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Monastère](../buildings/monastery.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Seulement les ordres de base.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Les moines ne sont pas des combattants : ils restent près de leur monastère. Ramenez-y vos troupes blessées pour les faire soigner gratuitement.
- Un monastère près du front est un hôpital de campagne gratuit, mais son moine se cache dès que l'ennemi approche.
