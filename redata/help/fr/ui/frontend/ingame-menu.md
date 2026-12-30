---
title: Menu en jeu
order: 120
translation-of: cc437b3f359b
---

# Menu en jeu <!-- #in-game-menu -->

Appuyez sur **Échap** pendant une partie (la touche est [`openMenu`](help:key/openMenu) et peut être changée). Une colonne de boutons au cadre doré s'ouvre sur le champ de bataille assombri. Appuyez de nouveau sur Échap, ou cliquez sur Reprendre la partie, pour la fermer.

![Le menu en jeu par-dessus une partie en cours](shot:frontend-ingame)

## Partie en pause <!-- #game-paused -->

En solo, la partie s'arrête tant que le menu est ouvert, et le menu l'indique en haut. En multijoueur, la partie continue pour tout le monde.

## Reprendre la partie <!-- #return-to-game -->

Ferme le menu et revient à la partie.

## Sauvegarder <!-- #save-game -->

Sauvegarde la partie. La première fois, le jeu demande un nom ([Sauvegarder sous](save.md)) ; ensuite, il sauvegarde aussitôt sous le même nom. Grisé quand vous ne pouvez pas sauvegarder : si vous êtes l'invité d'un autre joueur.

## Sauvegarder sous <!-- #save-game-as -->

Sauvegarde sous un nouveau nom, voir [Sauvegarder sous](save.md).

## Charger une partie <!-- #load-game -->

Ouvre [Charger une partie](load.md) pour charger une sauvegarde ou un enregistrement à la place.

## Recommencer le niveau <!-- #restart-level -->

Demande confirmation, puis relance la même carte depuis le début, avec la même configuration.

## Options <!-- #options -->

Ouvre les [options](../../options/index.md). La plupart des réglages prennent effet dès que vous cliquez sur OK, la partie restant ouverte derrière.

## Retour au menu principal <!-- #exit-to-main-menu -->

Demande confirmation, puis met fin à la partie et revient au [menu principal](main.md). Dans une province de campagne, partir ainsi ne la conquiert pas.

## Quitter vers Windows <!-- #exit-to-windows -->

Demande confirmation, puis ferme wkbai.

Fermer la fenêtre de wkbai pendant une partie (par son bouton de fermeture, Alt+F4 ou la commande Fermer de la barre des tâches) ouvre ce menu avec la même question, comme le ferait Échap (une partie solo se met en pause) : **Oui** quitte, **Non** (ou Échap) ferme le menu et la partie continue.

## Conseils <!-- #tips -->

- Échap ferme d'abord ce qui est ouvert en dernier : une question, puis un écran ouvert depuis ce menu, puis le menu lui-même.
- Les fenêtres de présentation et d'objectifs d'un niveau restent sous le menu tant qu'il est ouvert et ne réagissent pas aux clics avant sa fermeture ; voir [l'écran de jeu](help:ui/hud).

> wkbai : le menu a les entrées et l'aspect de l'original. Recommencer le niveau, Retour au menu principal et Quitter vers Windows demandent confirmation avant d'agir, comme dans l'original.
