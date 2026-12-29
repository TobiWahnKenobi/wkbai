---
title: Panneau de sélection
order: 30
translation-of: 23a471581f1c
---

# Panneau de sélection <!-- #selection-panel -->

![Le panneau de sélection, un lancier sélectionné](shot:hud-selection-panel-soldier)

Le panneau rond dans le coin inférieur gauche montre la **première** unité ou le **premier** bâtiment de la sélection. Si vous sélectionnez une de vos formations, sa fenêtre contient le [cadran de formation](command-panel.md#formation-buttons) avec ses quatre dispositions, comme dans le jeu d'origine ; seule la ligne de la formation [au-dessus du panneau](#over-the-panel) l'accompagne. Dans un enregistrement, où le cadran ne reçoit pas d'ordres, et pour la formation d'un autre joueur, une formation d'un seul type montre un de ses membres (son image, ses points de vie et ses valeurs), et une formation de plusieurs types une figure de chacun, côte à côte et se chevauchant, chacune tournant sur elle-même. Si rien n'est sélectionné, le panneau montre **ce qui se trouve sous la souris**, à vous ou à l'ennemi : il suffit de pointer un soldat ennemi pour le jauger.

Les [boutons d'ordres](command-panel.md#knuckle-buttons) de la sélection occupent le pourtour du panneau.

## Le portrait <!-- #the-portrait -->

La fenêtre du panneau montre l'unité ou le bâtiment sous forme d'un petit modèle 3D qui tourne lentement (un tour toutes les 12 secondes), au milieu de la rosace de verre. Un soldat est centré sur son corps, pour qu'une longue lance ou une bannière ne le décale pas. La fenêtre elle-même est dessinée comme un vitrail.

> wkbai : le portrait et le vitrail demandent les graphismes améliorés ; avec le rendu de base, la fenêtre ne montre que le dessin du panneau.

## Points de vie <!-- #hit-points -->

Sous le cœur : **points de vie actuels / maximum**, par exemple « 45/60 ». Pour un bâtiment, c'est sa solidité, qui baisse à mesure qu'il subit des dégâts et qu'il brûle.

## Nom, âge et ennemis tués <!-- #name-age-and-kills -->

wkbai donne un nom aux soldats dont il tient l'histoire :

- **le nom** sous l'image de l'unité dans la fenêtre, avec une ombre pour qu'il reste lisible sur le vitrail. Le nom d'un **héros** est en or, avec en dessous « à l'origine : … » et son nom de naissance ;
- sous les points de vie, **son âge et le nombre d'ennemis tués** : « Âge : 4:12, 7 ennemis tués +2 ». L'âge est en minutes de jeu, en jours quand le jour et la nuit sont activés, ou en années (à partir de 25) avec les saisons. « +2 » est le nombre de bâtiments que l'unité a détruits.

L'âge est toujours l'âge complet de l'unité : une sauvegarde le conserve. Une unité d'une sauvegarde faite avant que wkbai ne tienne ces histoires est réputée née au début de la partie.

Les paysans n'ont pas d'histoire. Voir [Histoire des unités et héros](help:mechanic/unit-history).

## Expérience <!-- #experience -->

L'expérience d'un soldat remplit un **arc de 16 segments lumineux** sur la droite de la fenêtre. Chaque segment vaut un seizième de l'expérience maximale qu'il peut acquérir.

## Les lignes de valeurs <!-- #the-stat-rows -->

Les lignes de gauche, chacune avec une icône et un nombre, dépendent de ce qui est affiché :

| Affiché | Lignes |
|---|---|
| **Un soldat** | Bouclier : son armure avant. Épée : ses dégâts au corps à corps (absente pour une pure unité de tir). Arc : ses dégâts à distance, s'il en a. |
| **Un marchand** | Les marchandises et l'or transportés. |
| **Un paysan ou une charrette** | La nourriture, le bois, l'or et la pierre transportés. |
| **Un bâtiment** | Les points de vie seulement. |

**Améliorations :** quand vos recherches d'armures ou d'armes augmentent la valeur d'un soldat, le nombre montre leur part : « 8+2 » signifie 8 par lui-même et 2 grâce à l'amélioration.

## Au-dessus du panneau <!-- #over-the-panel -->

Une courte ligne juste au-dessus du panneau :

- **une formation** (ou un de ses membres) : « Formation : 212 ennemis tués · héros : Sigurd le Vaillant » ;
- **plusieurs unités sélectionnées :** celle qui a tué le plus d'ennemis, « Meilleure unité : Sigurd le Vaillant, 64 ennemis tués ».

## Ce qu'il ne montre pas <!-- #what-it-doesnt-show -->

Pour un ennemi déguisé (un espion habillé comme un de vos paysans), il ne montre rien : le panneau le trahirait.

![Le panneau avec un paysan qui porte du bois](shot:hud-selection-panel-peasant)
