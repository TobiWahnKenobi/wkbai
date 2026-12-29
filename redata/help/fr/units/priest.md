---
title: Prêtre
order: 10
translation-of: 079456174683
---

# Prêtre

<!-- gen:icon -->
![Prêtre](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 150 nourriture, 150 bois |
| Consommation de nourriture | 4 |
| Points de vie | 80 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 15 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Le prêtre est l'homme de Dieu des Impériaux, formé à l'[église](../buildings/church-stone.md) pour 150 nourriture et 150 bois. Il double les dégâts de vos troupes, brûle les démons, démasque les espions et les succubes, et fait travailler vos paysans plus dur. Il n'a que 80 points de vie et un coup à 15, mais les flèches le blessent à peine : il ne subit qu'un quart de leurs dégâts.

## Capacités <!-- #abilities -->

- **Charge :** ses sorts puisent dans une barre de charge de 60, qui remonte d'environ 1 par seconde.
- **[Bénir](../commands/bless.md)** (60 points de charge, portée 50 m) : la cible et jusqu'à 7 de ses plus proches alliés à moins de 20 m infligent des **dégâts doublés**, au corps à corps comme à distance, pendant 30 secondes. Une bénédiction lève aussi une malédiction. Un prêtre chargé de [garder](../commands/guard.md) une unité la bénit de lui-même quand il a assez de charge.
- **[Exorciser les démons](../commands/exorcism.md)** (15 points de charge, portée 70 m) : 100 de dégâts à une unité démoniaque, répartis entre les unités démoniaques de ce joueur à moins de 10 m d'elle. Les unités démoniaques sont la [succube](succubus.md), la [grande prêtresse](high-priestess.md), l'[archidruide](arch-druid.md), les élémentaires, la [bête fomorienne](rock-thrower.md), le [ver de mort](infernal-engine.md), le [démon araignée](horde-spewer.md), la [horde hurlante](gibbering-horde.md), le [béhémoth](behemoth.md) et [Abaddon](abaddon.md).
- **[Brûler un hérétique](../commands/burn-heretic.md) :** brûle un hérétique qui prêche (un paysan possédé par une succube) et libère les paysans qui l'écoutaient. Ne demande pas de charge.
- **Démasquer :** les espions, les succubes et les paysans possédés de l'ennemi qui entrent dans son champ de vision (25 m) perdent leur déguisement.
- **Protection sacrée :** les sorts ennemis (Charmer, Posséder, Rage du berserker) échouent sur vos unités à moins de 50 m de lui.
- **[Prier](../commands/pray-at-church.md) :** désignez-lui une église que personne d'autre n'occupe. Tant qu'il y prie, vos paysans s'arrêtent dans cette église pour prier toutes les sept livraisons, et en repartent capables de porter 1 unité de marchandises de plus.
- **[Prier pour la vertu](../commands/pray-for-righteousness.md) :** à votre cathédrale ou au bâtiment où s'accomplit le sacrifice pour l'Archange, il accélère les choses (0,3 toutes les 1,1 seconde).

## Fort contre <!-- #strong-against -->

- **Les démons et les lanceurs de sorts païens** : un seul exorcisme retire 100 points de vie à une [succube](succubus.md) isolée (elle en a 100).
- **Les espions et les paysans possédés**, qu'il démasque.
- **Les archers** : leurs flèches l'égratignent à peine.

## Faible contre <!-- #weak-against -->

- **Tout soldat qui parvient jusqu'à lui**, surtout la cavalerie et les mousquetaires (les balles lui infligent tous leurs dégâts, moins son armure de 5).
- Un démon au milieu d'un groupe partage l'exorcisme avec les autres : chacun en subit donc moins.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Église](../buildings/church-stone.md)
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
- [Exorciser les démons](../commands/exorcism.md)
- [Interroger](../commands/interrogate.md)
- [Brûler un hérétique](../commands/burn-heretic.md)
- [Bénir](../commands/bless.md)
- [Attaquer](../commands/attack.md)
- [Prier](../commands/pray-at-church.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Prier pour la vertu](../commands/pray-for-righteousness.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- [Bénissez](../commands/bless.md) votre première ligne juste avant le choc ; 30 secondes de dégâts doublés suffisent à gagner la plupart des combats.
- Adjoignez un prêtre à chaque armée qui affronte des Païens : il démasque les succubes et fait échouer leurs sorts.
- Exorcisez les démons isolés ; contre une foule, les dégâts se dispersent.
- Envoyez un prêtre inactif [prier](../commands/pray-at-church.md) chez vous.
