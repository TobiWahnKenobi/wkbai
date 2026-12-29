---
title: Construire
order: 10
translation-of: de00c4b31f3e
---

# Construire

<!-- gen:icon -->
![Construire](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Rôle <!-- #role -->

« Construire », c'est élever un bâtiment à partir de ses fondations. Dans wkbai, vous ne cliquez pas sur un bouton nommé « Construire » : le menu de construction du bâtisseur montre un bouton par bâtiment qu'il peut élever. Choisissez-en un, placez-le ([placer les bâtiments](../controls/building-placement.md)), et les bâtisseurs sélectionnés s'y rendent et se mettent au travail.

## Fonctionnement <!-- #how-it-works -->

- **Qui construit quoi :** les [paysans](../units/peasant.md) élèvent les bâtiments de votre ville. Le [sapeur](../units/sapper.md) est le seul à pouvoir monter les engins de siège et les [mines explosives](../buildings/explosive-mine.md) ; la [grande prêtresse](../units/high-priestess.md) est la seule à pouvoir ériger le [cercle de pierres](../buildings/henge.md).
- **Distance :** un bâtisseur travaille jusqu'à 6,5 m du chantier.
- **Avancement :** à chaque coup de l'animation de travail, le bâtisseur ajoute la même part de la solidité du bâtiment. Cette part dépend du temps de construction : les grands bâtiments demandent donc beaucoup plus de coups que les petits (une [cathédrale](../buildings/cathedral-stone.md) demande dix fois le travail d'un [port](../buildings/dock-wood.md)).
- **Plusieurs bâtisseurs :** leurs coups s'additionnent, tout simplement. Deux bâtisseurs vont deux fois plus vite, trois trois fois plus vite ; il n'y a pas de plafond.
- **Coût :** le prix est payé quand vous placez les fondations. La construction elle-même ne coûte rien de plus.
- **Dégâts en cours de construction :** si le chantier a été touché pendant les travaux, il lui manque encore de la solidité à la fin. Il compte alors comme un bâtiment endommagé et les bâtisseurs passent à [Réparer](repair.md), ce qui coûte des ressources.
- **Une fois terminé :** la charpente devient le bâtiment fini et tous les bâtisseurs s'arrêtent. Chacun va ensuite aux fondations inachevées les plus proches à moins de 50 m ; ceux qui bâtissent un mur passent au tronçon suivant ([Construire un mur](build-wall.md)).
- **Limites :** une unité sous l'emprise de [Posséder](possess.md) ne peut pas construire.

> **wkbai.** Les données du jeu contiennent aussi un simple bouton « Construire » ; le panneau de commandes de wkbai l'omet et ne montre que les boutons « Construire <bâtiment> ».

## Proposé par <!-- #offered-by -->

<!-- gen:trained -->
- **Proposé par :** [Grande prêtresse](../units/high-priestess.md), [Observatoire](../buildings/observatory.md), [Paysan](../units/peasant.md), [Sapeur](../units/sapper.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien : l'ordre est là dès que l'unité ou le bâtiment l'est.
<!-- /gen:needs -->

