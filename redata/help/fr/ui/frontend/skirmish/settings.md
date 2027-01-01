---
title: Onglet « Paramètres »
order: 20
translation-of: a504bd2dd240
---

# Onglet « Paramètres » <!-- #settings-tab -->

La carte et les règles de la partie. Les valeurs de départ sont celles du jeu d'origine, sauf que « Sans brouillard de guerre » est désactivé.

![L'onglet « Paramètres » en mode standard](shot:frontend-skirmish-settings)

## Aperçu de la carte <!-- #map-preview -->

L'image de la carte choisie, en haut à gauche. Une carte sans image affiche son nom à la place.

## Filtre des joueurs <!-- #players-filter -->

**Toutes** montre toutes les cartes ; les boutons ronds **2** à **8** ne montrent que les cartes pour ce nombre de joueurs. La carte choisie reste sélectionnée si elle figure encore dans la liste filtrée.

## La liste des cartes <!-- #the-map-list -->

Les cartes jouables, sous la forme « Quatre pics (2) » : le nom, puis le nombre de positions de départ. D'abord les cartes d'escarmouche, puis les provinces de la campagne Kingmaker sous forme de cartes d'escarmouche, puis les cartes enregistrées avec l'[éditeur de cartes](../map-editor.md) et les autres [dossiers de carte](../../editor/map-format.md), sous leur propre nom (seulement avec Toutes). Une carte nommée « N Player ... » figure au contraire parmi les cartes d'escarmouche ([le bon nom pour l'escarmouche](../../editor/saving.md#name-it-for-skirmish)). Un dossier de carte peut apporter son propre jour, ses saisons et sa météo ; la partie commence alors avec eux à la place des réglages de l'[onglet « Saisons et météo »](weather.md) que vous avez laissés par défaut ([le jour et la météo propres à la carte](../../editor/map-format.md#the-maps-own-day-and-weather)). Cliquez sur une carte pour la choisir ; l'[onglet « Joueurs »](players.md) répartit de nouveau ses positions. Une carte dont le nom ne commence pas par « N Player » reçoit autant de positions qu'elle a de départs.

**Préparation de la carte :** un dossier de carte nouveau ou modifié est d'abord compilé ([le dossier de compilation](../../editor/map-format.md#the-build-folder)). Une fenêtre « Préparation de la carte », avec une barre de progression et l'étape en cours, couvre alors le salon : environ 40 secondes pour une grande carte, une seule fois après chaque modification. Le jeu ne se fige pas pendant ce temps.

## Nourriture, bois et or initiaux <!-- #start-food-wood-and-gold -->

Combien de chaque ressource tous les joueurs ont au départ (mode standard seulement). De 0 à 100 000 ; au départ 500 de nourriture, 500 de bois et 200 d'or. **-** et **+** avancent par pas de 100 (50 pour l'or) ; maintenez un bouton pour aller plus vite, maintenez Maj pour des pas dix fois plus grands.

## Limite de population <!-- #population-limit -->

Le nombre maximal de personnes (paysans et soldats) par joueur : de 10 à 10 000, 200 au départ, par pas de 10 (100 avec Maj). Mode standard seulement.

## Ressources aléatoires (« Ress. aléatoires ») <!-- #randomise-resource -->

Si la pierre et l'or de la carte restent là où son auteur les a mis. **Désactivé :** oui. **Bas**, **Moyen** (au départ) ou **Élevé :** ils sont retirés puis replacés au hasard, près de chaque manoir et sur toute la carte, dans cette quantité. Un clic passe au choix suivant.

## Mode standard et mode Valhalla <!-- #standard-mode-and-valhalla-mode -->

Les deux sortes de partie :

- **MODE STANDARD :** chaque joueur commence avec une ville et développe une économie et une armée.
- **MODE VALHALLA :** chaque joueur commence avec un manoir et une armée achetée avec des points de ressources dans l'[onglet « Composition des armées »](army.md). Capturer et tenir des drapeaux rapporte des points de victoire ; le premier joueur qui atteint la limite gagne, et un joueur dont toutes les unités ont péri perd. Les réglages de ressources cèdent la place aux cinq propres au Valhalla.

## Points de ressources <!-- #resource-points -->

Valhalla seulement : les points dont chaque joueur dispose pour enrôler une armée. De 0 à 100 000, 2 500 au départ, par pas de 250.

## Limite de points de victoire <!-- #victory-point-limit -->

Valhalla seulement : les points de victoire qu'il faut pour gagner. Chaque drapeau tenu en rapporte à son détenteur à chaque seconde. De 1 000 à 1 000 000, 10 000 au départ, par pas de 1 000.

## Nourriture au Valhalla <!-- #valhalla-mode-food -->

Valhalla seulement : la nourriture dont chaque joueur dispose pour nourrir son armée. De 0 à 1 000 000, 20 000 au départ, par pas de 1 000.

## Vies par unité <!-- #unit-lives -->

Valhalla seulement : combien de fois une unité tombée revient. 0 correspond à **Illimitées**, la valeur par défaut ; sinon de 1 à 100.

