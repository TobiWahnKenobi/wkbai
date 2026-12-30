---
title: L'écran de jeu
order: 10
translation-of: b824286c97cd
---

# L'écran de jeu <!-- #the-in-game-screen -->

![L'écran entier dans une escarmouche, un paysan sélectionné](shot:hud-overview)

Le champ de bataille remplit la fenêtre. L'interface en occupe les bords, pour que le milieu reste dégagé.

## Les éléments <!-- #the-parts -->

| Où | Quoi | Page |
|---|---|---|
| Tout en haut | **La barre supérieure.** À gauche : Paramètres, Objectifs de mission, Diplomatie mondiale, Diplomatie et Tributs. À droite : votre couleur, la population, la nourriture, le bois et l'or. | [Barre supérieure](top-bar.md) |
| Sous la barre supérieure, à gauche | **La ligne de vitesse :** la vitesse du jeu, ou « En pause ». | [Barre supérieure](top-bar.md#game-speed-line) |
| Sous la barre supérieure, à droite | **La ligne météo :** l'heure du jour, la saison, le temps et la température, quand ils sont activés. | [Barre supérieure](top-bar.md#weather-line) |
| En haut à droite, sous les ressources | **L'indicateur de vent :** d'où vient le vent et quelle est sa force, quand la partie a du vent. | [Barre supérieure](top-bar.md#wind-gauge) |
| Sous la barre supérieure, au milieu | **Les annonces :** nouvelles diplomatiques et tributs, dans la couleur du joueur concerné. | [Discussion et annonces](chat.md#notices) |
| En haut à gauche | **Le menu de construction** (un bâtisseur sélectionné) ou **les boutons de formation et de recherche** (un bâtiment sélectionné). | [Boutons d'ordres](command-panel.md) |
| En bas à gauche | **Le panneau de sélection :** l'unité ou le bâtiment sélectionné tourne dans sa fenêtre, avec ses points de vie, son nom et ses valeurs ; les boutons d'ordres sont sur le pourtour. | [Panneau de sélection](selection-panel.md) |
| En bas à gauche, dans le panneau de sélection | **Le cadran de formation** (une formation sélectionnée). | [Boutons d'ordres](command-panel.md#formation-buttons) |
| En bas à droite | **La minicarte** avec ses quatre boutons, et au-dessus les tubes d'**activité des paysans**. | [Minicarte](minimap.md), [Activité des paysans](peasant-activity.md) |
| À gauche, à un dixième de la hauteur | **Les messages de la discussion** (multijoueur). | [Discussion et annonces](chat.md) |
| Sur le champ de bataille | Anneaux de vie, barres de vie des bâtiments, noms des héros, cercles de portée, drapeaux d'ordres. | [Sur le champ de bataille](world-markers.md) |
| Partout | **Les fenêtres :** textes et briefings du jeu, objectifs de mission, fenêtres de diplomatie, statistiques et chronologie. | [Fenêtres de texte](text-windows.md), [Fenêtres de diplomatie](diplomacy-window.md), [Statistiques et chronologie](chronicle.md) |

Le pointeur de la souris change lui aussi selon ce que ferait un clic droit : voir [Curseurs](cursors.md).

## Infobulles <!-- #tooltips -->

Laissez la souris un instant sur un bouton : une infobulle donne son nom. Celles des boutons d'ordres disent pourquoi un ordre est impossible pour l'instant (« pas assez d'or », par exemple), avec les mots des données du jeu.

## Masquer l'interface <!-- #hiding-the-interface -->

**F3** (raccourci [Afficher ou masquer l'interface](../../controls/keys.md#windows-and-tools)) masque la barre supérieure, les deux panneaux du bas, la minicarte, les boutons d'ordres, les barres de vie et les noms des héros. Appuyez de nouveau pour les faire revenir. Les fenêtres ouvertes, comme les statistiques, restent. C'est utile pour les captures d'écran ou pour regarder une bataille.

## Quand l'interface est verrouillée <!-- #when-the-interface-is-locked -->

Pendant certaines scènes de la campagne et des didacticiels (une introduction, une fin), le script du niveau désactive l'interface :

- la barre supérieure et les panneaux disparaissent ;
- le jeu ne réagit ni aux clics ni aux touches : vous ne pouvez rien sélectionner, ni donner d'ordres, ni déplacer la caméra ;
- **Échap** ouvre toujours le menu du jeu, et la fenêtre de la scène réagit toujours aux clics : son bouton OK vous rend donc l'interface.

La lecture d'un enregistrement n'est jamais verrouillée.

## Images par seconde <!-- #frames-per-second -->

Avec **Afficher les i/s** ([option](help:option/showFps)), un petit cadre sombre sous la ligne de vitesse montre la fréquence d'images et la durée d'une image (« 60 FPS 16.40 ms (p99 18.20) »). Le deuxième nombre est la durée moyenne par image ; p99 est celle des images les plus lentes.

## Contrôle par agent <!-- #agent-control -->

Quand un joueur a activé le contrôle par agent, tous les joueurs voient en haut au centre une bannière dorée : « [AGENT] Contrôle par agent activé pour : », suivi des noms. Voir [Outils de développement et de triche](../../controls/developer-tools.md#agent-control).

## Taille de l'écran <!-- #screen-size -->

L'interface est prévue pour une fenêtre d'au moins 1024 pixels de large. Dans une fenêtre plus étroite, la barre supérieure rétrécit pour tenir. **Taille de l'interface**, dans les options, agrandit ou réduit toute l'interface pour les écrans à haute résolution.

> wkbai : la disposition de l'original est conservée, avec des ajouts propres à wkbai : les lignes de vitesse et de météo, les noms des unités et leur nombre d'ennemis tués, le portrait qui tourne, les barres de vie des bâtiments et les nombres en couleur de l'activité des paysans.
