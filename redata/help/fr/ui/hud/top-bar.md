---
title: Barre supérieure
order: 20
translation-of: 3c82bc8ee07b
---

# Barre supérieure <!-- #top-bar -->

![La barre supérieure : sept boutons à gauche, les ressources à droite](shot:hud-top-bar)

La barre en haut de l'écran a deux moitiés. Les **boutons** sont à son extrémité gauche, les **ressources** à son extrémité droite, et une bande d'entrelacs celtiques remplit l'espace entre les deux sur un écran large.

## Statistiques et Chronologie <!-- #statistics-and-timeline -->

Deux boutons propres à wkbai précèdent les cinq autres, là où se trouvaient les entrelacs : le rail des cinq commence plus à gauche et les porte aussi.

- **Statistiques** (un diagramme en barres) ouvre la [fenêtre des statistiques](chronicle.md#statistics), comme **F6** ;
- **Chronologie** (un sablier) ouvre la [chronologie](chronicle.md#timeline), comme **F7**.

Un bouton s'éclaire sous la souris et reste **éclairé** tant que sa fenêtre est ouverte. Cliquez de nouveau dessus (ou appuyez sur la touche) pour fermer la fenêtre. L'infobulle indique la touche, telle que définie dans les [raccourcis clavier](help:controls/keys/rebind).

> wkbai : l'original n'avait ni statistiques ni chronologie en cours de partie ; il n'y avait là que des entrelacs.

## Les cinq boutons <!-- #the-five-buttons -->

Les cinq petits boutons de l'original, de gauche à droite. Un bouton est **grisé** quand il ne peut pas servir ; un clic dessus ne fait rien (et n'atteint pas non plus le champ de bataille). Un bouton **clignote** quand il y a du nouveau dans sa fenêtre, jusqu'à ce que vous l'ouvriez. Chaque infobulle dit ce que fait le bouton, ou pourquoi il est gris.

### Paramètres <!-- #settings -->

Ouvre le menu du jeu, comme **Échap** : reprendre la partie, sauvegarder, charger, recommencer, options, quitter. En solo, la partie est en pause tant que le menu est ouvert. Voir [le menu du jeu](help:ui/frontend/ingame).

### Objectifs de mission <!-- #mission-objectives -->

Ouvre la [fenêtre des objectifs](text-windows.md#mission-objectives). Le bouton n'est éclairé que dans les niveaux qui ont des objectifs (les didacticiels) ; ailleurs, il est gris. Il clignote quand un nouvel objectif que vous n'avez pas encore vu s'est ajouté. Touche : **O**.

### Diplomatie mondiale <!-- #global-diplomacy -->

Ouvre le rapport des relations de tous les joueurs entre eux ([Diplomatie mondiale](diplomacy-window.md#global-diplomacy)). Le bouton s'éclaire dès que vous possédez une **taverne**.

### Diplomatie <!-- #diplomacy -->

Ouvre la [fenêtre Diplomatie](diplomacy-window.md#diplomacy), où vous proposez des alliances ou déclarez la guerre. Le bouton est éclairé si **Autoriser la diplomatie** était activé dans le salon et s'il y a au moins un autre joueur. Il clignote quand quelqu'un vous fait une offre.

### Tributs <!-- #tributes -->

Ouvre la [fenêtre Tributs](diplomacy-window.md#tributes), pour donner de la nourriture, du bois et de l'or. Il faut un **comptoir**, et soit la diplomatie autorisée, soit une partie en équipes.

## Les ressources <!-- #the-resources -->

### Votre couleur <!-- #your-colour -->

Une petite bannière dans votre couleur de joueur, à gauche des nombres.

### Population <!-- #population -->

Deux nombres, l'un au-dessus de l'autre :

- **en haut :** votre population actuelle ;
- **en bas :** votre limite de population (la Limite de population du salon, ou celle du niveau).

Quand le nombre du haut atteint celui du bas, vous ne pouvez plus former personne avant que quelqu'un ne meure ou que la limite n'augmente.

### Nourriture, bois et or <!-- #food-wood-and-gold -->

Ce que vous avez en réserve, arrondi à l'unité. Les paysans y ajoutent leur charge quand ils la livrent à un bâtiment qui l'accepte.

### La barre de nourriture <!-- #the-food-bar -->

Sous le nombre de la nourriture, une petite barre compare ce que votre peuple mange à ce que vos fermiers peuvent fournir :

- **deux couleurs, brun et vert :** la partie brune est ce que votre peuple mange, la partie verte ce que vos fermes pourraient nourrir en plus ;
- **rouge clignotant :** votre peuple mange autant ou plus que ce que fournissent vos fermiers. Construisez des fermes ou mettez-y plus de paysans.

Le texte qui la recouvre se lit *mangé / fourni*, par exemple « 38/60 ». Sans aucune ferme, il n'y a pas de barre.

## Ligne de vitesse <!-- #game-speed-line -->

Sous l'extrémité gauche de la barre, une ligne indique la vitesse :

- **« Vitesse 1x »**, « Vitesse 2x », « Vitesse 0,5x » : la vitesse réglée avec **Pavé num. +** et **Pavé num. −** ;
- **« (réelle : 1,6x) »** à la suite, quand l'ordinateur ne peut pas tenir cette vitesse sur une carte chargée ;
- **« En pause »** quand la partie est arrêtée (**P**).

Dans un enregistrement, les [commandes de lecture](replay-controls.md) remplacent cette ligne.

> wkbai : l'original connaissait trois vitesses. wkbai double la vitesse ou la réduit de moitié à chaque pression, sans limite, et montre la vitesse réellement atteinte.

## Ligne météo <!-- #weather-line -->

Sous l'extrémité droite de la barre, quand le jour et la nuit, les saisons, la météo ou les marées sont activés pour la partie (une nouveauté de wkbai), une ligne les résume, par exemple :

« 14:20  Hiver (rude)  Neige  −4 °C  Gelé  Champs en jachère »

- **l'heure du jour** avec le jour et la nuit ;
- **la saison** (« Saison sèche » et « Saison des pluies » sous un [climat](../../mechanics/climate.md) de mousson ou de forêt tropicale humide), avec « (doux) » ou « (rude) » quand elle n'est pas normale ; **le temps qu'il fait**, et aussi, avec les [types de brouillard](../../mechanics/seasons-weather.md#the-kinds-of-fog) activés dans le salon, un brouillard qui ne couvre que certains endroits (« Ciel dégagé, brouillard matinal », « brume de mer », « nuages sur les collines ») ; **la température** ;
- **« Crue +1,2 m »** ou **« Basses eaux −0,8 m »** quand les rivières ont monté ou baissé ;
- **« Gelé »** quand l'eau a gelé assez fort pour qu'on marche dessus ;
- **« Champs en jachère »** en hiver ;
- **la marée** sur une carte avec une mer ouverte, par exemple « Marée montante, pleine mer dans 1,5 h (vive-eau) » : si elle monte ou descend, combien d'heures de jeu il reste jusqu'à la prochaine pleine ou basse mer, et « (vive-eau) » ou « (morte-eau) » à l'approche des marées les plus fortes et les plus faibles ([Flux et reflux](../../mechanics/tides.md)).

La ligne peut contenir quelques autres indications du même genre (des fermiers à l'abri pour l'hiver, par exemple). Pour leurs effets, voir [Saisons et météo](help:mechanic/seasons-weather).

## Indicateur de vent <!-- #wind-gauge -->

En haut à droite, sous les ressources, quand le [vent](../frontend/skirmish/wind.md) du salon est activé dans la partie (une nouveauté de wkbai) :

- **le cadran** tourne avec la caméra : le haut est la direction où elle regarde, et N, E, S et O marquent les côtés de la carte (N est le haut de la minicarte) ;
- **la flèche** montre où va le vent, de l'endroit d'où il vient à celui où il souffle. Elle s'allonge avec la force du vent ; elle est verte par vent léger (jusqu'à environ 5 m/s), jaune jusqu'à environ 11 m/s et rouge au-delà ;
- **sous le cadran** figurent l'origine et la vitesse du vent, par exemple « OSO 7 m/s », et son nom sur l'échelle de Beaufort, de « calme » à « tempête » ;
- **l'infobulle** donne aussi la vitesse de la rafale du moment et les effets du vent sur la partie.

L'option [Indicateur de vent (direction et force)](help:option/windGauge) le masque.
