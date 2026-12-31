---
title: Espion
order: 10
translation-of: 878aab0f2c28
---

# Espion

<!-- gen:icon -->
![Espion](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 50 or |
| Consommation de nourriture | 1 |
| Points de vie | 120 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Vitesse | 3 |
| Champ de vision | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'espion opère derrière les lignes ennemies. Il circule déguisé en paysan, se cache dans les charrettes, met le feu aux bâtiments, fait sauter les portes et attire les paysans ennemis dans votre camp. Il coûte 100 nourriture et 50 or à la [taverne](../buildings/tavern-wood.md), a 120 points de vie et voit à 50 m, mais ne se bat pas mieux qu'un paysan (coup à 15, armure de 5).

## Capacités <!-- #abilities -->

- **Déguisement :** aux yeux de l'ennemi, un espion a toujours l'air d'un paysan, et les soldats ennemis ne l'attaquent pas d'eux-mêmes. Il est démasqué quand un [prêtre](priest.md) ou un évêque (25 m), un inquisiteur (70 m), une grande prêtresse (30 m), un archidruide (35 m) ou un espion (50 m) de l'ennemi le voit ; tout le monde l'attaque alors. Quand il ne voit plus aucun d'eux, il se déguise de nouveau. Les éclaireurs et les tours ne percent pas son déguisement. Pour en savoir plus : [déguisements et espions](../mechanics/disguises-and-spies.md).
- **[Monter dans la charrette](../commands/enter-cart.md) :** l'espion se cache dans une charrette, un seul par charrette, et voyage sans être vu. Il en descend quand la charrette livre son chargement ou qu'elle est détruite. Toutes les 4 secondes, vous apercevez l'endroit où elle se trouve.
- **[Faire sauter les portes](../commands/blow-open-gates.md) :** 10 secondes devant une porte fortifiée ennemie la détruisent d'un seul coup.
- **[Espionner l'infanterie](../commands/spy-on-infantry.md) :** 5 secondes devant une caserne ou une salle des guerriers ennemie révèlent un court instant sur la carte tous les fantassins de ce joueur.
- **[Incendier](../commands/arson.md) :** 15 secondes devant un bâtiment ennemi y mettent le feu.
- **[Sainte mission](../commands/start-mission.md) :** une fois que vous avez construit un [monastère](../buildings/monastery.md), toutes les 20 secondes, le paysan ennemi le plus proche à moins de 25 m vient prier avec l'espion, se rend à votre monastère et devient votre [archer](archer.md), votre [écuyer](mounted-spearman.md) ou votre [lancier](spearman.md) (tant que vous n'avez pas atteint votre limite de population). [Ne plus convertir les paysans ennemis](../commands/stop-mission.md) y met fin.

## Fort contre <!-- #strong-against -->

- **Les portes fortifiées et les bâtiments**, par la ruse plutôt que par la lame.
- **Les paysans ennemis**, que sa mission transforme en soldats à vous.

## Faible contre <!-- #weak-against -->

- **Le clergé et les lanceurs de sorts** qui le démasquent, puis n'importe quel soldat.
- En combat ouvert, il perd contre presque tout.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Taverne](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- **Peut devenir ou faire apparaître :** [Archer](archer.md), [Écuyer](mounted-spearman.md), [Lancier](spearman.md)
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Monter dans la charrette](../commands/enter-cart.md)
- [Halte](../commands/halt.md)
- [Faire sauter les portes](../commands/blow-open-gates.md)
- [Espionner l'infanterie](../commands/spy-on-infantry.md)
- [Interroger](../commands/interrogate.md)
- [Incendier](../commands/arson.md)
- [Attaquer](../commands/attack.md)
- [Monter à bord](../commands/board-vessel.md)
- [Mettre en garnison](../commands/garrison.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
- [Sainte mission](../commands/start-mission.md)
- [Ne plus convertir les paysans ennemis](../commands/stop-mission.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Ouvrez une porte ennemie avec [Faire sauter les portes](../commands/blow-open-gates.md) juste au moment où votre armée arrive.
- Entrez dans une ville ennemie caché dans une charrette, puis éclipsez-vous quand elle livre son chargement.
- Vérifiez qu'il n'y a pas de prêtres ennemis avant d'envoyer un espion : un seul en vue, et sa couverture tombe.
- Vos propres prêtres et espions démasquent les espions ennemis ; gardez-en un près de votre caserne et de vos portes.
