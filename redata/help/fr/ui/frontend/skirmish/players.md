---
title: Onglet « Joueurs »
order: 10
translation-of: 9d20ad93f9a0
---

# Onglet « Joueurs » <!-- #players-tab -->

Qui joue à chaque position de départ de la carte : vous, un général IA ou personne. Chaque position a aussi une couleur et une équipe.

![L'onglet « Joueurs » avec trois généraux IA](shot:frontend-skirmish-players)

## Positions de départ <!-- #start-positions -->

La liste en haut à gauche a une ligne par position de départ de la carte, numérotée comme sur la carte :

- **Votre position** affiche votre nom (ou « Joueur humain ») en orange.
- **La position d'un général IA** affiche le nom du général, ou « Général IA aléatoire » si le jeu le tire au sort au départ. L'[IA Lua ou les ministères](#ai) choisis suivent entre crochets.
- **Une position vide** affiche « &lt;Place pour général IA&gt; » en gris : personne n'y joue, et les bâtiments et unités de ce départ sont retirés au début de la partie.
- **En mode Valhalla,** la ligne de chaque humain indique aussi les points de l'armée qu'il a enrôlée.

Cliquez sur une ligne pour sélectionner cette position ; les boutons du dessous et la liste des généraux agissent sur elle. Une nouvelle carte vous place à la première position et met des généraux IA aléatoires à toutes les autres.

## Couleur <!-- #colour -->

Le carré de couleur de chaque ligne est celui du joueur. Un clic dessus passe à la suivante des huit couleurs. Chaque joueur doit avoir sa propre couleur, sinon Commencer reste grisé.

## Équipe <!-- #team -->

Le nombre de chaque ligne est l'équipe du joueur : les clics font défiler 1, 2, 3, 4 et « - » (aucune équipe). Les joueurs d'une même équipe sont alliés, et ennemis de tous les autres. Si aucune équipe n'est choisie, ce sont les alliances propres à la carte qui valent. Un joueur sans équipe combat seul.

## Joueur humain <!-- #human-player -->

Fait de la position sélectionnée la vôtre. Vous ne pouvez en tenir qu'une : celle que vous aviez devient vide.

## Exclure le général IA <!-- #kick-ai-general -->

Vide la position du général IA sélectionné.

## Ajouter un général IA <!-- #add-ai-general -->

Place un général IA aléatoire à la position sélectionnée, si elle est vide ou si c'est la vôtre.

## Rangs <!-- #tiers -->

Les trois barres au-dessus de la liste des généraux choisissent le rang des généraux IA à montrer : **Conscrit** (le plus facile), **Vétéran** ou **Élite** (le plus difficile).

## Généraux IA <!-- #ai-generals -->

Les généraux du rang choisi, par nom, avec **Général IA aléatoire** en tête. Un clic place ce général à la position sélectionnée (qui devient une position d'IA si elle n'en était pas une). La ligne du général déjà choisi pour cette position est mise en évidence. Vos propres généraux, créés dans l'[Éditeur de généraux IA](../general-editor.md), figurent eux aussi à leur rang.

## IA <!-- #ai -->

Quand une position d'IA est sélectionnée, le bouton **IA**, sous la liste des généraux, montre quelle IA la joue. Un clic passe à la suivante :

- **Kingmaker (par défaut) :** le général joue avec les seuls scripts d'IA du jeu.
- **Ministères :** l'[IA des ministères](../../../mechanics/ai-opponents.md#the-ministry-ai) : le général agit comme un gouvernement composé de ministères, en plus des scripts.
- **Lua *nom*** (wkbai est livré avec **Advanced** ; des mods peuvent en ajouter) : les scripts Kingmaker développent toujours l'économie et décident quels soldats former, mais le script décide où et quand l'armée attaque, se défend et se replie.
- **Lua *nom* + ministères :** l'IA Lua avec les ministères sous ses ordres, qu'elle consulte et dirige.

Chaque position d'IA a son propre choix : un général peut donc jouer avec les ministères et un autre sans. La liste des joueurs l'indique après le nom : « [Ministries] », « [Advanced] » ou « [Advanced+Min] ». Une IA Lua exige que l'[IA agressive](settings.md#aggressive-ai) soit activée.

## Portrait et histoire <!-- #portrait-and-story -->

Le grand panneau montre le portrait, le nom et l'histoire du général sous la souris dans la liste, ou du général à la position sélectionnée. Quand votre propre position est sélectionnée, il montre votre portrait (voir Choisir un portrait).

## La carte <!-- #the-map -->

La carte choisie, en bas à droite du panneau, avec à chaque position de départ un drapeau de la couleur du joueur, surmonté de son numéro. Les positions vides ont un drapeau pâli.

## Renommer <!-- #rename -->

Donne à la position sélectionnée (la vôtre ou celle d'un général IA) un nom pour cette partie. Une boîte s'ouvre : saisissez le nom, puis **OK** ou Entrée ; **Annuler** ou Échap garde l'ancien. Un nom vide rétablit celui de la position.

## Choisir un portrait <!-- #select-portrait -->

Quand votre propre position est sélectionnée : fait défiler les portraits qui peuvent être le vôtre. Il ne se voit que dans ce salon, pas dans la partie.

> wkbai : le salon de l'original a les mêmes positions, couleurs, équipes et rangs, ainsi que Renommer et Choisir un portrait. La carte avec les drapeaux de départ et l'IA Lua sont propres à wkbai.
