---
title: Ordres
order: 40
translation-of: 839cd6ef24e1
---

# Ordres <!-- #orders -->

## Le clic droit <!-- #the-right-click -->

Des unités étant sélectionnées, faites un **clic droit** là où elles doivent agir. Le [curseur](../ui/hud/cursors.md) montre d'avance quel ordre vous allez donner : se déplacer sur un terrain libre, attaquer sur un ennemi, couper du bois sur un arbre, livrer sur votre entrepôt, et ainsi de suite. Toutes les unités sélectionnées qui peuvent exécuter cet ordre le reçoivent ; les autres ne sont pas concernées.

Quand plusieurs ordres conviennent, **E** passe au suivant avant que vous cliquiez ([Plusieurs ordres possibles](../ui/hud/cursors.md#more-than-one-order)).

Les ordres qui n'ont pas besoin de cible se donnent avec les [boutons d'ordre](../ui/hud/command-panel.md).

## Tout de suite, après ou d'abord <!-- #now-after-or-first -->

| Maintenez | L'ordre |
|---|---|
| Rien | Remplace tout ce que faisaient les unités |
| **Maj** | S'ajoute au bout de leur file : un trajet en plusieurs étapes, ou « construire ceci, puis cela » |
| **Ctrl** | Est exécuté d'abord ; ensuite, elles reprennent ce qu'elles faisaient |

Les mêmes touches fonctionnent avec les boutons d'ordre et quand vous placez des bâtiments.

## Un groupe envoyé au même endroit <!-- #a-group-sent-to-one-place -->

Plusieurs unités envoyées vers un même point ne s'y entassent pas : elles se répartissent autour, en cercles espacés de 3 m. Les formations, elles, gardent leur forme (voir [Formations](formations.md)).

## S'orienter avec le bouton droit <!-- #facing-with-a-right-drag -->

![Un tracé au bouton droit : le drapeau à la destination, la ligne blanche qui montre l'orientation](shot:controls-right-drag)

Appuyez sur le bouton droit au-dessus du sol, maintenez-le et faites glisser dans la direction où les unités doivent regarder :

- le drapeau de l'ordre se dresse à cet endroit dès que vous appuyez ;
- au bout de 2,5 m, une courte ligne blanche partant du drapeau montre l'orientation ;
- relâchez : les unités s'y rendent et se tournent de ce côté. Une formation pivote dans cette direction pendant son arrivée.

Sans glisser, elles regardent dans la direction où elles marchaient.

## Drapeaux <!-- #flags -->

Un déplacement vers le sol plante un drapeau là où vont les unités (une bouée sur l'eau). Il reste jusqu'à ce qu'elles soient arrivées ou s'arrêtent. Avec Maj, chaque point du trajet reçoit le sien ; une unité qui repart avec un nouvel ordre simple oublie ses anciens drapeaux.

## Les nouvelles unités d'un bâtiment <!-- #a-buildings-new-units -->

Sélectionnez un bâtiment qui forme des unités et faites un clic droit :

- **sur le sol :** ses nouvelles unités s'y rendent. Son drapeau de ralliement montre l'endroit tant que le bâtiment est sélectionné ;
- **sur une cible** (un arbre, une mine, un ennemi) : ses nouvelles unités vont s'en occuper.

L'image de l'ordre s'affiche dans le coin inférieur gauche de l'écran tant que le bâtiment est sélectionné.

## Patrouiller <!-- #patrol -->

Maintenez **R** et faites un clic droit : les unités sélectionnées font l'aller et retour entre l'endroit où se trouve chacune d'elles et ce point, jusqu'à ce qu'elles reçoivent un autre ordre. **Maj + R** + clic droit ajoute un point à la patrouille en cours. Le curseur montre un signe de patrouille (ou d'étape) tant que R est maintenu.

Les patrouilles sont faites pour les unités et les formations, pas pour les bâtiments. Une sauvegarde oublie les points de patrouille : après le chargement, les unités terminent simplement leur trajet en cours.

## Suivre et protéger <!-- #follow-and-guard -->

- **Maintenez F** et faites un clic droit sur une unité : la sélection la suit.
- **Maintenez G** et faites un clic droit sur une unité ou un bâtiment : la sélection le protège.

Ce sont les ordres Suivre et Garder des données du jeu, donnés là où la cible les permet.

## Halte <!-- #halt -->

**H** arrête aussitôt la sélection, comme son bouton Halte. Une formation arrêtée ainsi se reforme là où elle se trouve.

## Détruire ce qui est à vous <!-- #destroying-your-own -->

**Suppr** détruit tout ce qui est sélectionné, aussitôt et sans poser de question. Servez-vous-en pour retirer des fondations mal placées, et avec prudence.

> wkbai : chaque unité joue sa propre réponse à un ordre d'attaque ou à un autre ordre ; un grand groupe peut donc répondre en chœur.