## Drapeaux à capturer <!-- #capturable-flags -->

Valhalla seulement : combien de drapeaux à se disputer sont placés sur la carte. De 0 à 20, 4 au départ.

## Équipes regroupées <!-- #team-placement -->

Quand des équipes sont choisies dans l'onglet « Joueurs », les coéquipiers partent de positions voisines autour de la carte, au lieu de celles que leur donnait la liste. Chaque joueur garde sa couleur. Désactivé au départ.

## Commencer en pause <!-- #start-paused -->

Propre à wkbai, désactivé au départ, en solo seulement. Activé : la partie attend une fois chargée, et l'écran affiche « La partie est en pause. Appuyez sur P pour commencer. » (avec votre propre [touche de pause](../../../controls/keys.md#game), si vous l'avez changée). Tant que vous n'appuyez pas sur la touche, l'IA, les unités, la météo et l'horloge sont à l'arrêt. En attendant, vous pouvez regarder autour de vous et donner des ordres ; vos unités se mettent en route dès que la partie commence, mais le prix d'une unité que vous formez est prélevé aussitôt.

C'est un seul réglage pour toutes les parties en solo : les escarmouches, la [campagne](../campaign-map.md#start-paused), les [didacticiels](../tutorial.md#start-paused), les [sauvegardes et les enregistrements](../load.md#start-paused), et un niveau recommencé. Il figure sur chacun de ces écrans et il est gardé aussitôt pour toutes les parties suivantes. Les parties multijoueur, les courts niveaux cinématiques d'une campagne et l'éditeur de cartes n'attendent jamais.

## Pièce du roi <!-- #king-piece -->

Mode standard seulement. Chaque joueur reçoit un roi devant son manoir, avec une bannière ; si votre roi meurt, vous perdez. Désactivé au départ.

## Sans brouillard de guerre <!-- #clear-fog-of-war -->

Activé : tout le monde voit toute la carte pendant toute la partie. Désactivé (par défaut dans wkbai) : vous ne voyez que ce que voient vos unités et vos bâtiments, et ce que vous avez exploré reste assombri. Voir [brouillard de guerre](help:mechanic/fog-of-war).

## Autoriser la diplomatie <!-- #allow-diplomacy -->

Activé, sans équipes choisies : les joueurs peuvent changer leurs relations pendant la partie (proposer une alliance, faire la paix, déclarer la guerre). Avec des équipes, celles-ci restent de toute façon les mêmes toute la partie, et les coéquipiers peuvent s'envoyer des tributs. Voir [diplomatie](help:mechanic/diplomacy).

## Reconnaissance d'équipe <!-- #team-reconnaissance -->

Activé : tous les joueurs commencent avec la recherche qui permet aux alliés de voir ce que voient leurs unités respectives.

## Tribus barbares <!-- #barbarian-tribes -->

Activé : une ou deux huttes barbares apparaissent à des endroits au hasard, accessibles depuis un manoir. Les barbares sont un joueur à part entière, hostile à tous. Les gardes d'un village sortent de son cercle de huttes pour combattre les ennemis qui s'approchent, et ses pillards partent de la lisière du village.

## IA agressive <!-- #aggressive-ai -->

Propre à wkbai, activé au départ : les généraux IA gardent moins de paysans et attaquent dès qu'ils ont les moyens d'avoir une armée. Désactivé, ils jouent comme le veulent les seuls scripts de l'original. Une [IA Lua](players.md#ai) exige que cette option soit activée.

## Paysans gratuits pour l'IA <!-- #free-peasants-for-the-ai -->

Propre à wkbai, activé au départ (mode standard, avec l'IA agressive) : chaque général IA reçoit 50 de nourriture, le prix d'un paysan, toutes les 30 secondes pendant les 20 premières minutes. Tous reçoivent autant, 2 000 de nourriture en tout ; les joueurs humains ne reçoivent rien. Désactivé, les généraux IA partent dans les mêmes conditions que vous. Dans les deux cas, une IA à qui il reste moins de 4 paysans et trop peu de nourriture pour en former un reçoit de quoi former le suivant. Une partie sauvegardée avant que wkbai ait ce réglage continue sans les paysans gratuits.

## Enregistrer la partie <!-- #record-game -->

Propre à wkbai, désactivé au départ : la partie est enregistrée pour être revue dans [Charger une partie > Enregistrements](../load.md#replays). Un enregistrement ne contient que la configuration et les ordres donnés, il reste donc petit.

## En multijoueur <!-- #in-multiplayer -->

Le salon de l'hôte a d'autres paramètres dans cet onglet, voir [le salon de l'hôte](../multiplayer/host.md#the-hosts-settings) : Verrouiller, L'IA remplace les joueurs qui partent, Autoriser les spectateurs, et les règles pour les mods, les versions et les agents joueurs des invités.

> wkbai : tous les interrupteurs et réglages de l'original sont là, avec les mêmes valeurs par défaut, sauf « Sans brouillard de guerre », que wkbai laisse désactivé.
