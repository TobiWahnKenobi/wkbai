---
title: Élémentaire de bois
order: 10
translation-of: 1f9e03c6ea13
---

# Élémentaire de bois

<!-- gen:facts -->
```facts
blueprint: Wood Elemental
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 or |
| Points de vie | 200 |
| Armure | 20 (avant 15, côtés 15, arrière 15) |
| Attaque au corps à corps | 40 toutes les 2 s |
| Dégâts aux bâtiments | 10 par coup |
| Vitesse | 5 |
| Champ de vision | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'élémentaire de bois est un arbre éveillé par un [archidruide](arch-druid.md) : 200 points de vie, un coup à 40 toutes les 2 secondes avec une grande allonge, une armure de 15 sur toutes les faces et une vitesse de 5. C'est un démon : il ne mange rien et ne peut pas être soigné.

## Capacités <!-- #abilities -->

- **[Éveiller l'élémentaire de bois](../commands/awaken-wood-elemental.md) :** le druide se place à côté d'un arbre et dépense 75 points de charge. L'arbre rétrécit pendant 15 secondes, puis l'élémentaire en sort. Aucun bâtiment n'est nécessaire.
- **Il dure** jusqu'à ce qu'il soit tué ou que son druide meure ; il redevient alors un arbre.
- Tant qu'il vit, la charge de son druide remonte un quart moins vite ; elle retrouve son rythme à la mort de l'élémentaire.
- Il ne subit qu'un quart des dégâts d'une flèche.

## Fort contre <!-- #strong-against -->

- **Les archers et l'infanterie légère** : 38 par coup contre un [archer](archer.md), et les flèches ne traversent pas son armure.
- **Les lanciers** : 32 par coup contre l'avant d'un [lancier](spearman.md), qui lui en rend 15.

## Faible contre <!-- #weak-against -->

- **L'exorcisme** : un [prêtre](priest.md) lui inflige 100, la moitié de ses points de vie.
- **L'infanterie lourde** : un [homme d'armes](pikeman.md) lui inflige 20 par coup, un [guerrier du soleil](pagan-pikeman.md) 25.
- **Les mousquetaires** : les balles infligent 5 par tir, les flèches rien.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** [Éveiller l'élémentaire de bois](../commands/awaken-wood-elemental.md)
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
- [Attaquer](../commands/attack.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Il ne coûte pas cher : éveillez-en un dans n'importe quel bois proche d'un combat, puis d'autres tant que le druide a de la charge.
- Servez-vous de sa vitesse (5) et de son allonge pour rattraper les archers.
- Tenez-le à l'écart des prêtres ennemis.
