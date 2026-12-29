---
title: Trébuchet
order: 10
translation-of: a4452e819bf2
---

# Trébuchet

<!-- gen:icon -->
![Trébuchet](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 500 bois |
| Durée de construction | 40 s |
| Consommation de nourriture | 2 |
| Points de vie | 300 |
| Armure | 5 (avant 5, côtés 5, arrière 5) |
| Attaque au corps à corps | 5 toutes les 2 s |
| Attaque à distance | 75 toutes les 12 s, portée 160 m |
| Dégâts aux bâtiments | 65 par projectile |
| Vitesse | 2 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le trébuchet est une énorme catapulte de siège : des pierres à 75 (65 contre les bâtiments) toutes les 12 secondes environ, de 20 m à 160 m. Un [sapeur](sapper.md) le construit pour 200 nourriture et 500 bois après la recherche [Trébuchet](../upgrades/trebuchet.md) à l'[observatoire](../buildings/observatory.md) ; la construction prend 40 secondes. Un trébuchet ainsi construit a 400 points de vie (les 300 du tableau appartiennent à une autre version présente dans les données du jeu), une armure de 5 sur toutes les faces, et **ne peut pas se déplacer**.

![Un trébuchet lance une pierre sur une tour ennemie](shot:gamedata-trebuchet)

## Capacités <!-- #abilities -->

- **[Feu (trébuchet)](../commands/fire-trebuchet.md) :** il ne s'approche pas d'une cible hors de portée et ne tire pas à moins de 20 m. Chaque pierre blesse aussi toutes les unités à moins de 8 m du point d'impact, y compris les vôtres et celles de vos alliés : un dixième de ses dégâts, moins l'armure de chacune.
- **Munitions :** une barre de charge pleine contient quatre pierres ; elle remonte d'environ 1 par seconde, et bien plus vite près d'un [chariot de ravitaillement](supply-wagon.md). Après les quatre premières, il lance donc une pierre toutes les 33 secondes environ.
- **[Feu grégeois](../upgrades/greek-fire.md) et [Projectiles explosifs](../upgrades/grapeshot.md) :** après ces recherches, il lance à la place des pots à feu ou de la mitraille, un tir par barre pleine. Le feu grégeois embrase les bâtiments à moins de 10 m.
- Les flèches ne lui font qu'un quart de leurs dégâts.
- Supprimer un trébuchet rend la moitié de son bois et de sa nourriture, moins s'il est endommagé.

## Fort contre <!-- #strong-against -->

- **Les tours, les forts et les murs** : sa portée de 160 m dépasse la leur.
- **Les autres engins de siège**, cibles préférées des armes de siège dans le jeu.
- **Les masses de troupes** : 67 par pierre contre l'avant d'un [lancier](spearman.md), 60 contre celui d'un [piquier impérial](man-at-arms.md).

## Faible contre <!-- #weak-against -->

- **La cavalerie** : un [chevalier](knight.md) lui inflige 24 par coup, et il ne peut ni fuir ni riposter à courte distance.
- **Les mousquetaires** : les balles infligent 15 par tir.
- **Les lance-fusées** (200 m) et les trébuchets ennemis ont une portée supérieure ou égale à la sienne.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construit par :** [Sapeur](sapper.md) (l'engin est monté sur place comme un bâtiment, puis se met en route)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Trébuchet](../upgrades/trebuchet.md)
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
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Feu (trébuchet)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Sa portée lui permet de détruire tours et forts sans s'exposer à leurs tirs.
- Une fois construit, il ne peut plus bouger : faites-le construire par le sapeur là où vous comptez vous en servir, à moins de 160 m de la cible.
- Laissez des lanciers avec lui ; il est sans défense contre les cavaliers.
