---
title: Options
order: 30
translation-of: 67ac7608e9a7
---

# Options <!-- #options -->

Les paramètres de wkbai : les graphismes, les commandes et les touches, l'interface, le son, l'affichage, le jeu en ligne et le contrôle par agent. Dans ces pages, chaque paramètre a sa propre rubrique : ce qu'il fait, ses valeurs possibles, sa valeur par défaut et, pour les graphismes, ce qu'il coûte.

![L'écran des options, Graphismes > Vue et brouillard](shot:options-view)

> wkbai : les autres fenêtres de wkbai (les statistiques, la chronologie, les panneaux de l'éditeur de cartes, le panneau d'environnement et les fenêtres de développement) sont aux couleurs de Warrior Kings : fenêtres brun foncé, barres de titre, onglets et boutons de bronze, coches et curseurs dorés, texte couleur parchemin.

## Ouvrir les options <!-- #opening-the-options -->

- **Depuis le menu principal :** Options.
- **En cours de partie :** Échap, puis Options, ou **F10** à tout moment (la touche [`openOptions`](help:key/openOptions) peut être changée). La partie reste ouverte derrière, et la plupart des changements se voient aussitôt.

## Les onglets <!-- #the-tabs -->

La rangée d'onglets du haut contient les groupes ; Graphismes, Commandes et Son ont une seconde rangée avec leurs pages.

| Onglet | Pages |
|---|---|
| **Graphismes** | [Qualité](graphics/quality.md), [Vue et brouillard](graphics/view-fog.md), [Ciel et météo](graphics/sky-weather.md), [Ombres et lumière](graphics/shadows-light.md), [Eau](graphics/water.md), [Terrain et herbe](graphics/terrain-grass.md), [Modèles](graphics/models.md), [Image](graphics/picture.md), [Anticrénelage](graphics/anti-aliasing.md), [Effets](graphics/effects.md) |
| **Commandes** | [Clavier](controls/keyboard.md), [Souris](controls/mouse.md), [Caméra](controls/camera.md) |
| **Interface** | [Interface](interface.md) |
| **Son** | [Général](sound.md), [Ambiance](ambience.md) |
| **Système** | [Système](system.md) |
| **En ligne** | [En ligne](online.md) |
| **Contrôle par agent** | [Contrôle par agent](agent-control.md) |

Chaque groupe se souvient de la page que vous y aviez ouverte. Certains paramètres ne figurent dans aucun menu ; vous en trouverez la liste dans les [paramètres sans menu](config-file.md).

## Les types de paramètres <!-- #the-kinds-of-setting -->

- **Activé / Désactivé :** un bouton qui allume ou éteint le paramètre.
- **Choix :** un bouton qui affiche le choix actuel ; chaque clic passe au suivant et, après le dernier, on revient au premier.
- **Curseur :** faites glisser le bouton ; la valeur s'affiche à côté.
- **Texte :** un champ à remplir ; tant qu'il est vide, une indication grise s'affiche et la valeur par défaut s'applique.
- **Grisé :** un paramètre sans effet tant que les autres sont réglés ainsi (sa rubrique dit ce qu'il lui faut).
- **(après un redémarrage) :** le paramètre est enregistré avec OK, mais ne prend effet qu'au prochain démarrage de wkbai.
- **Page trop longue :** une barre de défilement apparaît sur le bord droit de la page : faites-la glisser, cliquez sur la piste pour y sauter ou servez-vous de la molette.

## OK et Annuler <!-- #ok-and-cancel -->

- **OK** enregistre tous les changements dans le fichier de paramètres `wkconfig.json` et applique ceux qui en ont besoin, comme les volumes du son, « Étendre la carte » et les paramètres en ligne.
- **Annuler** (ou Échap) remet chaque paramètre dans l'état où il était à l'ouverture des options, touches comprises.

## Par défaut <!-- #default -->

Sur chaque page de Graphismes sauf Qualité, le bouton **Par défaut**, en bas à gauche, remet les paramètres de la page aux valeurs par défaut de wkbai. Ce ne sont pas ceux de votre [qualité graphique](graphics/quality.md) : pour retrouver ces derniers, choisissez à nouveau la qualité. Les autres pages ne changent pas. OK garde le changement ; Annuler l'efface avec le reste.

## Par où commencer avec les graphismes <!-- #where-to-start-with-graphics -->

Voyez [Graphismes](graphics/index.md) : vous y trouverez ce que fait chaque page, les paramètres qui coûtent le plus et ce qu'il faut baisser sur un ordinateur plus lent.

> wkbai : les options de l'original se limitent à une poignée de paramètres sur quelques pages. Celles de wkbai lui sont propres et bien plus nombreuses, dessinées avec les curseurs et les boutons de l'original. Les réglages de l'original qui ont encore un sens (Déplacement direct de la caméra, Un clic sélectionne toutes les unités, Son 3D) y sont aussi.
