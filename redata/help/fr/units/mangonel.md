---
title: Mangonneau
order: 10
translation-of: 092c78d3f829
---

# Mangonneau

<!-- gen:icon -->
![Mangonneau](game:interface/icons/characters/tech_mangonel.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 200 bois |
| Consommation de nourriture | 2 |
| Points de vie | 200 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 30 toutes les 2 s |
| Attaque à distance | 30 toutes les 7 s, portée 90 m |
| Dégâts aux bâtiments | 40 par projectile |
| Vitesse | 3,7 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le mangonneau est la première catapulte de siège que vous pouvez former, sans aucune recherche : 200 points de vie et une pierre à 30 (40 contre les bâtiments) toutes les 7 secondes environ, de 15 m à 90 m. Il coûte 200 nourriture et 200 bois à l'[armurerie](../buildings/armoury-stone.md). Il ne peut entrer ni en forêt ni en terrain rocheux.

## Capacités <!-- #abilities -->

- **[Feu (mangonneau)](../commands/fire-mangonel.md) :** si la cible est hors de portée, il s'en approche de lui-même. Chaque pierre blesse aussi toutes les unités à moins de 8 m du point d'impact, y compris les vôtres et celles de vos alliés : un dixième de ses dégâts, moins l'armure de chacune.
- **Munitions :** une barre de charge pleine contient trois pierres ; elle remonte d'environ 1 par seconde, et bien plus vite près d'un [chariot de ravitaillement](supply-wagon.md). Après les trois premières, il lance donc une pierre toutes les 19 secondes environ.
- **Les flèches** ne lui font qu'un quart de leurs dégâts ; il assène même un coup à 30 à quiconque s'approche.

## Fort contre <!-- #strong-against -->

- **Les autres engins de siège**, que le jeu considère comme les meilleures cibles d'une arme de siège : béliers, trébuchets, lance-fusées, tours de siège.
- **Les tours et les murs** : 40 points de solidité par pierre, hors de portée de la plupart des tours.
- **L'infanterie serrée** : 22 par pierre contre l'avant d'un [lancier](spearman.md), sans compter les éclats sur ses voisins.
- **Les archers**, dont les flèches le blessent à peine.

## Faible contre <!-- #weak-against -->

- **La cavalerie** : un [chevalier](knight.md) lui inflige 24 par coup (armure de 5 à l'avant, presque nulle à l'arrière), et il ne peut pas tirer à moins de 15 m.
- **Les mousquetaires et les dragons à cheval** : les balles infligent 15 par tir.
- **Son propre camp** : les éclats touchent vos troupes qui combattent près de la cible.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Armurerie](../buildings/armoury-stone.md)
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
- [Ne pas tirer](../commands/hold-fire.md)
- [Interroger](../commands/interrogate.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Feu (mangonneau)](../commands/fire-mangonel.md)
- [Attaquer](../commands/attack.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Gardez-le derrière vos troupes : il ne peut rien toucher à moins de 15 m.
- Réservez les trois premières pierres à l'essentiel ; ensuite, il ralentit jusqu'à ce qu'un chariot de ravitaillement le recharge.
- Faites-le protéger des cavaliers par des lanciers.
