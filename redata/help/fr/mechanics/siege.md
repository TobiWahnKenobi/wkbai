---
title: Siège
order: 110
translation-of: 9c3900930f2a
---

# Siège <!-- #siege -->

Les bâtiments et les murs sont solides. Une épée ou une lance n'inflige que **0,1** dégât de structure par coup : une armée sans engins de siège peut mettre une éternité à venir à bout d'une seule maison. Pour briser une ville, il vous faut les bons outils.

## Dégâts de structure <!-- #structural-damage -->

Les dégâts aux bâtiments se comptent à part de ceux aux unités. Quelques exemples tirés des données du jeu :

| Attaquant | Dégâts de structure |
|---|---|
| soldats, paysans | 0,1 par coup |
| [Sapeur](../units/sapper.md) | 20 par coup |
| [Bélier](../units/battering-ram.md), [bête fomorienne](../units/rock-thrower.md) | 40 par coup |
| Boulet de [mangonneau](../units/mangonel.md) | 40 |
| Boulet de [bombarde](../units/bombard.md) | 50 |
| Boulet de [trébuchet](../units/trebuchet.md) | 65 |
| [Lance-fusées](../units/rocket-launcher.md) | 135 par coup, fusées 250 près du point d'impact |
| [Éléphant de guerre impérial](../units/war-elephant.md), grands élémentaires | 80 à 100 |
| [L'Archange](../units/michael.md), [Abaddon](../units/abaddon.md) | 150 |

Le feu inflige lui aussi des dégâts continus ([bâtiments et construction](buildings-and-construction.md#fire)).

## Engins de siège <!-- #siege-engines -->

- **Portées.** Les engins de siège tirent loin (un mangonneau à 90 m, une bombarde à 150 m, un trébuchet à 160 m, des fusées à 200 m), mais ne peuvent rien toucher de près : 15 m pour un mangonneau, 20 m pour un trébuchet ou une bombarde, 25 m pour les fusées.
- **Mise en place.** Un trébuchet est construit sur place et y reste : il ne peut pas se déplacer. Un lance-fusées doit être [attelé](../commands/limber.md) (5 secondes) pour se déplacer et [mis en batterie](../commands/unlimber.md) pour tirer. Les mangonneaux et les bombardes tirent sans attendre.
- **Dégâts de zone.** Les pierres touchent tout le monde dans un rayon de 8 m autour de leur point de chute, vos propres hommes compris ([combat](combat.md#splash-and-friendly-fire)). Ceux qui construisent ou réparent un bâtiment touché sont blessés aussi.
- **Le feu grégeois** (recherche pour le trébuchet) embrase les bâtiments dans un rayon de 10 m.
- **Les munitions** s'épuisent ; un [chariot de ravitaillement](../units/supply-wagon.md) les reconstitue.
- **Protégez-les.** Les engins de siège sont lents et faibles de près. La cavalerie légère et les troupes de corps à corps ne font qu'une bouchée d'un engin sans escorte.

## Franchir les murs <!-- #getting-over-and-through-walls -->

- **[Tour de siège](../units/siege-tower.md) :** poussée contre un mur, elle permet aux troupes de la [gravir](../commands/scale-siege-tower.md) et de redescendre de l'autre côté.
- **Les [sapeurs](../units/sapper.md)** creusent des [mines explosives](../buildings/explosive-mine.md) (recherche à l'armurerie) sous les murs et les bâtiments et les font exploser. Un sapeur ennemi peut [désamorcer](../commands/defuse-mine.md) une mine.
- **Les [espions](../units/spy.md)** peuvent mettre le feu aux bâtiments ([Incendier](../commands/arson.md)) et [faire sauter les portes](../commands/blow-open-gates.md).
- **Un chemin bloqué :** quand des soldats ne peuvent pas atteindre leur cible parce qu'un mur ou un bâtiment ennemi leur barre le passage, ils attaquent ce mur ou ce bâtiment. Les archers et les mousquetaires tirent dessus.

## Se défendre <!-- #defending -->

- **Les murs** viennent avec la ville. La recherche de la maison des guildes transforme votre palissade en murs de pierre, puis en murs de la Renaissance et en murs impériaux ([Passage au mur fortifié](../upgrades/stockade-to-unaligned-wall.md), [Passage au mur crénelé](../upgrades/unaligned-wall-to-technological-wall.md), [Passage au rempart](../upgrades/technological-wall-to-celestial-wall.md)).
- **Les portes fortifiées** laissent sortir vos troupes et tiennent les ennemis devant le mur. Ouvrez-les et fermez-les depuis leur panneau.
- **Les tours et les forts** tirent quand ils ont une garnison ([garnisons](buildings-and-construction.md#garrisons)). Une garnison est expulsée, indemne, quand son bâtiment tombe sous 10 %.
- **Réparez** les murs avec des paysans ([Réparer le mur](../commands/repair-wall.md)), même pendant une attaque.

![Un trébuchet et des mangonneaux pilonnent un mur de pierre sous la garde de piquiers](shot:mech-siege-trebuchet)

> **wkbai.** Ni l'original ni wkbai ne permettent de marcher sur les murs : les troupes de la tour de siège arrivent au sol, de l'autre côté.
