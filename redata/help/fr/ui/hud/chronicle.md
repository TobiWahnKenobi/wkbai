---
title: Statistiques et chronologie
order: 90
translation-of: 36dc19d6b508
---

# Statistiques et chronologie <!-- #statistics-and-timeline -->

Deux fenêtres propres à wkbai suivent la partie en direct. Ouvrez-les et fermez-les avec **F6** et **F7**, ou avec les [boutons Statistiques et Chronologie](top-bar.md#statistics-and-timeline) de la barre supérieure. Vous pouvez les déplacer et changer leur taille.

## Statistiques <!-- #statistics -->

![La fenêtre des statistiques avec le graphique de l'or](shot:hud-statistics)

**F6.** Un tableau des derniers chiffres, une ligne par joueur :

| Colonne | Contenu |
|---|---|
| Nourriture, Bois, Or | En réserve |
| Paysans, Soldats, Bâtiments | Combien il en possède |
| Unités perdues, Bât. perdus | Depuis le début (tués, détruits ou pris) |

Les chiffres sont relevés toutes les 10 secondes de jeu.

### Le graphique <!-- #the-graph -->

Sous le tableau, choisissez une valeur dans **Graphique** (Nourriture, Bois, Or, Paysans, Soldats ou Bâtiments). La courbe de chaque joueur est tracée dans sa couleur depuis le début de la partie. La valeur la plus haute est indiquée en haut à gauche, le temps de jeu en bas à droite.

**Qui est affiché :** vous et vos alliés. Une fois que vous avez gagné ou perdu (et que vous regardez encore), et pendant la lecture d'un enregistrement, tous les joueurs.

## Chronologie <!-- #timeline -->

![La chronologie racontée comme une chronique](shot:hud-timeline)

**F7.** Les événements de la partie : batailles, sièges, raids, villages fondés et détruits. Chacun porte le nom de la région où il s'est produit (« Bataille d'Ergor », « Siège de Karak Ungor », « Raid sur Fenmoor »). wkbai donne aux régions de chaque carte des noms qui leur sont propres.

En cours de partie, vous ne voyez que les événements dont vous avez été témoin (avec le brouillard de guerre) : à portée de vue, ou avec vos propres unités dans la mêlée. Dans un enregistrement, et après la fin de la partie, vous les voyez tous.

Il existe deux vues, à choisir en haut de la fenêtre (votre choix est conservé, option [Chronologie (F7) racontée comme une chronique](help:option/timelineChronicle)) :

**Dans votre langue :** les deux vues, l'exportation et les annonces sont dans la [langue](help:option/language) que vous avez choisie, et une chronologie ouverte change aussitôt avec elle. Les noms des régions restent tels quels. Si la chronique d'une langue n'est pas complète, elle s'affiche en anglais.

### La vue Chronique <!-- #chronicle-view -->

Le récit d'un historien, du plus ancien au plus récent, comme un journal. Chaque entrée comporte sa date, son titre et un paragraphe où les joueurs apparaissent dans leur couleur. La fenêtre suit la dernière entrée tant que vous lisez à la fin du texte.

### La vue Statistiques <!-- #statistics-view -->

Les chiffres bruts, du plus récent au plus ancien : l'heure, l'événement et, pour chaque camp, le nombre de combattants et les pertes par type (« Sainte Jane : 23 au combat, pertes : 7 (4 lanciers, 3 archers) »). En dessous, s'il y a lieu : **Le plus d'ennemis tués**, **Rasé par**, **Présents** (les héros qui étaient là) et **Pertes** (les héros qui y sont morts).

### Cliquer <!-- #clicking -->

- **Sur le titre d'une entrée :** la caméra se tourne vers le lieu.
- **Sur le nom d'une unité** (un lien) : si elle est à vous et encore en vie, elle est sélectionnée et la caméra va la voir ; si elle est à un autre joueur, la caméra va la voir quand elle vous est visible ; sinon, la caméra va là où l'événement s'est produit.

### Exporter <!-- #export -->

**Exporter…**, à droite du choix de la vue, enregistre la chronologie dans un fichier, à garder ou à partager :

- **Markdown (.md) :** du texte brut avec quelques signes de mise en forme (noms en gras, unités en italique), pour les forums, les wikis et les notes ;
- **Page web (.html) :** s'ouvre dans n'importe quel navigateur, avec les joueurs dans leur couleur sur une page sombre.

Le fichier contient ce que montre la fenêtre (les événements que vous avez vus, ou tous dans un enregistrement et après la partie), et les deux vues à la fois : pour chaque événement, sa date, son titre et son paragraphe, puis ses chiffres. Il va dans le dossier **chronicles** du [dossier propre à wkbai](../../files.md#your-own-folder) (`%APPDATA%\wkbai\chronicles`), et son nom reprend la date et l'heure (« Chronicle 2026-11-24 21-05-12.html »). La ligne sous le choix de la vue indique alors son nom : **Ouvrir** affiche le fichier, **Dossier** le dossier, **x** masque la ligne.

## Annonces <!-- #announcements -->

Quand un héros se révèle ou tombe dans votre camp (ou celui d'un allié), une ligne portant son nom glisse en haut de l'écran et s'efface au bout de 6 secondes. Dans un enregistrement, tous les événements sont annoncés ainsi : voir [Commandes de lecture](replay-controls.md#events).
