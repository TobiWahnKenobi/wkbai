---
title: Succube
order: 10
translation-of: 80f8b0ba334f
---

# Succube

<!-- gen:icon -->
![Succube](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 or |
| Consommation de nourriture | 2 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Vitesse | 3,6 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La succube est une tentatrice païenne formée au [cercle de pierres](../buildings/henge.md) pour 100 nourriture et 50 or. Elle circule déguisée en paysanne, vole des soldats ennemis, les plonge dans la frénésie et fait des paysans des hérétiques. Elle a 100 points de vie et un coup à 15, et n'apparaît pas sur la minicarte.

## Capacités <!-- #abilities -->

- **Charge :** ses sorts puisent dans une barre de charge de 60, qui remonte d'environ 1 par seconde. Chaque sort a une portée de 50 m et prend effet 4 secondes après avoir été lancé.
- **[Charmer](../commands/charm.md)** (45 points de charge) : un soldat ennemi passe définitivement dans votre camp. La plupart des troupes peuvent être charmées, chevaliers compris ; pas les unités saintes, le clergé, l'Archange, les élémentaires, les succubes ni la légion des morts-vivants.
- **[Rage du berserker](../commands/make-baresark.md)** (60 points de charge) : jusqu'à quatre soldats près d'elle, à commencer par les plus proches de la cible, deviennent fous furieux pendant 50 secondes. Ils échappent à leur propriétaire et attaquent toutes les unités autour d'eux, amies ou ennemies, avec un quart de points de vie, de dégâts et de vitesse d'attaque en plus, mais un quart d'armure en moins. Ils reviennent ensuite à leur propriétaire. Les soldats de tous les camps peuvent être touchés : tenez donc vos propres troupes à l'écart. Les paysans ne peuvent pas devenir berserkers.
- **[Posséder](../commands/possess.md)** (exige une barre pleine) : un paysan ennemi devient vôtre, déguisé en paysan. Il peut [répandre l'hérésie](../commands/become-heretic.md) : les paysans ennemis à moins de 50 m cessent le travail et s'agenouillent autour de lui jusqu'à ce qu'un prêtre le brûle.
- **[Profaner](../commands/desecrate.md) :** postée devant une [cathédrale](../buildings/cathedral-stone.md) ennemie, elle draine la charge que celle-ci accumule pour les Actes de Dieu.
- **Déguisement :** un [prêtre](priest.md), un évêque, un inquisiteur, une grande prêtresse, un archidruide ou un espion ennemi qui la voit la démasque ; elle se déguise de nouveau quand aucun d'eux ne peut plus la voir.
- **Les sorts échouent** sur les cibles à moins de 50 m des unités saintes ou des bâtiments religieux de leur propre camp (prêtres, moines, guerriers saints, archidruides, églises, cathédrales, monastères et autres). La charge est dépensée malgré tout.

## Fort contre <!-- #strong-against -->

- **Les soldats ennemis coûteux**, qu'elle charme un par un à 50 m.
- **Les masses de troupes ennemies**, que la Rage du berserker dresse les unes contre les autres.
- **L'économie ennemie**, grâce aux paysans possédés et à l'hérésie.

## Faible contre <!-- #weak-against -->

- **Le clergé**, qui la démasque et fait échouer ses sorts ; un exorcisme lui inflige 100, soit une succube entière.
- **Tout soldat qui parvient jusqu'à elle** : elle a 100 points de vie et une armure de 5.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cercle de pierres](../buildings/henge.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Profaner](../commands/desecrate.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Rage du berserker](../commands/make-baresark.md)
- [Posséder](../commands/possess.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Charmer](../commands/charm.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Charmez](../commands/charm.md) les meilleures unités de l'ennemi, loin de ses prêtres et de ses églises.
- Lancez [Rage du berserker](../commands/make-baresark.md) au beau milieu d'une armée ennemie, vos propres hommes étant à l'écart.
- Possédez des paysans en bordure de la ville ennemie et faites-les prêcher.
- Pour arrêter une succube, gardez un prêtre avec votre armée : elle ne peut pas se cacher de lui, et ses sorts échouent à son approche.
