---
title: Guerrier saint
order: 10
translation-of: 37a2c303dee1
---

# Guerrier saint

<!-- gen:icon -->
![Guerrier saint](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 20 or |
| Consommation de nourriture | 2 |
| Points de vie | 180 |
| Armure | 12 (avant 16, côtés 9, arrière 6) |
| Attaque au corps à corps | 37 toutes les 2,5 s |
| Vitesse | 8,5 |
| Champ de vision | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le guerrier saint est un chevalier de la foi formé au [saint chapitre](../buildings/holy-chapter.md) : 180 points de vie, un coup à 37 toutes les 2,5 secondes, une vitesse de 8,5 et une bonne armure sur toutes les faces (16 à l'avant, 9 sur les côtés, 6 à l'arrière), pour 100 nourriture et 20 or. C'est une cavalerie lourde qui sait aussi soigner et combattre les démons.

## Capacités <!-- #abilities -->

- **[Soigner](../commands/monastic-knight-heal.md) :** coûte 10 points de charge par seconde et rend à un allié situé à moins de 5 m 15 points de vie par seconde (25 après la recherche [Chirurgie](../upgrades/surgery.md)). Une barre de charge pleine (30) permet trois soins, soit 45 points de vie. Une fois le patient rétabli, il passe à l'allié blessé le plus proche dans un rayon de 30 m. Les engins de siège et les autres unités réparables ne peuvent pas être soignés ainsi.
- **Il se soigne lui-même** quand il est blessé, inactif et sans ennemi à moins de 30 m, tant qu'il lui reste de la charge.
- **[Exorciser les démons](../commands/exorcism.md) :** 20 de dégâts à une unité démoniaque à moins de 70 m, répartis entre la cible et ses congénères démoniaques à moins de 10 m d'elle. Coûte 15 points de charge.
- **Protection sacrée :** les sorts ennemis (Charmer, Posséder, Rage du berserker) échouent sur vos unités à moins de 50 m d'un guerrier saint. Lui-même ne peut pas être charmé.
- La barre de charge remonte d'environ 1 par seconde.

## Fort contre <!-- #strong-against -->

- **Les archers et les mousquetaires** : 35 par coup contre un [archer](archer.md).
- **Les engins de siège** : 32 par coup contre un [mangonneau](mangonel.md).
- **Les projectiles** : les flèches n'ont guère d'effet sur une armure de 16 (un [archer](archer.md) inflige 1, une [chasseresse de l'aube](pagan-archer.md) 4).
- **Les lanceurs de sorts païens et les démons** comme la [succube](succubus.md), qu'il frappe durement et dont il bloque les sorts.

## Faible contre <!-- #weak-against -->

- **Les piquiers en formation, de face** : un [guerrier du soleil](pagan-pikeman.md) lui inflige 24 par coup, et une ligne en formation l'oblige à rompre le combat après un seul coup, sauf s'il est en coin.
- **Les monstres et les géants** : un [élémentaire de pierre](stone-elemental-large.md) ou l'[éléphant de guerre impérial](war-elephant.md) le surclassent.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Saint chapitre](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Saint chapitre](../buildings/holy-chapter.md)
- Camp impérial ou neutre seulement : le bouton disparaît dès que vous construisez ce bâtiment : [Arbre de mai](../buildings/maypole.md) (la voie païenne).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Distribuer des rations (baron Artos, formation)](../commands/artos-formation-supply.md)
- [Soigner](../commands/monastic-knight-heal.md)
- [Exorciser les démons](../commands/exorcism.md)
- [Se mettre en formation](../commands/formation.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Utilisez [Soigner](../commands/monastic-knight-heal.md) entre les combats pour remettre l'armée sur pied ; laissé inactif hors d'atteinte de l'ennemi, il se soigne lui-même.
- Faites-le chevaucher avec votre armée contre les Païens : sa présence fait échouer les sorts des succubes ennemies.
- Chargez les archers et les engins en [coin](../commands/formation.md) : le premier coup compte triple.
