---
title: Bélier
order: 10
translation-of: 85e87f687029
---

# Bélier

<!-- gen:icon -->
![Bélier](game:interface/icons/characters/unaligned_battering_ram.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Battering Ram
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 bois |
| Durée de construction | 40 s |
| Consommation de nourriture | 2 |
| Points de vie | 150 |
| Armure | 5 (avant 15, côtés 15, arrière 15) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Dégâts aux bâtiments | 40 par coup |
| Vitesse | 3,5 |
| Champ de vision | 2 (10 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le bélier enfonce les portes et les murs. Un [sapeur](sapper.md) le construit sur place pour 200 bois ; il n'a pas besoin d'équipage. Il a 150 points de vie, une armure de 15 de tous côtés et une protection contre les flèches, et chaque coup inflige 40 points de dégâts aux bâtiments, toutes les 2 secondes, jusqu'à 10 m de distance. Il est lent (vitesse 3,5) et ne peut pas gravir de pentes de plus de 30°.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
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
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **Coups de bélier :** 40 points de dégâts aux bâtiments par coup. Contre des soldats, il n'inflige que 15.
- **Protection contre les flèches :** flèches et javelots n'infligent que le quart de leurs dégâts, ce qui, contre une armure de 15, ne fait rien.
- Une [cogue](cog.md) peut le transporter ; il y prend la place de 5 soldats.

## Fort contre <!-- #strong-against -->

- **Portes, murs et bâtiments.** Il ne sert qu'à cela.
- **Archers et javelots** : ils ne peuvent lui faire aucun mal.

## Faible contre <!-- #weak-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Tout soldat qui l'atteint.** Un chevalier lui inflige 14 par coup, un [homme d'armes](pikeman.md) 20, un [piquier impérial](man-at-arms.md) 23, et il n'a que 150 points de vie. Tous les soldats sont jugés efficaces contre lui.
- **Mousquetaires** (5 par balle) et engins de siège.

## Conseils <!-- #tips -->

- Escortez-le : il ne peut pas se défendre contre des soldats.
- Abattez d'abord les archers du mur ; ils ne peuvent rien contre le bélier, mais ils blesseront son escorte.
- Contre un bélier, faites sortir par la porte n'importe quelles troupes de corps à corps : même la milice en vient à bout.
