---
title: Touches
order: 70
translation-of: 3519353677ce
---

# Touches <!-- #keys -->

Chaque touche présentée ici est liée à une **action du clavier** : celle-ci a jusqu'à deux touches, et toutes deux peuvent être changées (voir [Changer les touches](#changing-the-keys)). Les tableaux donnent les touches par défaut, groupées comme dans la page **Options > Commandes > Clavier**. Les touches marquées *maintenir* agissent tant que vous les maintenez ; les autres agissent une fois par pression.

« Où » indique quand une touche fonctionne : **partout** (dans une partie, un enregistrement ou les menus ouverts par-dessus), **partie** (en jouant, pas dans un enregistrement), **éditeur** ou **enregistrement**.

## Caméra <!-- #camera -->

| Action | Touches | Où | Effet |
|---|---|---|---|
| Défiler vers l'avant | Haut, W | partout, *maintenir* | Déplace la caméra dans la direction où elle regarde |
| Défiler vers l'arrière | Bas, S | partout, *maintenir* | En arrière |
| Défiler à gauche | Gauche, A | partout, *maintenir* | À gauche |
| Défiler à droite | Droite, D | partout, *maintenir* | À droite |
| Défiler plus vite | Maj gauche, Maj droite | partout, *maintenir* | Le défilement et les crans de la molette, trois fois plus vite (option) |
| Tourner la caméra | Pavé num. 0 | partout, *maintenir* | Bougez la souris pour tourner, comme avec le bouton central |
| Aller à la sélection | Espace | partie | Encore : l'unité sélectionnée suivante ; une formation compte pour une seule étape |

Voir [Caméra](camera.md).

## Sélection et ordres <!-- #selection-and-orders -->

