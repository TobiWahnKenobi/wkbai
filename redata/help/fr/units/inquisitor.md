---
title: Inquisiteur
order: 10
translation-of: baeb7710b483
---

# Inquisiteur

<!-- gen:icon -->
![Inquisiteur](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 200 nourriture, 50 or |
| Consommation de nourriture | 6 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Attaque à distance | 30 toutes les 5 s, portée 70 m |
| Dégâts aux bâtiments | 25 par projectile |
| Vitesse | 4 |
| Champ de vision | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'inquisiteur est le chasseur de sorcières impérial de la [cathédrale](../buildings/cathedral-stone.md). Il brûle les hérétiques, exorcise et bannit les démons, et projette une flamme sacrée sur les ennemis à 70 m. Il a 100 points de vie, une armure de 5 à l'avant et une protection contre les flèches.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cathédrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Statue de l'Archange](../buildings/michael-statue.md) ou construire : [Observatoire](../buildings/observatory.md)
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
- [Brûler un hérétique](../commands/burn-heretic.md)
- [Exorciser les démons](../commands/exorcism.md)
- [Bannir le démon](../commands/banish.md)
- [Interroger](../commands/interrogate.md)
- [Flamme sacrée](../commands/holy-fire.md)
- [Prier](../commands/pray-at-church.md)
- [Prier pour la vertu](../commands/pray-for-righteousness.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

Ses pouvoirs utilisent sa propre barre de charge de 90 points, qui se remplit d'elle-même d'environ 1 point par seconde. Les chariots de ravitaillement ne la rechargent pas.

- **[Flamme sacrée](../commands/holy-fire.md) :** 15 points de charge par tir, soit 6 tirs avec une barre pleine. Environ un tir toutes les 5 s, portée 70 m, ligne de tir dégagée nécessaire. 30 points de dégâts et 25 aux bâtiments ; les unités à moins de 8 m de l'impact en subissent un dixième. **Contre les démons, les dégâts sont doublés.**
- **[Exorciser les démons](../commands/exorcism.md) :** 15 points de charge, 70 m, seulement sur un démon. 200 points de dégâts, partagés entre les démons de ce joueur à moins de 10 m de la cible : un démon isolé subit les 200.
- **[Bannir le démon](../commands/banish.md) :** 50 m, demande au moins 20 points de charge. Le sort coûte 1 point de charge par tranche de 17 points de vie qui restent au démon ; si vous en avez assez, le démon est renvoyé au palais de son propriétaire.
- **[Brûler un hérétique](../commands/burn-heretic.md) :** il s'approche d'un paysan qui prêche l'hérésie et le brûle.
- **[Prier](../commands/pray-at-church.md)** dans une église (piété 4 : les fidèles rapportent davantage) et **[Prier pour la vertu](../commands/pray-for-righteousness.md)** dans une cathédrale, ce qui remplit la réserve pour les actes de Dieu de l'[évêque](bishop.md), environ 0,9 par seconde et par inquisiteur.

Les démons sont la horde hurlante, la succube, la grande prêtresse, l'archidruide, le démon araignée, le ver de mort, la bête fomorienne, les élémentaires, le béhémoth et Abaddon.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Magiciens et monstres païens.** La flamme sacrée inflige 58 à un [archidruide](arch-druid.md) ou à un démon araignée, 55 à une [succube](succubus.md) ou à une [grande prêtresse](high-priestess.md), et même 35 à un béhémoth ou à Abaddon. Un exorcisme inflige jusqu'à 200.
- **Archers** : grâce à sa protection contre les flèches, une flèche ne lui fait rien de face. Le jeu le juge efficace contre les archers et les engins de siège.

## Faible contre <!-- #weak-against -->

- **Soldats ordinaires.** Contre un chevalier, sa flamme sacrée n'inflige que 18, et il a 100 points de vie : un chevalier lui inflige 24 par coup, une balle 15.
- **La panne sèche** : 6 tirs, puis environ 15 s pour chaque nouveau tir.

## Conseils <!-- #tips -->

- Envoyez les inquisiteurs contre les succubes, druides, prêtresses et monstres ennemis : c'est là qu'ils sont rentables.
- Gardez un exorcisme pour le plus gros démon, ou pour un groupe de démons serrés.
- Gardez de l'infanterie lourde devant lui ; il ne peut pas tenir une ligne.
