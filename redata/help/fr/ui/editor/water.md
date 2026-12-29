---
title: Eau
order: 30
translation-of: dc06514a59af
---

# Eau <!-- #water -->

Le mode **Eau** met de l'eau sur la carte et dit de quelle sorte d'eau il s'agit. Ses deux premiers outils créent l'eau elle-même : lacs et mers. Les trois autres ne changent que son aspect et son mouvement : les rivières avec du courant, les vagues des mers et les cascades.

![Le mode Eau, avec un cours d'eau et deux régions de mer dessinés sur la carte](shot:editor-water)

## Comment fonctionne l'eau <!-- #how-water-works -->

L'eau d'une carte vient de **points de lac**. À partir de chaque point, elle se répand sur toutes les cases alentour plus basses que son niveau, aussi loin que le sol reste plus bas. Donc :

- **Creusez d'abord.** Abaissez le sol dans le mode [Terrain](terrain.md), puis ajoutez un lac dans le creux. Sur un sol plat, 1 m d'eau suffit à inonder loin alentour.
- **Une mer** est un point de lac au niveau de la mer, dans un terrain bas ouvert sur le bord de la carte.
- **L'eau suit le sol.** Après chaque trait sur le relief, les lacs se remplissent de nouveau. Creusez un canal à partir d'un lac, et l'eau y coule tant que le canal reste plus bas que l'eau.
- **L'eau arrête les unités terrestres.** Elles la contournent ; seuls les navires y circulent ([navires](../../mechanics/naval.md)).

## Ajouter un lac <!-- #add-a-lake -->

Cliquez sur le sol : un point de lac s'y place, dont le niveau d'eau est la hauteur du sol à cet endroit plus la **Profondeur**. L'eau remplit tout ce qui est plus bas alentour.

## Profondeur (m) <!-- #depth-m -->

La hauteur de l'eau au-dessus du sol cliqué : de 0,5 à 30 mètres (3 au départ). Sous l'outil, l'éditeur compte les lacs de la carte.

## Supprimer un lac <!-- #remove-a-lake -->

Cliquez sur l'eau : le lac qui l'a créée disparaît, et son eau s'écoule. Là où deux lacs de même niveau se rejoignent, un second clic supprime l'autre. Un clic sur la terre ferme affiche « Pas d'eau ici ».

## Surface <!-- #surface -->

Un pinceau qui dit ce qu'est l'eau qu'il recouvre. Maintenez le bouton gauche et peignez ; il ne modifie que les cases d'eau, jamais la terre.

- **Automatique :** wkbai décide d'après la forme de l'eau, comme sur les cartes sans tracé des eaux.
- **Rivière :** une eau avec du courant et l'aspect d'une rivière.
- **Lac :** une eau calme aux petites vagues.
- **Mer :** les vagues d'une région de mer. Choisissez la région sous **Région de mer** (voir [Régions de mer](#sea-regions-wind)).
- **Rayon (m) :** la taille du pinceau, de 2,5 à 100 mètres.

Les cases peintes apparaissent en couleur sur la carte : les rivières en bleu clair, les lacs en vert, les mers dans la couleur de leur région.

## Cours d'eau <!-- #waterways -->

Un cours d'eau est le tracé d'une rivière, de sa source à son embouchure. L'eau comprise dans sa largeur s'écoule le long de ce tracé.

1. Cliquez sur **Nouveau cours d'eau**.
2. Cliquez sur le sol à la source de la rivière, puis en plusieurs points le long de son cours, jusqu'à l'embouchure. Chaque clic ajoute un point.
3. Un clic droit retire le dernier point.
4. Réglez sa **Largeur (m)** (de 2,5 à 100).

La liste montre les cours d'eau de la carte et leurs points. Cliquez sur l'un d'eux pour lui ajouter des points, changer sa largeur ou l'enlever avec **Supprimer le cours d'eau**. Sur la carte, les cours d'eau sont des lignes dont les flèches montrent le courant ; celui qui est choisi est blanc.

Un cours d'eau ne fait que diriger l'eau déjà présente. Pour créer la rivière elle-même, creusez son lit plus bas que le niveau d'un lac, ou peignez des textures de rivière.

## Vitesse des cours d'eau <!-- #waterway-speeds -->

Quand les [courants des rivières](../../mechanics/water-and-currents.md) sont activés, le courant pousse et blesse les unités qui s'y trouvent. Sans vitesse propre, l'eau d'un cours d'eau s'écoule aussi vite que wkbai le déduit du terrain. Un créateur de cartes peut lui donner une vitesse en mètres par seconde : en dessous de 0,5 m/s, il est réputé lent, en dessous de 1,2 m/s normal, au-delà rapide. Un cours d'eau peut aussi avoir une vitesse pour chacun de ses points (`speeds`), pour une rivière paresseuse en plaine qui file dans une gorge ; un 0 y signifie la vitesse du cours d'eau lui-même. La pluie et les crues l'accélèrent, comme toute rivière.

La vitesse se voit aussi : les rides et l'écume de l'eau avancent aussi vite que coule la rivière, et à partir de 2 m/s l'eau est dessinée tendue et brisée, comme des rapides. Un cours d'eau sans vitesse garde son aspect habituel.

L'éditeur n'a pas encore de champ pour cela. Réglez-la dans le `water.json` du dossier de carte ([le format de carte de wkbai](map-format.md#whats-in-a-map-folder)) : `"speed": 1.5` à côté des `"points"` et de la `"width"` du cours d'eau, ou `"speeds": [0.5, 0.5, 3.5, 1.8]`, une valeur par point. **Enregistrer la carte**, dans l'éditeur, la conserve.

## Cascades <!-- #waterfalls -->

1. Cliquez à une extrémité du rebord par-dessus lequel l'eau se déverse, puis à l'autre. Le rebord suit les bords des cases le long de cette ligne.
2. L'eau tombe du côté le plus bas : depuis l'eau située au-dessus, ou une source s'il n'y en a pas, dans l'eau en contrebas ou sur le sol au pied de la pente.
3. Un clic droit près d'une cascade la supprime.

Les cascades placées sont dessinées sur la carte par des lignes orange.

**Aussi les cascades trouvées sur la carte :** activé au départ. wkbai trouve lui-même des cascades, là où un étang se trouve derrière une crête basse au bord d'une falaise et où le sol tombe à pic vers l'eau en contrebas. Désactivez l'option pour ne garder que celles que vous avez placées.

Vous ne voyez les cascades que si le paramètre graphique [Cascades](help:option/waterfalls) n'est pas sur Désactivé.

## Régions de mer (vent) <!-- #sea-regions-wind -->

Chaque région de mer a son propre vent, et donc ses propres vagues. Une carte peut en avoir jusqu'à 8. Chaque ligne montre :

- **sa couleur,** utilisée sur la carte pour la mer que vous lui avez peinte ;
- **son nom ;**
- **son vent :** le sens dans lequel vont ses vagues, en degrés (0 va vers l'est, 90 vers le sud). Une flèche sur sa mer l'indique ;
- **ses vagues :** leur hauteur, de x0 (calme) à x3 ;
- **x :** supprime la région. Sa mer revient à la première région. Celle-ci ne peut pas être supprimée.

**Ajouter une région** en ajoute une et la choisit pour le pinceau **Surface**. Peignez la mer d'une région avec **Surface** et **Mer**. Là où deux régions se touchent, leurs vagues se fondent. La première région donne aussi le vent des mers laissées en automatique et des lacs.

Dans une partie où le [vent](../frontend/skirmish/wind.md) du salon est activé, les vagues suivent le vent de la partie ; sa force et l'étendue d'eau libre au vent fixent leur hauteur et leur longueur. Les régions continuent de distinguer la distance sur laquelle le vent souffle sur l'eau libre, et chacune a sa propre [marée](tides.md).

## Enregistrer le tracé des eaux <!-- #save-water-design -->

Écrit le tracé (la surface, les cours d'eau, les cascades et les régions de mer) de la carte ouverte en ce moment, dans `Maps\<map>\<map>.water`, dans votre dossier utilisateur (indiqué sous le bouton). Cela marche aussi pour les cartes du jeu, sans les modifier. **Enregistrer la carte** écrit aussi le tracé, sous le nouveau nom de votre carte ([l'enregistrement](saving.md#save-map)).

## Effacer le tracé <!-- #clear-design -->

Supprime tout le tracé : surface, cours d'eau, cascades et régions. Les lacs restent. Enregistrez ensuite pour supprimer aussi le fichier. Une annulation ramène le tracé.

## Les saisons changent l'eau <!-- #seasons-change-the-water -->

Quand les saisons sont activées, l'eau que vous tracez vit au rythme de l'année : les crues gonflent les rivières et les cascades, les sécheresses les tarissent, et l'hiver les gèle, si bien que les unités peuvent marcher sur la glace. En période de sécheresse, une rivière se réduit à un filet d'un ou deux mètres de large au milieu de son lit, un large fleuve au tiers environ de sa largeur ; le filet d'un cours d'eau en pente continue sans interruption jusqu'au rebord de sa cascade, ou jusqu'au lac où il se jette. Par temps sec, sa cascade s'amincit en quelques fils ténus ; lors d'une forte sécheresse, seul le filet ruisselle sur la roche. Les embouchures proches de la mer restent pleines. Voir [saisons et météo](../../mechanics/seasons-weather.md).

> wkbai : le jeu d'origine n'a ni tracé des eaux, ni cascades, ni régions de mer. Il lit les lacs d'une carte, mais les 63 premiers seulement.
