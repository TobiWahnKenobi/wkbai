---
title: Minicarte
order: 50
translation-of: a2500c757276
---

# Minicarte <!-- #minimap -->

![Le panneau de la minicarte, avec ses quatre boutons en arc et un point d'alerte rouge](shot:hud-minimap)

Le panneau rond dans le coin inférieur droit contient une carte de toute la zone jouable, le nord en haut.

## Ce qu'elle montre <!-- #what-it-shows -->

- **Le pays :** l'image propre à la carte. Quand la météo est activée, on y voit aussi la neige et la glace.
- **Le brouillard de guerre :** là où aucune de vos unités ne voit, la carte est plus sombre (si le brouillard de guerre est activé ; voir [Brouillard de guerre](help:mechanic/fog-of-war)).
- **Les unités et les bâtiments :** de petits carrés dans la couleur de leur joueur, plus grands pour les bâtiments. Les arbres et les autres ressources neutres sont vert foncé ; une forêt forme une tache vert foncé au point près de la minicarte, blanche quand les arbres sont sous la neige.
- **Les ennemis dans le brouillard :** les unités ennemies que vous ne voyez pas ne sont pas affichées ; les bâtiments ennemis le sont là où vous les avez vus pour la dernière fois.
- **Un ennemi déguisé** apparaît dans votre propre couleur, tel que vous le voyez.

Une carte qui n'est pas carrée se place au milieu du carré, avec des bandes sombres sur les côtés, comme dans l'original.

## Le repère de la caméra <!-- #the-camera-marker -->

Une flèche blanche indique où se trouve la caméra et dans quelle direction elle regarde.

## Déplacer la caméra <!-- #moving-the-camera -->

- **Cliquez** sur la minicarte : la caméra va regarder ce point. Elle y glisse en un tiers de seconde environ ; avec **Accrochage de la caméra** ([option](help:option/cameraSnapping)), elle y saute aussitôt.
- **Maintenez le bouton et faites glisser** sur la minicarte : la caméra suit la souris.
- Un clic sur les bandes sombres d'une carte non carrée mène au bord le plus proche.

Un clic sur la minicarte ne sélectionne rien et ne donne aucun ordre.

## Les quatre boutons <!-- #the-four-buttons -->

Quatre arcs autour de la carte servent de boutons. Un arc au **bord vert** est activé.

| Arc | Bouton | Effet |
|---|---|---|
| Gauche | **Unités militaires** | Affiche ou masque les soldats sur la carte. |
| Bas | **Unités civiles** | Affiche ou masque les paysans et les autres civils. |
| Droite | **Ressources** | Affiche ou masque les arbres, les mines et les autres ressources. |
| Haut | **Activité des paysans** | Ouvre les tubes d'[activité des paysans](peasant-activity.md) au-dessus de la minicarte. Chaque clic passe à l'étape suivante : fermé, tube des paysans inactifs, les cinq tubes, fermé. |

Ce sont les données du jeu qui fixent à quel groupe appartient un objet. Masquer un groupe ne fait qu'alléger la carte ; rien ne change dans la partie.

## Signaux <!-- #pings -->

Un **anneau blanc qui se resserre** sur un lieu pendant une seconde et demie montre où une touche vient de vous conduire : une [touche de sélection](../../controls/selection.md#selection-keys) (V, I, B…) ou **Origine** (la dernière alerte).

## Alertes <!-- #alerts -->

Les données du jeu vous avertissent sur la minicarte :

- **un carré qui clignote :** il se passe quelque chose à cet endroit pendant quelques secondes, par exemple une de vos unités est attaquée (rouge) ;
- **des cercles qui se resserrent :** des anneaux se referment l'un après l'autre sur un lieu, par exemple un bâtiment en feu (orange) ou ce qu'a repéré un éclaireur ou une tour (vert).

La couleur est choisie par le script : rouge, orange, vert, jaune, blanc, bleu ou la couleur d'un joueur. **Origine** conduit la caméra tour à tour aux quatre derniers lieux d'alerte, en commençant par le plus récent.

> wkbai : les deux alertes par script de l'original sont conservées ; leur taille et leur vitesse exactes sur la minicarte d'origine n'ont pas été mesurées.

## Repères d'objectifs <!-- #objective-markers -->

Dans les didacticiels et certains niveaux de campagne, un **anneau doré qui palpite** marque le lieu dont parle un objectif, ou suit l'unité dont il parle.

## Dans un enregistrement <!-- #in-a-replay -->

La lecture d'un enregistrement marque un moment les événements sur la minicarte avec les icônes du jeu : des épées croisées pour une bataille, un engin de siège, une épée pour un raid, un bâtiment pour une nouvelle colonie, un feu vacillant pour un bâtiment détruit, une croix rouge clignotante pour un joueur vaincu. L'icône d'un combat bat aussi longtemps qu'il dure. Voir [Commandes de lecture](replay-controls.md).
