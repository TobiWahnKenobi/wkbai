---
title: Menus
order: 20
translation-of: 1fc7ffee463d
---

# Menus <!-- #menus -->

Les menus, c'est tout ce que vous voyez avant le début d'une partie et quand vous appuyez sur Échap pendant le jeu. Ils reprennent les images, les polices et les sons du jeu d'origine, dans une disposition adaptée aux écrans larges d'aujourd'hui.

![Le menu principal sur le coucher de soleil qui défile](shot:frontend-main)

## Les écrans <!-- #the-screens -->

| Écran | À quoi il sert | Page |
|---|---|---|
| Menu principal | Le point de départ de tout | [Menu principal](main.md) |
| Charger une partie | Les sauvegardes et les parties enregistrées | [Charger une partie](load.md) |
| Campagne | Vos campagnes Kingmaker | [Campagne](campaign.md) |
| Carte de la campagne | Les provinces d'une campagne | [Carte de la campagne](campaign-map.md) |
| Escarmouche | Une partie contre des généraux IA sur n'importe quelle carte | [Salon d'escarmouche](skirmish/index.md) |
| Multijoueur | Héberger, rejoindre ou chercher des parties en réseau | [Multijoueur](multiplayer/index.md) |
| Didacticiel | Le didacticiel interactif et quatre leçons | [Didacticiels](tutorial.md) |
| Options | Graphismes, commandes, son et plus encore | [Options](../../options/index.md) |
| Mods | Activer et désactiver les mods, choisir leur ordre | [Mods](mods.md) |
| Éditeur de cartes | Ouvrir une carte pour la modifier | [Éditeur de cartes](map-editor.md) |
| Éditeur de généraux IA | Créer vos propres généraux IA | [Éditeur de généraux IA](general-editor.md) |
| Crédits | Les personnes derrière le jeu et wkbai | [Crédits](credits.md) |
| Menu en jeu | Mettre en pause, sauvegarder, charger, recommencer, quitter | [Menu en jeu](ingame-menu.md) |
| Sauvegarder sous | Donner un nom à une sauvegarde pendant la partie | [Sauvegarder sous](save.md) |

## Comment fonctionnent les menus <!-- #how-the-menus-work -->

- **Boutons :** un clic sur un bouton éclairé agit. Un bouton grisé ne peut pas encore servir ; sa page dit ce qu'il attend (qu'une carte soit choisie, qu'un nom soit saisi, etc.).
- **Listes :** un clic sélectionne une ligne, un double clic équivaut au bouton principal de l'écran (Charger, Modifier, Rejoindre). La molette fait défiler. Une liste trop longue pour tenir à l'écran a une barre de défilement à droite : faites-la glisser, ou cliquez au-dessus ou au-dessous du curseur.
- **Champs de texte :** cliquez dans un champ pour y écrire ; la barre clignotante montre celui qui reçoit votre saisie. Retour arrière efface, Entrée valide quand l'écran a un bouton de validation. Les caractères interdits dans un nom de fichier (`\ / : * ? " < > |`) sont ignorés dans les champs de nom.
- **Onglets :** la rangée d'onglets en haut d'un écran passe d'une page à l'autre. Un onglet grisé n'est pas encore disponible.
- **Échap** revient à l'écran précédent (dans le menu principal, il ne fait rien). Dans les options, Échap équivaut à Annuler.
- **Taille :** les menus sont dessinés pour une fenêtre de 1920 x 1080 et s'adaptent à la hauteur de la fenêtre ; ils ont donc le même aspect à toutes les résolutions. Les fenêtres larges montrent davantage du décor sur les côtés.

## Questions et messages <!-- #questions-and-messages -->

- **Questions :** avant une action irréversible (quitter, supprimer, écraser, recommencer), une boîte au cadre doré demande **Oui** ou **Non**. Échap équivaut à Non. Fermer la fenêtre pose la question de la même façon : dans le menu principal avec la question de « Quitter », pendant une partie en ouvrant le [menu en jeu](ingame-menu.md#exit-to-windows).
- **Messages :** une courte note comme « Partie sauvegardée » apparaît quelques secondes vers le bas de l'écran, puis disparaît d'elle-même.

## Le décor et la musique <!-- #the-background-and-music -->

- Le ciel du couchant et la carte derrière l'armée défilent lentement ; la carte de la campagne montre la mer à la place.
- Quand aucune musique ne joue dans les menus, l'un des quatre thèmes de l'original démarre, choisi au hasard. L'interrupteur et le volume de la musique, dans [Son](../../options/sound.md), valent aussi ici.
- Avant le premier menu, la vidéo d'introduction de l'original est jouée si elle se trouve dans le dossier du jeu. Échap, Espace, Entrée ou un clic la passe.

> wkbai : le jeu d'origine n'a ni écran Mods, ni éditeur de cartes, ni écran Enregistrements, ni onglet « Saisons et météo » ; ils sont propres à wkbai. L'écran Options l'est aussi, avec bien plus de réglages que celui de l'original.

## Pour les auteurs de mods <!-- #for-modders -->

Un mod peut ajouter ses propres écrans et des entrées au menu principal : les scripts du dossier `Lua\FrontEnd` d'un mod s'exécutent après les menus du jeu et y accèdent par la table `UI` (`UI.Screens`, `UI.push`, `MainMenuItems`).