| Action | Touches | Où | Effet |
|---|---|---|---|
| Ordre suivant sous le curseur | E | partie | L'ordre suivant qui convient sous la souris ([Curseurs](../ui/hud/cursors.md#more-than-one-order)) |
| Détruire la sélection | Suppr | partie | Détruit aussitôt ce qui est sélectionné (dans l'éditeur de cartes : le retire, avec possibilité d'annuler) |
| Tourner le bâtiment à placer (à gauche) | [ | partie | Un quart de tour |
| Tourner le bâtiment à placer (à droite) | ] | partie | Un quart de tour dans l'autre sens |
| Sélectionner un village | V | partie | Encore : le suivant |
| Sélectionner un paysan inactif | I | partie | Encore : le suivant |
| Sélectionner un prêtre, un druide, une succube ou un sapeur | X | partie | Encore : le suivant |
| Sélectionner une caserne | B | partie | Encore : la suivante |
| Sélectionner une écurie | L | partie | Encore : la suivante |
| Sélectionner un bâtiment économique | K | partie | Encore : le suivant |
| Sélectionner le manoir, le donjon, le château ou le palais | M | partie | Encore : le suivant |
| Sélectionner un bâtiment en feu | Z | partie | Encore : le suivant |
| Sélectionner un éclaireur ou un espion | N | partie | Encore : le suivant |
| Sélectionner un chariot de ravitaillement | C | partie | Encore : le suivant |
| Sélectionner un comptoir | T | partie | Encore : le suivant |
| Sélectionner une tour ou un fort | Y | partie | Encore : le suivant |
| Sélectionner un port | U | partie | Encore : le suivant |
| Montrer un lieu digne d'intérêt | J | partie | Encore : le suivant (la caméra s'y rend ; rien n'est sélectionné) |
| Suivre | F | partie, *maintenir* | Clic droit sur une unité pour la suivre |
| Protéger | G | partie, *maintenir* | Clic droit sur une unité ou un bâtiment pour le protéger |
| Halte | H | partie | Arrête la sélection |
| Patrouiller | R | partie, *maintenir* | Clic droit : patrouiller jusque-là ; avec Maj : un point de plus |
| Aller à la dernière alerte | Origine | partie | La caméra va à la dernière alerte ; encore, à la précédente (jusqu'à quatre) |

Les touches de sélection prennent d'abord ce qui est le plus proche de la caméra ; voir [Touches de sélection](selection.md#selection-keys). Pour les ordres : [Ordres](orders.md).

## Groupes <!-- #control-groups -->

| Action | Touches | Où |
|---|---|---|
| Enregistrer le groupe 1 ... 9 | Ctrl+1 ... Ctrl+9, Ctrl+Pavé num. 1 ... Ctrl+Pavé num. 9 | partie |
| Enregistrer le groupe 0 | Ctrl+0 | partie |
| Sélectionner le groupe 1 ... 9 (deux fois : y aller) | 1 ... 9, Pavé num. 1 ... Pavé num. 9 | partie |
| Sélectionner le groupe 0 (deux fois : y aller) | 0 | partie |

Chaque numéro de groupe est une action à part (20 en tout). Voir [Groupes](selection.md#control-groups).

## Jeu <!-- #game -->

| Action | Touches | Où | Effet |
|---|---|---|---|
| Menu du jeu | Échap | partout | Ouvre le menu du jeu ; met en pause une partie solo |
| Options | F10 | partout | Ouvre les options par-dessus la partie ; Retour mène au menu du jeu. Met en pause une partie solo |
| Discussion | Tab, Entrée | partout | Ouvre la ligne de discussion en multijoueur ([Discussion](../ui/hud/chat.md)) |
| Pause | P | partie | Met en pause ou reprend. Lance aussi une partie [commencée en pause](../ui/frontend/skirmish/settings.md#start-paused). Dans une partie multijoueur, seulement s'il vous reste du [temps de pause](../ui/frontend/multiplayer/host.md#pause-time) |
| Accélérer le jeu | Pavé num. + | partie | Double la vitesse (pas dans une partie multijoueur) |
| Ralentir le jeu | Pavé num. − | partie | Réduit la vitesse de moitié (pas dans une partie multijoueur) |
| Objectifs de la mission | O | partie | Ouvre ou ferme la fenêtre des objectifs, dans les niveaux qui en ont une |
| Contrôle par agent : reprendre la main | Ctrl+Alt+F12 | partout | Reprend les commandes à un agent ; encore : les lui rend ([Contrôle par agent](developer-tools.md#agent-control)) |

## Fenêtres et outils <!-- #windows-and-tools -->

| Action | Touches | Où | Effet |
|---|---|---|---|
| Afficher ou masquer l'interface | F3 | partout | [Masquer l'interface](../ui/hud/index.md#hiding-the-interface) |
| Aide sur ce qui se trouve sous le curseur | F1 | partout | [Utiliser l'aide](../using-help.md) |
| Qu'est-ce que c'est ? (puis cliquer sur quelque chose) | Maj+F1 | partout | [Utiliser l'aide](../using-help.md#whats-this) |
| Statistiques | F6 | partout | [Statistiques](../ui/hud/chronicle.md#statistics) |
| Chronologie | F7 | partout | [Chronologie](../ui/hud/chronicle.md#timeline) |
| Temps de rendu des images | Ctrl+F12 | partout | [Temps de rendu des images](developer-tools.md#frame-timings) |
| Éditeur de cartes | F8 | partie | Ouvre ou ferme l'éditeur de cartes : en solo, dans les niveaux ouverts pour être modifiés seulement |

## Éditeur de cartes (F8) <!-- #map-editor-f8 -->

| Action | Touches | Où |
|---|---|---|
| Annuler | Ctrl+Z | éditeur |
| Rétablir | Ctrl+Y, Ctrl+Maj+Z | éditeur |
| Déplacer les objets sélectionnés | G | éditeur |
| Tourner les objets sélectionnés | R | éditeur |
| Tourner les objets sélectionnés dans l'autre sens | Maj+R | éditeur |

Voir [l'éditeur de cartes](help:ui/editor) pour l'éditeur lui-même.

## Enregistrements <!-- #replays -->

| Action | Touches | Où |
|---|---|---|
| Pause ou lecture | P | enregistrement |
| Afficher le journal | L | enregistrement |
| Plus vite | Pavé num. + | enregistrement |
| Moins vite | Pavé num. − | enregistrement |

Voir [les commandes de lecture](../ui/hud/replay-controls.md).

## Touches de triche (en mode triche seulement) <!-- #cheat-keys-cheat-mode-only -->

| Action | Touches | Où |
|---|---|---|
| Fenêtre du serveur | Ctrl+F1 | partie, triche |
| Débogueur | F2 | partie, triche |
| Panneau d'environnement | F9 | partie, triche |

Elles ne fonctionnent qu'en solo, avec le mode triche activé ; voir [Outils de développement et de triche](developer-tools.md).

## Touches avec Ctrl, Maj ou Alt <!-- #keys-with-ctrl-shift-or-alt -->

- Une action **sur simple pression** exige exactement ses touches de combinaison : avec Maj maintenue, **E** n'est pas « Ordre suivant sous le curseur » et **1** n'est pas « Sélectionner le groupe 1 ».
- Une action **à maintenir** (les touches de la caméra, F, G, R) exige au moins les siennes : vous pouvez donc défiler avec Maj maintenue pour aller plus vite.
- Une touche de combinaison employée seule (Maj gauche pour « Défiler plus vite ») fonctionne quoi que vous mainteniez d'autre.
- Pendant que vous écrivez (la ligne de discussion, un nom), aucune action du clavier ne fonctionne.

## Changer les touches <!-- #changing-the-keys -->

Dans **Options > Commandes > Clavier**, chaque action a deux cases de touche :

1. Cliquez sur une case ; elle attend une touche.
2. Appuyez sur la touche, avec Ctrl, Maj ou Alt si vous le voulez. Une touche de combinaison pressée puis relâchée seule devient elle-même la touche. **Échap** annule.
3. Si une autre action utilise cette touche là où toutes deux fonctionnent, le jeu vous pose d'abord la question.

Chaque action peut revenir à ses touches par défaut ; toutes à la fois aussi. Les touches changées sont gardées avec vos paramètres (sous `keyBindings` dans `wkconfig.json`).

> wkbai : les lettres de l'original sont conservées (les raccourcis clavier de ses données du jeu : V, I, X, B, L, K, M, Z, N, C, T, Y, U, J, ainsi que E, F, G, H, O, P, R, Espace, Origine). wkbai ajoute le reste, permet de changer toutes les touches et donne deux places à chaque action. Le Q de l'original (« ignore distance check ») n'est pas dans wkbai : on ne sait pas ce qu'il faisait.
