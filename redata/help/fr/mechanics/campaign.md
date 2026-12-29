---
title: La campagne Kingmaker
order: 200
translation-of: fc7443968517
---

# La campagne Kingmaker <!-- #the-kingmaker-campaign -->

La campagne est la conquête du pays d'Orbis, province après province. Chaque province est une bataille sur sa propre carte contre un ou plusieurs généraux IA. Ce que vous gagnez dans une province vous suit dans la suivante. Les écrans sont décrits dans [les écrans de campagne](help:ui/frontend/campaign).

## Commencer une campagne <!-- #starting-a-campaign -->

- **Nouvelle campagne :** donnez-lui un nom. Vous pouvez régler son départ : nourriture, matériaux et or de départ, et jusqu'à 3 **progrès** de chaque sorte, païens, impériaux et de la Renaissance. Une nouvelle campagne s'ouvre sur l'histoire, avec Angland sélectionnée.
- **Charger une campagne :** reprenez une campagne sauvegardée. Chaque campagne garde ses provinces conquises, ce qu'elle emporte d'une province à l'autre et sa propre graine aléatoire.

## La carte <!-- #the-map -->

- **Où vous pouvez attaquer :** au début, seulement la province de départ ; ensuite, toute province voisine d'une des vôtres. Celles-ci portent le repère de cible.
- **Les provinces conquises** prennent les couleurs de leur région. Vous pouvez les rejouer, mais elles ne donnent pas de bonus une seconde fois.
- **Le panneau** montre la province sous la souris (ou celle que vous avez choisie) : ses généraux IA et leur niveau, ce que rapporte sa conquête, et son histoire.
- **Les généraux** que vous rencontrez sont tirés de la graine de la campagne : ceux de l'histoire dans leurs provinces, les autres selon leur niveau (Conscrit, Vétéran, Élite ; [adversaires IA](ai-opponents.md)).

## Jouer une province <!-- #playing-a-province -->

- Vous commencez à la position 1 avec ce que votre campagne emporte : sa **nourriture, ses matériaux et son or**, sa **limite de population** et ses **progrès**.
- **Angland**, la première province, fixe son propre départ la première fois que vous la jouez : 600 de nourriture, 600 de matériaux, 300 d'or et une limite de population de 100. Vos progrès sont conservés.
- **Les progrès** décident des bâtiments que vous pouvez construire : un bâtiment demande assez de progrès de son allégeance ([allégeance](alignment.md#in-the-campaign)).
- **Chaque province a ses propres objectifs** et ses scènes d'histoire. Le briefing apparaît dans une fenêtre au début ; les objectifs de mission (O, ou le bouton de la barre du haut) énumèrent ce qu'il faut faire, et un anneau doré sur la minicarte peut montrer où.
- Le brouillard de guerre est toujours actif. Le jour et la nuit, les saisons et la météo de wkbai sont désactivés.
- **Une défaite** vous ramène au menu principal ; la province reste à conquérir, et vous pouvez réessayer.

## Butin de guerre <!-- #spoils-of-war -->

Gagner une province la conquiert et donne son bonus. Il s'agit le plus souvent :

- d'une **limite de population** plus élevée (+20 ou +40 dans la plupart des provinces) ;
- d'un **progrès** (païen, impérial ou de la Renaissance) ;
- de **nourriture** ou de **matériaux** en plus (+50 ou +100) pour les provinces suivantes.

Vos réserves à la fin d'une province ne sont pas conservées ; ce qui vous suit, c'est le registre propre à la campagne, que chaque bonus augmente.

![La carte de campagne avec les provinces conquises et les prochaines cibles](shot:mech-campaign-map)

## Autres campagnes <!-- #other-campaigns -->

Kingmaker est lue dans le fichier de campagne d'origine à son chargement et se joue comme elle l'a toujours fait. Un mod peut apporter d'autres campagnes, ou modifier Kingmaker, sous forme de fichiers `campaign.json` : une carte de conquête comme celle de Kingmaker, des chapitres à la suite, ou une campagne à embranchements dont la prochaine mission dépend de la façon dont vous avez gagné la précédente. La page [créer des campagnes et des missions](campaigns-and-missions.md) explique comment les faire.

> **wkbai.** Les campagnes sont gardées dans les fichiers propres à wkbai ; les profils `.usr` de l'original ne peuvent pas être chargés. La carte de chaque province figure aussi dès le début dans la liste des escarmouches.
