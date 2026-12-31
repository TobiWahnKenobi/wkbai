---
title: Outils de développement et de triche
order: 90
translation-of: dbccd16ab578
---

# Outils de développement et de triche <!-- #developer-and-cheat-tools -->

Ces fenêtres sont destinées aux créateurs de mods, aux testeurs et aux curieux. Elles montrent, et peuvent changer, l'état de toute la partie ; ce sont donc des **touches de triche** : elles ne fonctionnent

- qu'en **solo**,
- pas dans un enregistrement,
- qu'avec le **Mode triche** activé dans les paramètres de l'escarmouche, ou sur un niveau ouvert pour être modifié.

Ailleurs, ces touches ne font rien. Ce sont de simples fenêtres d'outils : vous pouvez les déplacer et changer leur taille. Comme l'[éditeur de cartes](#map-editor), elles sont dans la [langue](help:option/language) que vous avez choisie, là où leurs textes existent dans cette langue. Les noms tirés des fichiers du jeu (objets, items, ordres) restent tels qu'ils y figurent.

## Fenêtre du serveur (Ctrl+F1) <!-- #server-window-ctrlf1 -->

Action du clavier : [Fenêtre du serveur](keys.md#cheat-keys-cheat-mode-only). La partie telle que le serveur la connaît, c'est-à-dire la vérité, brouillard de guerre ou non :

- **Messages du serveur :** ce que le serveur a dit.
- **Arbre des objets (serveur) :** tous les objets de la partie, joueur par joueur.
- **Propriétés de l'objet (serveur) :** l'objet choisi dans l'arbre : ses valeurs (items), ses objets associés, ses ordres et ses tâches.
- **Autres fenêtres**, par exemple les cases de la carte.

Tant qu'elle est ouverte, la fenêtre du serveur occupe l'écran à la place du jeu. **Ctrl+F1** la referme, dans tous les cas. (F1 seule ouvre l'aide.)

## Débogueur (F2) <!-- #debugger-f2 -->

Action du clavier : [Débogueur](keys.md#cheat-keys-cheat-mode-only). La partie telle que votre écran la voit :

- **Messages du client**, **Arbre des objets (client)** et **Propriétés de l'objet (client)**, comme ci-dessus, pour ce que votre client connaît. Un clic gauche sur le champ de bataille choisit l'objet sous la souris.
- **Caméra :** où elle est et où elle regarde.
- **Pose :** choisissez n'importe quel objet des données du jeu et placez-le pour n'importe quel joueur.
- **Diagnostic**, et **Commandes :** ses onglets donnent des ordres, font apparaître des unités et dressent des bâtiments.
- **Débogage de l'interface client :** les objets affichés, la fréquence d'images et la durée des images, **Mode développeur** (sélectionner n'importe quoi, montrer les objets provisoires de l'éditeur), le terrain affiché ou non, la direction du soleil et le placage de relief.
- **Test des ambiances sonores** (dans Débogage de l'interface client) : choisissez **Petit feu de forêt**, **Grand feu de forêt (grondant)** ou **Coup de foudre**, puis cliquez sur la carte pour en déclencher un à cet endroit (un clic droit ou Échap range l'outil ; réservé à l'hôte, avec la triche activée) ; le tonnerre devant la caméra à 0,3, 1, 2,5 ou 6 km, sans impact ; les cris d'animaux et les bruits de village à la demande (mouette, chouette, loup, pic, canard, mouton, vague qui se brise, crépitement d'un feu, coups de hache, cloche d'église) ; et **Sons en cours**, ce que l'[ambiance](../options/ambience.md) joue en ce moment.

## Panneau d'environnement (F9) <!-- #environment-panel-f9 -->

Action du clavier : [Panneau d'environnement](keys.md#cheat-keys-cheat-mode-only). Le jour et la nuit, les saisons et la météo de wkbai tels qu'ils sont en ce moment (heure, saison, temps, température, nuages, pluie, neige, humidité, glace, niveau de l'eau, lune), avec des réglages pour les changer sur-le-champ. La rigueur d'une saison choisie ici (par exemple un hiver rude) s'applique aussitôt à l'année en cours, et pas seulement à partir de la suivante. **Types de brouillard** active ou désactive les [types de brouillard](../mechanics/seasons-weather.md#the-kinds-of-fog) (quand les saisons sont activées), et quatre curseurs placés dessous maintiennent à une force donnée le temps de brouillard, le brouillard matinal, la brume de mer et les nuages sur les collines ; tout à gauche, c'est de nouveau la météo qui décide. Quand les saisons sont activées, **Nébulosité** maintient la quantité de nuages, et **Bancs de nuages** leur répartition plus ou moins inégale ([bancs et trouées](../options/graphics/sky-weather.md#clouds)) : 0 % donne un ciel uniforme, 100 % la force habituelle, 200 % la plus grande. **Base des nuages** maintient la hauteur des nuages bas (de 100 à 400 m), et **Essor des nuages** leur développement en hauteur (de 25 % à 200 % de ce qui est habituel par ce temps ; les nuages d'orage gardent leur propre hauteur). **Temps suivant** montre le temps qui suivra celui-ci (**Pas encore tiré** tant que rien n'est décidé) et permet de le choisir, dans une partie avec un [climat](../mechanics/climate.md) ; **Voiles en avance** maintient la part des nuages d'altitude qui viennent [avant la pluie](../options/graphics/sky-weather.md#clouds). Déplacer un curseur fixe sa valeur pour tous les joueurs de la partie, et elle est enregistrée avec la partie ; le bouton à côté (**Aléatoire**, **Selon l'air**, **Selon l'heure** ou **Selon la météo**) la rend à la météo. Le vent peut venir de n'importe laquelle des 16 directions de la rose des vents. En bas, la [marée](../mechanics/tides.md) : son niveau actuel, si elle monte ou descend, à quel point on est proche de la vive-eau et combien d'heures il reste jusqu'aux prochaines pleine et basse mers ; **Marées** les active ou les désactive, et **Marnage en côte ouverte** fixe pour la partie le marnage de vive-eau d'une côte ouverte.

## Temps de rendu des images <!-- #frame-timings -->

**Ctrl+F12** (action du clavier [Temps de rendu des images](keys.md#windows-and-tools), sans triche) : combien de temps chaque image demande au processeur et à la carte graphique sur les dernières secondes, et la part de chaque étape. Pour trouver ce qui ralentit une grande carte.

La ligne sous les graphiques dit comment arrivent les mesures de la carte graphique :

- **« Mesures GPU en retard de 2 images »** : de combien elles arrivent après l'image ; quelques images, c'est normal. Si aucune n'est arrivée depuis plus de 60 images, la ligne devient orange : **« Pas de nouvelle mesure GPU depuis ... images »**.
- **« ... images mesurées sur ... »** : combien d'images ont les mesures de la carte.
- **« ignorées, GPU trop en retard »** : des images sans mesures, parce que la carte avait encore trop d'images précédentes à terminer.
- **« illisibles »** : des images dont la carte n'a pas rendu les mesures.
- **« passes au-delà de la limite »** : des étapes d'une image restées sans mesure, parce que l'image en compte trop ou affiche cette étape très souvent. Une étape qui n'en a jamais eu porte « - » dans le tableau.

Les trois dernières n'apparaissent que s'il y en a.

## Éditeur de cartes <!-- #map-editor -->

**F8** (action du clavier [Éditeur de cartes](keys.md#windows-and-tools)) ouvre l'éditeur de cartes par-dessus le niveau en cours, en solo, sur un niveau ouvert pour être modifié (menu principal, Éditeurs, Éditeur de cartes). Voir [l'éditeur de cartes](help:ui/editor).

## Contrôle par agent <!-- #agent-control -->

wkbai peut laisser un programme (un « agent », par exemple un assistant IA) jouer en passant par l'écran, si vous l'activez dans **Options > Contrôle par agent**. Tant qu'il est activé :

- l'écran de l'agent porte un bandeau et un cadre, et chaque joueur voit « [AGENT] Contrôle par agent activé pour : » avec les noms en haut de l'écran ;
- **Ctrl+Alt+F12** (action du clavier [Contrôle par agent : reprendre la main](keys.md#game)) reprend la souris et le clavier à l'agent ; une nouvelle pression les lui rend.

Voir [Contrôle par agent](help:option/agentControl).
