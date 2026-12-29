---
title: Démon araignée
order: 10
translation-of: b333f64a47f2
---

# Démon araignée

<!-- gen:icon -->
![Démon araignée](game:interface/icons/characters/pagan_horde_spewer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Horde Spewer
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 300 nourriture, 25 or |
| Consommation de nourriture | 3 |
| Points de vie | 500 |
| Armure | 10 (avant 2, côtés 0, arrière 0) |
| Attaque à distance | 30 toutes les 4 s, portée 30 m |
| Vitesse | 10 |
| Champ de vision | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le démon araignée est un monstre païen rapide du [cercle de pierres](../buildings/henge.md) : vitesse 10, 500 points de vie, et un jet d'acide qui brûle tout devant lui. Il n'a presque pas d'armure (2 à l'avant, 0 ailleurs) et aucune attaque au corps à corps.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Cercle de pierres](../buildings/henge.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Observatoire](../buildings/observatory.md) ou construire : [L'Homme d'osier](../buildings/wickerman.md)
- Camp païen ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Église](../buildings/church-stone.md) (la voie impériale).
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
- [Jet d'acide](../commands/spew-acid.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Jet d'acide](../commands/spew-acid.md) :** chaque unité et chaque bâtiment ennemis dans un cône de 45° d'ouverture et de 35 m de long devant lui perdent 30 points de vie et 50 points de solidité. L'armure ne compte pas. Il crache à environ 30 m de sa cible.
- **Réserve d'acide :** une barre de charge de 150 points, pleine au départ. Chaque jet en coûte 25, soit 6 jets avec une barre pleine. Elle se remplit d'elle-même d'environ 1 point par seconde, et plus vite près d'un [chariot de ravitaillement](supply-wagon.md).
- **[Ne pas tirer](../commands/hold-fire.md) / [Tirer à volonté](../commands/fire-at-will.md)** désactivent et réactivent les jets automatiques.
- **Démoniaque :** la flamme sacrée lui inflige le double de dégâts et l'ordre [Exorciser les démons](../commands/exorcism.md) agit sur lui. Verte pousse ne peut pas le changer en arbre.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Troupes serrées.** 30 à chaque homme dans le cône, à travers toute armure : deux jets tuent un bloc d'archers ou de mousquetaires (50 points de vie).
- **Infanterie lourde, engins de siège et bâtiments.** Ses dégâts fixes ignorent leur armure, et 50 points de dégâts aux bâtiments par jet font mal aux maisons et aux murs. Le jeu le juge efficace contre l'infanterie lourde, la cavalerie et les engins de siège.

## Faible contre <!-- #weak-against -->

- **Élémentaires** : le jeu les juge efficaces contre lui, et ils ne craignent guère le reste de votre armée.
- **Tout ce qui l'atteint.** Avec une armure de 2, une flèche lui inflige 13 et un chevalier 27. Une fois son acide épuisé, il ne peut plus riposter.
- **[Inquisiteurs](inquisitor.md)** : 58 par flamme sacrée et jusqu'à 200 pour un exorcisme.

## Conseils <!-- #tips -->

- Servez-vous de sa vitesse : foncez, aspergez une formation dense ou un bloc d'archers, puis filez.
- Surveillez la barre de charge ; à moins de 25, il est sans défense.
- Contre lui, dispersez vos troupes et envoyez la cavalerie quand il n'a plus d'acide.
