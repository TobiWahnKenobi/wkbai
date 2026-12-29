---
title: Élémentaire de pierre
order: 10
translation-of: e2a8ae3a8ee8
---

# Élémentaire de pierre

<!-- gen:facts -->
```facts
blueprint: Stone Elemental Large
```

<!-- facts:static -->
| | |
|---|---|
| Points de vie | 500 |
| Attaque au corps à corps | 100 toutes les 2 s |
| Dégâts aux bâtiments | 20 par coup |
| Vitesse | 2 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'élémentaire de pierre est un géant de roche qu'un [archidruide](arch-druid.md) tire d'un affleurement rocheux en l'éveillant, une fois que vous avez construit un [arcanum](../buildings/arcanum.md). À sa taille maximale, il a 500 points de vie, des coups à 100 et une armure de 30 sur toutes les faces, mais il se traîne à une vitesse de 2. C'est un démon : il ne mange rien et ne peut pas être soigné.

## Capacités <!-- #abilities -->

- **[Éveiller l'élémentaire de pierre](../commands/awaken-stone-elemental.md) :** le druide se place à côté d'un affleurement rocheux et dépense autant de charge que celui-ci contient de pierre (de 10 à 200). La roche est épuisée. La taille de l'élémentaire est la quantité de pierre divisée par 200 (au moins un cinquième) : une petite roche donne un petit élémentaire, avec moins de points de vie et des coups plus faibles, mais un peu plus rapide.
- **Il rétrécit quand il est blessé :** tant qu'il a 200 points de vie ou plus, chaque blessure le rend plus petit, plus faible et plus rapide.
- **Il dure** jusqu'à ce qu'il soit tué ou que son druide meure ; il retombe alors en petits rochers (10 pierre chacun) que vous pouvez exploiter.
- Tant qu'il vit, la charge de son druide remonte un tiers moins vite ; elle retrouve son rythme à la mort de l'élémentaire.
- Il ne subit qu'un quart des dégâts d'une flèche et peut traverser l'eau à gué.

## Fort contre <!-- #strong-against -->

- **Presque tout ce qui se bat au corps à corps.** À travers une armure de 30, un [chevalier](knight.md) ou un [lancier](spearman.md) ne fait rien du tout, un [homme d'armes](pikeman.md) 5. Il inflige 88 à un chevalier.
- **Les projectiles** : les flèches et les balles infligent 1 ou rien ; la pierre d'un [mangonneau](mangonel.md) 1.
- **Les bâtiments** : ses coups démolissent les murs et les tours.

## Faible contre <!-- #weak-against -->

- **L'exorcisme** : un [prêtre](priest.md) lui inflige 100.
- **Les fusées**, qui ignorent l'armure, et les pierres de [trébuchet](trebuchet.md) (45).
- **Les coups les plus lourds** : l'[Archange](michael.md) lui inflige 45, un [éléphant de guerre impérial](war-elephant.md) 20, et l'infanterie lourde bénie ou améliorée passe à travers son armure.
- **Sa lenteur** : à une vitesse de 2, n'importe qui peut lui échapper en marchant.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** [Éveiller l'élémentaire de pierre](../commands/awaken-stone-elemental.md)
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
- [Interroger](../commands/interrogate.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Attaquer](../commands/attack.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Il est très lent : éveillez-le là où le combat viendra à lui, ou juste à côté des murs que vous voulez abattre.
- Utilisez les plus gros rochers que vous trouvez : un élémentaire de taille maximale est bien plus résistant.
- Protégez le druide : s'il meurt, l'élémentaire s'effondre.
