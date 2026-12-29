---
title: Navires
order: 115
translation-of: 771b0a871874
---

# Navires <!-- #ships -->

## Des ports seulement sans généraux IA <!-- #docks-only-without-ai-generals -->

Le [port](../buildings/dock-wood.md) n'apparaît dans votre menu de construction que si **aucun général IA** ne participe à la partie : parties multijoueurs entre humains, ou escarmouche où vous êtes seul sur la carte. L'IA d'origine ne savait pas se servir des navires ; les données du jeu les retirent donc quand elle joue. Un port exige un [village](../buildings/village-wood.md).

> wkbai : ses IA se servent de navires de leur propre chef ([l'IA en mer](ai-opponents.md#the-ai-at-sea)) ; votre bouton Port suit toujours la règle des données du jeu.

## Les bateaux <!-- #boats -->

Le port construit :

| Bateau | Rôle |
|---|---|
| [Cogue](../units/cog.md) | transport de troupes et lignes de ravitaillement |
| [Corsaire](../units/arrow-boat.md) | tire des carreaux sur les navires et les rivages |
| [Brûlot](../units/fire-boat.md) | un navire de guerre qui tire comme le corsaire |
| [Caraque](../units/mangonel-boat.md) | lance des pierres (nécessite une armurerie ou un arcanum) |
| [Galéasse](../units/bombard-boat.md) | tire des boulets de canon (impossible avec une cathédrale ou un temple de la Lune) |

- Les bateaux ne naviguent que sur l'eau et le sol ne les ralentit pas.
- Un bateau endommagé se répare dans un port ([Réparer (au port)](../commands/docking.md)).
- Avec les marées du salon activées, un bateau dans moins de 0,8 m d'eau s'échoue jusqu'au retour de la marée ([bateaux échoués](tides.md#boats-aground)).

## La navigation et le vent <!-- #sailing-and-the-wind -->

Avec le réglage [Vent](../ui/frontend/skirmish/wind.md) du salon et ses **Effets sur le jeu** activés (propres à wkbai), le vent modifie la vitesse d'un bateau selon sa route. Les navires ont des voiles carrées et des rames : ils filent le mieux vent arrière et le moins bien droit contre le vent :

| Allure | Vent de 8 m/s | Vent de 16 m/s ou plus |
|---|---|---|
| Vent arrière | +25 % | +50 % |
| Vent de travers | +12 % | +24 % |
| Contre le vent | −35 % | −65 % |

Un bateau n'est jamais plus lent que 35 % de sa vitesse, ni plus rapide que 160 %. L'[indicateur de vent](../ui/hud/top-bar.md#wind-gauge) montre dans quel sens souffle le vent : sa flèche pointe vers l'endroit où il va. Cela fonctionne avec ou sans les saisons.

> wkbai : dans l'original, le vent n'existe pas, et les bateaux gardent la même vitesse à toutes les allures.

## Transporter des troupes <!-- #carrying-troops -->

- Une cogue porte une **charge de 40**. Chaque passager pèse : les fantassins et les paysans 1, la plupart des cavaliers 2, les charrettes, les chariots, les béliers, les bombardes et les lance-fusées 5, quelques grandes unités 3 ou 4, les plus grandes créatures de 10 à 15.
- Sélectionnez les troupes et faites un clic droit sur la cogue ([Monter à bord](../commands/board-vessel.md)), ou faites-les [embarquer](../commands/pick-up-passenger.md) par la cogue. Elle gagne le point du rivage le plus proche d'elles.
- [Débarquer](../commands/unload-passengers.md) les dépose à terre à l'endroit le plus proche où elles peuvent se tenir.
- Les passagers comptent toujours dans votre population et mangent. Si la cogue coule, ils sombrent avec elle.

## Lignes de ravitaillement <!-- #supply-routes -->

Une cogue peut transporter des marchandises entre des ports ([Établir une ligne de ravitaillement par mer](../commands/set-up-oversea-supply-route.md)), comme le font les charrettes à terre ([Établir une ligne de ravitaillement par terre](../commands/set-up-overland-supply-route.md)). [Annuler le ravitaillement](../commands/clear-supply-route.md) y met fin.

![Une cogue embarque des piquiers dans un port](shot:mech-naval-cog)
