---
title: L'éditeur de cartes
order: 30
translation-of: fb45b8d2c5ac
---

# L'éditeur de cartes <!-- #the-map-editor -->

L'éditeur de cartes de wkbai modifie une carte pendant qu'elle est ouverte dans le jeu : ses collines et ses vallées, son sol, son eau, ses objets et ses joueurs. Vous enregistrez le résultat comme une nouvelle carte à vous, que vous pouvez ensuite jouer en escarmouche.

![La fenêtre de l'éditeur à côté de la carte, en mode Terrain](shot:editor-terrain)

- **Vous débutez ?** [Créer une carte d'escarmouche](make-a-map.md) vous guide du début à la fin.
- **Chaque mode :** [Terrain](terrain.md), [Textures](textures.md), [Eau](water.md), [Objets](objects.md), [Joueurs](players.md), [Zones](zones.md), [Scripts](scripts.md) et [Régions](regions.md).
- **Garder votre travail :** [enregistrer, tester et partager](saving.md), et [le format de carte de wkbai](map-format.md) pour les créateurs de cartes.

## L'ouvrir et le fermer <!-- #opening-and-closing-it -->

1. Dans le menu principal, cliquez sur **Éditeurs**, puis sur **Éditeur de cartes**.
2. Choisissez une carte dans la [liste des cartes](../frontend/map-editor.md) et cliquez sur **Modifier** (ou double-cliquez sur la carte).

La carte s'ouvre en pause, avec la fenêtre de l'éditeur à gauche. Vos modifications s'appliquent directement à la partie ouverte ; rien n'est écrit sur le disque tant que vous n'[enregistrez](saving.md#save-map) pas.

- **F8** ([`mapEditor`](help:key/mapEditor)) masque la fenêtre de l'éditeur et l'affiche de nouveau. La croix de sa barre de titre la masque aussi.
- F8 ne marche que sur une carte ouverte de cette façon, en solo. Dans une partie normale, une escarmouche, une partie multijoueur ou un enregistrement, elle ne fait rien.
- Pour quitter, passez par le menu du jeu (Échap), comme dans toute partie. Tout ce que vous n'avez pas enregistré est perdu.

Tant que l'éditeur est actif :

- **Pas de brouillard de guerre :** vous voyez toute la carte.
- **Pas d'« Étendre la carte » :** le pays au-delà du bord n'est pas dessiné, pour que vous voyiez où la carte s'arrête vraiment.
- **Les outils de développement marchent :** la [fenêtre du serveur (Ctrl+F1), le débogueur (F2) et le panneau d'environnement (F9)](../../controls/developer-tools.md), comme avec le mode triche.

## La fenêtre de l'éditeur de cartes <!-- #the-map-editor-window -->

La fenêtre s'appelle **Éditeur de cartes (F8)**. Vous pouvez la déplacer et changer sa taille. De haut en bas :

1. **Les modes :** une rangée de boutons pour choisir ce que vous modifiez (voir plus bas).
2. **Le panneau du mode :** ses outils et ses réglages. Chaque mode a sa propre page.
3. **La partie commune :** [le soleil et la latitude](latitude.md), [le climat](climate.md), [les marées](tides.md), le nom de la carte, annuler et rétablir, l'enregistrement et les boutons qui concernent toute la carte. Voir [Nom de la carte](#map-name), [Annuler et rétablir](#undo-and-redo) et [l'enregistrement](saving.md).
4. **Les messages :** ce qu'a fait la dernière action, et les résultats de **Vérifier** (voir plus bas).

## Les modes <!-- #the-modes -->

| Mode | Ce que vous modifiez | Page |
|---|---|---|
| **Terrain** | Le relief : élever, abaisser, lisser et aplanir le sol | [Terrain](terrain.md) |
| **Textures** | Les images du sol, case par case (herbe, roche, sable, neige…) | [Textures](textures.md) |
| **Eau** | Les lacs et les mers, l'aspect de l'eau et son écoulement | [Eau](water.md) |
| **Objets** | Bâtiments, unités, arbres, gisements, décors et repères : placer, déplacer, tourner, supprimer, modifier | [Objets](objects.md) |
| **Joueurs** | Les ressources de départ et la diplomatie de chaque joueur | [Joueurs](players.md) |
| **Zones** | Des groupes de cases que les scripts d'une mission peuvent interroger | [Zones](zones.md) |
| **Scripts** | Le fichier de données du jeu du niveau et ses alias | [Scripts](scripts.md) |
| **Régions** | Les lieux nommés qu'utilise la chronologie (F7) | [Régions](regions.md) |

## Souris et touches <!-- #mouse-and-keys -->

La caméra se déplace comme en jeu : voir [la caméra](../../controls/camera.md).

| Quoi | Comment | Où |
|---|---|---|
| Se servir d'un pinceau (relief, textures, surface de l'eau, zones, régions) | Maintenir le bouton gauche sur le sol et déplacer la souris | Terrain, Textures, Eau (Surface), Zones, Régions |
| Placer un lac, un objet, un point de cours d'eau, l'extrémité d'une cascade | Clic gauche sur le sol | Eau, Objets |
| Retirer le dernier point d'un cours d'eau ; supprimer la cascade la plus proche | Clic droit | Eau |
| Sélectionner | Cliquer ou tracer un cadre, comme en jeu | Objets (Sélectionner, déplacer, tourner), Scripts |
| Déplacer la sélection | **G**, puis clic gauche pour la poser, clic droit pour la remettre en place | Objets |
| Tourner la sélection de 15° | **R** ; **Maj+R** la tourne dans l'autre sens | Objets |
| Supprimer la sélection | **Suppr** | Tous les modes |
| Annuler | **Ctrl+Z** | Tous les modes |
| Rétablir | **Ctrl+Y** ou **Ctrl+Maj+Z** | Tous les modes |
| Afficher ou masquer l'éditeur | **F8** | Tous les modes |

Tant que la souris est sur la fenêtre de l'éditeur, les clics et les pinceaux n'atteignent pas la carte. Les touches n'agissent pas pendant que vous tapez dans un champ de texte. Vous pouvez changer ces touches : voir [la liste des touches](../../controls/keys.md#map-editor-f8) et [changer les touches](../../controls/keys.md#changing-the-keys).

## Nom de la carte <!-- #map-name -->

**Nom de la carte** est le nom sous lequel votre carte est enregistrée (« My map » au départ). C'est aussi celui qu'elle porte dans la liste de l'[éditeur de cartes](../frontend/map-editor.md) et en escarmouche.

- Un nom ne peut pas contenir `\ / : * ? " < > |`.
- Un nom de la forme **« 4 Player Green Vale »** donne à votre carte quatre positions de départ dans le salon. Voir [Un nom pour l'escarmouche](saving.md#name-it-for-skirmish).

## Annuler et rétablir <!-- #undo-and-redo -->

**Annuler (Ctrl+Z)** défait votre dernière modification, **Rétablir (Ctrl+Y)** la refait. À côté, « 3 / 1 étapes » compte les étapes que vous pouvez annuler et rétablir.

- **Conservées :** les 30 dernières étapes dans chaque sens. Une nouvelle modification après une annulation efface les étapes à rétablir.
- **Ce qui forme une étape :** un coup de pinceau (du moment où vous appuyez sur le bouton à celui où vous le relâchez), un lac ajouté ou supprimé, des objets placés, supprimés, déplacés ou tournés, une modification du nom, du propriétaire ou des propriétés d'un objet, d'un alias, du tracé des eaux ou d'une région.
- **Ce qui ne s'annule pas :** les ressources et la diplomatie du mode Joueurs, et les modifications de zones. [Nouvelle carte vierge](saving.md#new-blank-map) et [Nouvelle carte d'une autre taille](saving.md#new-map-of-another-size) effacent toutes les étapes.
- **Un objet supprimé puis ramené par une annulation** retrouve son type, son propriétaire, sa place et son orientation, mais pas ses propriétés ni ses ordres.

## Messages <!-- #messages -->

Sous les boutons, l'éditeur dit ce qu'a fait la dernière action : « Lac ajouté », « Placé : Manor », « My map.lvl enregistré (dans Escarmouche) », ou ce qui n'a pas marché (« Nom non valide », « Sélectionnez d'abord des objets »). Les résultats de **Vérifier** sont énumérés au-dessus, en orange. Voir [Vérifier](saving.md#check).

## Limites <!-- #limits -->

- **Solo uniquement,** sur une carte ouverte depuis la liste de l'éditeur de cartes.
- **Joueurs :** vous ne pouvez ni ajouter ni supprimer de joueurs. Une carte garde ceux de la carte dont vous êtes parti. Choisissez-en une qui a le nombre de joueurs voulu.
- **Caméras de départ :** vous ne pouvez pas déplacer la caméra de départ d'un joueur (l'endroit où sa vue commence). Voir [les positions de départ](make-a-map.md#7-set-up-the-start-positions).
- **Taille :** de 16 à 1024 cases par côté, chaque case mesurant 5 m ([Nouvelle carte d'une autre taille](saving.md#new-map-of-another-size)).
- **Lacs :** 1024 au plus ; le jeu d'origine voit les 63 premiers.
- **Hauteurs :** 256 paliers entiers ; des hauteurs plus fines dans wkbai seulement ([Hauteurs fines](terrain.md#fine-heights)).
- **Absents de l'éditeur :** les ordres des unités et les déclencheurs d'une mission. Les déclencheurs s'écrivent dans le fichier de données du jeu du niveau ([Scripts](scripts.md)).

> wkbai : le jeu d'origine n'a pas d'éditeur de cartes intégré. Les cartes de l'éditeur de wkbai sont écrites dans les formats de fichiers de l'original, et [Exporter pour l'original](saving.md#export-for-the-original) les emballe pour que l'original puisse les charger.
