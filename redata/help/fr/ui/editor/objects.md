---
title: Objets
order: 40
translation-of: 731d3806e827
---

# Objets <!-- #objects -->

Le mode **Objets** dispose des choses sur la carte : bâtiments, unités, arbres, gisements de pierre et d'or, décors et repères. Il a deux outils, **Placer** et **Sélectionner, déplacer, tourner**.

![Le mode Objets, un manoir en cours de placement](shot:editor-objects)

## Placer <!-- #place -->

Choisissez ce que vous voulez placer et à qui cela appartient, puis cliquez sur le sol. Chaque clic place un objet.

### Classe <!-- #class -->

La sorte d'objet :

- **Bâtiments :** manoirs, maisons, casernes, murs, tours… Ils sont placés terminés, pas en chantier.
- **Personnages :** paysans, soldats, navires, animaux.
- **Gisements (arbres…) :** ce qui contient des marchandises : arbres, gisements de pierre et d'or.
- **Décors :** le paysage.
- **Repères :** des marques sur la carte dont se servent l'IA et les scripts du jeu.

### Joueur <!-- #player -->

Le propriétaire du nouvel objet. Tous les joueurs de la carte sont proposés, y compris le « Neutral Player » (joueur neutre).

- **Les unités et les bâtiments de départ** appartiennent au joueur qui commence avec eux.
- **Les animaux** appartiennent au joueur neutre sur les cartes du jeu.
- **Les arbres et les gisements :** pour savoir à qui ils appartiennent sur la carte dont vous êtes parti, sélectionnez-en un en mode développeur ([plus bas](#select-move-turn)) et regardez son **Propriétaire**.

### Orientation <!-- #facing -->

Le côté vers lequel se tourne le nouvel objet, de -180° à 180°. Après le placement, **R** et **Maj+R** le font encore tourner ([Tourner](#turning)).

### Filtre <!-- #filter -->

Tapez une partie d'un nom pour raccourcir la liste : « manor », « peasant », « tree », « gold », « stone ». Les majuscules et les minuscules ne comptent pas.

### La liste des types <!-- #the-type-list -->

Tous les types d'objets de la classe choisie dans les données du jeu, sous le nom qu'ils y portent. Cliquez sur l'un d'eux ; il reste choisi jusqu'à ce que vous en preniez un autre.

## Sélectionner, déplacer, tourner <!-- #select-move-turn -->

Sélectionnez les objets comme en jeu : cliquez sur l'un d'eux ou tracez un cadre. « Sélection : 3 » vous dit combien il y en a. Servez-vous ensuite des boutons ou des touches ci-dessous.

**Ce que vous pouvez sélectionner :** comme en jeu, seulement vos propres unités et bâtiments, ceux du joueur que vous êtes dans l'éditeur. Pour sélectionner les objets de n'importe qui, arbres et gisements compris, ouvrez le débogueur (**F2**) et cochez **Mode développeur** dans sa fenêtre *Débogage de l'interface client* ([outils de développement](../../controls/developer-tools.md#debugger-f2)).

### Déplacer (G) <!-- #move-g -->

La sélection suit la souris, chaque objet gardant sa place dans le groupe. Un clic gauche la pose là ; un clic droit la remet où elle était.

### Tourner <!-- #turning -->

- **Tourner de +15 (R)** et **Tourner de -15 (Maj+R)** tournent chaque objet sélectionné de 15° autour de son propre centre.
- **Tourner de +90** et **Tourner de -90** le tournent d'un quart de tour.

L'emprise au sol d'un bâtiment tourne avec lui.

### Supprimer (Suppr) <!-- #remove-delete -->

Enlève de la carte les objets sélectionnés. **Suppr** fait la même chose dans tous les modes. Une annulation les ramène avec leur type, leur propriétaire, leur place et leur orientation ; leurs propriétés et leurs ordres ne sont pas conservés.

## Propriétés <!-- #properties -->

Quand un seul objet est sélectionné, ses propriétés s'affichent sous les boutons : son numéro et son type, puis :

### Nom <!-- #name -->

Le nom propre de l'objet. La plupart n'en ont pas.

### Propriétaire <!-- #owner -->

Le joueur auquel il appartient. Choisissez-en un autre pour le lui donner : un bâtiment remis à un autre joueur est à lui dès le début.

### Propriétés <!-- #items -->

Les valeurs de l'objet, comme le bois d'un arbre ou l'or d'un gisement. Chacune a une case avec sa valeur ; **x** la supprime.

- **Filtre des propriétés** raccourcit la liste **Nouvelle propriété**.
- **Nouvelle propriété** et **Ajouter** donnent à l'objet une propriété tirée de la liste des données du jeu, avec la valeur 1. Changez la valeur ensuite.

Chaque modification s'applique aussitôt. Celle d'un champ forme une étape à annuler quand vous quittez le champ.

## Conseils <!-- #tips -->

- **Une position de départ,** c'est le manoir d'un joueur et quelques paysans. Voir [les positions de départ](make-a-map.md#7-set-up-the-start-positions).
- **Ressources :** mettez des arbres près de chaque départ pour le bois, et des gisements de pierre et d'or à proximité. Attention : le réglage [Ressources aléatoires](../frontend/skirmish/settings.md#randomise-resource) du salon (Moyen par défaut) enlève les gisements de pierre et d'or de la carte et en répartit de nouveaux. Seul Désactivé conserve les vôtres. Les arbres ne changent jamais. Voir [les ressources](../../mechanics/resources.md).
- **Cartes équitables :** donnez à chaque départ les mêmes ressources aux mêmes distances.
