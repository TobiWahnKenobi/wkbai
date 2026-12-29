---
title: Souris
order: 10
translation-of: 0a9c9f64a6fa
---

# Souris <!-- #mouse -->

## Bouton gauche <!-- #left-button -->

| Sur | Clic | Effet |
|---|---|---|
| Une de vos unités ou un de vos bâtiments | Clic | Le sélectionne (à la place de la sélection en cours) |
| | Maj + clic | L'ajoute à la sélection |
| | Double clic | Sélectionne tous ceux du même type à moins de 25 m (pour certains soldats, c'est l'inverse : voir [Tous ceux du même type](selection.md#all-of-a-kind)) |
| Un sol vide | Clic | Vide la sélection |
| | Glisser | Trace un cadre ; ce qu'il contient est sélectionné quand vous relâchez |
| Un bouton, la minicarte, une fenêtre | Clic | L'utilise ; rien n'est touché sur le champ de bataille au-dessous |
| Pendant le placement d'un bâtiment | Clic | Arrête le placement |

Les détails sont dans [Sélectionner](selection.md).

## Bouton droit <!-- #right-button -->

| Sur | Clic | Effet |
|---|---|---|
| N'importe quoi, avec une sélection | Clic | Donne l'ordre que montre le [curseur](../ui/hud/cursors.md) |
| Le sol | Clic et glisser | Un déplacement, qui finit tourné dans la direction que vous avez tracée |
| Le sol, un bâtiment étant sélectionné | Clic | Fixe où vont ses nouvelles unités |
| Pendant le placement d'un bâtiment | Clic | Le pose |
| Un bouton d'ordre | Clic | Annule cet ordre, ou retire une unité d'une file de formation |
| Une case des tributs | Clic | 10 de moins |

Les détails sont dans [Ordres](orders.md).

## Maj et Ctrl <!-- #shift-and-ctrl -->

Avec les ordres, ces touches changent le **moment** où l'ordre est exécuté :

- **aucune touche :** tout de suite, en abandonnant tout le reste ;
- **Maj :** après les ordres en cours (une file) ;
- **Ctrl :** en premier, puis retour aux ordres en cours.

Pour la sélection, **Maj** ajoute. Pour la formation d'unités, **Maj** en commande dix d'un coup.

## Bouton central et molette <!-- #middle-button-and-wheel -->

- **Maintenez le bouton central** et bougez la souris : tourne la caméra (à gauche et à droite ; aussi vers le haut et le bas avec la caméra libre).
- **Molette :** monte ou descend la caméra ; avec la caméra fixe, zoome en avant et en arrière. **Inverser la molette** ([option](help:option/invertMouseWheel)) change le sens.

## Bouton latéral <!-- #side-button -->

Maintenez le premier bouton latéral de la souris (le bouton « précédent ») et déplacez la souris vers le haut ou le bas : la caméra monte ou descend.

## Au bord de la fenêtre <!-- #at-the-windows-edge -->

Avec **Défiler au bord de la fenêtre** ([option](help:option/edgeScroll), désactivé au départ), amener la souris au bord de la fenêtre fait défiler la caméra de ce côté.

Voir [Caméra](camera.md) pour les limites et les vitesses de la caméra.

> wkbai : un clic pendant lequel la souris bouge un peu compte déjà comme un petit cadre. L'original ne traçait un cadre qu'au-delà de 25 pixels ; en général, le petit cadre contient de toute façon ce que vous avez visé.
