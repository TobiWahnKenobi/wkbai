---
title: Créer une carte d'escarmouche
order: 5
translation-of: 90d8be1924fd
---

# Créer une carte d'escarmouche <!-- #make-a-skirmish-map -->

Ce guide vous mène d'une carte vide à une carte que vous pouvez jouer contre des généraux IA en escarmouche. Enregistrez souvent : **Enregistrer la carte** ne modifie jamais la carte dont vous êtes parti.

## 1. Choisir une carte de départ <!-- #1-choose-a-map-to-start-from -->

L'éditeur ne peut ni ajouter ni supprimer de joueurs : votre carte a donc ceux de la carte dont vous partez. Choisissez-en une qui a le nombre de joueurs voulu.

1. Dans le menu principal, cliquez sur **Éditeurs**, puis sur **Éditeur de cartes**.
2. Choisissez une carte. Le nombre entre parenthèses est son nombre de joueurs : « 4 Peaks (2) » en a deux.
3. Cliquez sur **Modifier**. La carte s'ouvre en pause, avec la fenêtre **Éditeur de cartes (F8)** à gauche.

## 2. Nommer votre carte <!-- #2-name-your-map -->

En bas de la fenêtre, tapez un nom dans **Nom de la carte**. Commencez-le par le nombre de joueurs et le mot « Player », par exemple **2 Player Green Vale**. En escarmouche, la carte a alors deux positions de départ ([pourquoi](saving.md#name-it-for-skirmish)).

## 3. Dégager le terrain <!-- #3-clear-the-land -->

Vous pouvez bâtir sur la carte telle qu'elle est, ou partir d'un sol vide :

- **Même taille :** cliquez sur **Nouvelle carte vierge…**, puis sur **Vider la carte**. Le sol devient plat et nu, et tous les objets disparaissent, sauf les joueurs.
- **Autre taille :** cliquez sur **Nouvelle carte d'une autre taille…**, réglez **Largeur** et **Hauteur** en cases (128 cases font 640 m), puis cliquez sur **Créer**. La nouvelle carte s'ouvre dans l'éditeur.

Les caméras de départ des joueurs, là où leur vue commence, ne bougent pas. Avant de vider la carte, notez où se trouve la ville de chaque joueur, pour bâtir les nouvelles villes aux mêmes endroits (voir [l'étape 7](#7-set-up-the-start-positions)).

## 4. Modeler le relief <!-- #4-shape-the-land -->

Cliquez sur **Terrain**.

1. Choisissez **Élever**, réglez **Rayon (m)** sur environ 40 et **Intensité** sur environ 20.
2. Maintenez le bouton gauche et déplacez la souris sur le sol pour former des collines. Relâchez et recommencez : chaque trait est une étape que vous pouvez annuler (**Ctrl+Z**).
3. Servez-vous d'**Abaisser** pour les vallées et les creux que rempliront les lacs.
4. Servez-vous de **Lisser** pour arrondir les collines, et d'**Aplanir** pour obtenir un sol plat là où se dresseront les villes. Aplanir conserve la hauteur du début du trait.

Laissez chaque zone de départ vaste et plane : une ville a besoin de place. Gardez des pentes douces là où les armées doivent passer. Voir [Terrain](terrain.md).

## 5. Ajouter de l'eau <!-- #5-add-water -->

Cliquez sur **Eau**, puis sur **Ajouter un lac**.

1. Réglez **Profondeur (m)** : 2 ou 3 m donnent un étang, davantage un lac profond.
2. Cliquez au fond d'un creux. L'eau le remplit jusqu'à cette hauteur au-dessus du sol à cet endroit.
3. Trop d'eau ? **Ctrl+Z**, puis cliquez plus haut ou avec moins de profondeur. Sur un sol plat, même 1 m d'eau s'étend loin.
4. **Supprimer un lac** et un clic sur l'eau font disparaître un lac.

Pour les rivières avec du courant, les vagues de la mer et les cascades, voir [Eau](water.md).

## 6. Peindre le sol <!-- #6-paint-the-ground -->

Cliquez sur **Textures**.

1. Choisissez un **Groupe** (par exemple un groupe d'herbe) et une texture dans la liste.
2. Cochez **Rotation aléatoire**, pour que les cases ne forment pas de motif répétitif.
3. Maintenez le bouton gauche et peignez. **Rayon (m)** règle la taille du pinceau.
4. Peignez de la roche ou de la montagne sur les pentes raides, du sable sur les rivages, et un groupe de transition (deux noms reliés par « - ») le long de chaque limite.

Les unités terrestres ne passent pas sur un sol de montagne ou d'eau : servez-vous-en pour créer des barrières et des cols. Voir [Textures](textures.md).

## 7. Préparer les positions de départ <!-- #7-set-up-the-start-positions -->

Une position de départ est un joueur du type **Human Player** (joueur humain) avec une ville pour commencer. Il faut à chacun au moins un manoir et quelques paysans.

1. Cliquez sur **Objets**, puis sur **Placer**.
2. **Classe :** Bâtiments. **Joueur :** le premier joueur (« 1027 Human Player », les numéros varient). **Filtre :** tapez « manor ». Cliquez sur **Manor** (manoir) dans la liste.
3. Cliquez sur le sol, là où doit se trouver la ville de ce joueur.
4. **Classe :** Personnages, **Filtre :** « peasant », cliquez sur **Peasant** (paysan), puis plusieurs fois à côté du manoir : un paysan par clic.
5. Recommencez pour chaque « Human Player », avec les mêmes bâtiments et les mêmes unités, pour que le départ soit équitable.

**Les caméras de départ :** l'éditeur ne peut pas déplacer la caméra de départ d'un joueur, c'est-à-dire l'endroit où sa vue commence. Elle reste là où l'avait la carte dont vous êtes parti (sur une nouvelle carte d'une autre taille, elle est ramenée à l'intérieur si elle était en dehors). Bâtissez donc la ville de chaque joueur là où elle se trouvait sur la carte de départ. Pour vérifier, utilisez **Enregistrer et jouer** : votre vue commence à la caméra du premier joueur.

Pour déplacer un bâtiment ou une unité que vous avez placé, choisissez **Sélectionner, déplacer, tourner**, cliquez dessus, appuyez sur **G**, déplacez la souris et cliquez. Vous ne pouvez sélectionner que ce qui appartient à votre propre joueur, sauf si vous activez le **Mode développeur** ([Objets](objects.md#select-move-turn)).

## 8. Ajouter des arbres, de la pierre et de l'or <!-- #8-add-trees-stone-and-gold -->

Toujours dans **Objets** et **Placer** :

1. **Classe :** Gisements (arbres…).
2. **Filtre :** « tree » pour les arbres, « stone » pour les gisements de pierre, « gold » pour l'or.
3. Cliquez sur le sol pour chacun. Un bois, c'est beaucoup d'arbres serrés les uns contre les autres.
4. Donnez la même chose à chaque départ : un bois tout près, de la pierre et de l'or à quelques pas.

Comme propriétaire (**Joueur**), prenez celui qu'avaient les arbres de la carte dont vous êtes parti ([Objets](objects.md#player)).

Attention : en escarmouche, le réglage **Ressources aléatoires** (Moyen si vous n'y touchez pas) remplace les gisements de pierre et d'or de la carte par de nouveaux. Mettez-le sur Désactivé pour jouer avec les vôtres ([onglet Paramètres](../frontend/skirmish/settings.md#randomise-resource)).

## 9. Régler les joueurs <!-- #9-set-the-players -->

Cliquez sur **Joueurs**. Pour chacun, réglez ses réserves de départ (**Nourriture**, **Bois**, **Or** et **Pierre**) et s'il est **Allié**, **Neutre** ou **Ennemi** envers chaque autre joueur. En escarmouche, les paramètres et les équipes du salon prennent le relais ; les valeurs par défaut conviennent donc à la plupart des cartes. Voir [Joueurs](players.md).

## 10. Vérifier et enregistrer <!-- #10-check-and-save -->

1. Cliquez sur **Vérifier**. Corrigez ce qui est signalé en orange : un joueur sans unités ni bâtiments, ou un départ inaccessible par voie de terre. « Aucun problème trouvé » signifie que tout va bien.
2. Cliquez sur **Enregistrer la carte**. Le message indique « Maps\2 Player Green Vale.wkbai enregistré (dans Escarmouche) ».
3. Cliquez sur **Enregistrer et jouer** pour l'essayer aussitôt.

## 11. La jouer en escarmouche <!-- #11-play-it-in-skirmish -->

1. Quittez la partie et revenez au menu principal.
2. Cliquez sur **Escarmouche**. Si le filtre des joueurs est sur **Toutes**, votre carte se trouve à la fin de la liste sous le nom « 2 Player Green Vale ».
3. Choisissez-la, réglez les joueurs et les paramètres, puis cliquez sur **Commencer**.

Pour la modifier de nouveau : menu principal, **Éditeurs**, **Éditeur de cartes**, votre carte, **Modifier**. Enregistrez-la sous le même nom pour la mettre à jour.

## 12. La partager <!-- #12-share-it -->

- **Avec des joueurs de wkbai :** envoyez-leur le dossier de votre carte, `2 Player Green Vale.wkbai` ([partager une carte](saving.md#sharing-a-map)).
- **Avec des joueurs du jeu d'origine :** utilisez [Exporter pour l'original](saving.md#export-for-the-original).
