---
title: wkbai et le jeu d'origine
order: 5
translation-of: 24d6123b356e
---

# wkbai et le jeu d'origine <!-- #wkbai-and-the-original-game -->

wkbai fait tourner *Warrior Kings: Battles* sur un nouveau moteur. Le jeu lui-même, ses cartes, ses unités, ses bâtiments et ses règles viennent de votre exemplaire. Cette page résume ce qui reste pareil, ce que wkbai ajoute et ce qui diffère encore. Chaque point renvoie à sa page ; les pages signalent ce qui est propre à wkbai par une note « wkbai ».

## Ce qui ne change pas <!-- #what-stays-the-same -->

- **Les règles.** wkbai exécute les scripts mêmes du jeu (les données du jeu) : coûts, points de vie, dégâts, recherche, allégeance, scripts Kingmaker des généraux IA et conditions de victoire. Quelques corrections sont gardées à part, sous forme de correctifs à côté des données du jeu ([mods](mechanics/mods.md#what-a-mod-can-change)).
- **Les modes de jeu :** l'escarmouche en mode standard et en mode Valhalla, la Pièce du roi, la [campagne](mechanics/campaign.md) Kingmaker, les [didacticiels](ui/frontend/tutorial.md) et le multijoueur.
- **L'interface :** la disposition, les menus, les boutons, les curseurs et les fenêtres de l'original ([l'écran de jeu](ui/hud/index.md)).
- **Les touches de l'original,** comme touches par défaut ([touches](controls/keys.md)).
- **Les sauvegardes** sont écrites au format de l'original, et celles de l'original peuvent être chargées ([sauvegardes et enregistrements](mechanics/saves-and-replays.md)).
- **Les mods** faits pour l'original, comme WKB Plus, se chargent comme dans l'original ([l'écran Mods](ui/frontend/mods.md)).
- **Sans les ajouts de wkbai** (ni saisons, ni jour et nuit, avec les réglages graphiques de l'original), une partie se joue comme dans l'original.

## Ce que wkbai ajoute <!-- #what-wkbai-adds -->

**Graphismes**

- Direct3D 12 ou Vulkan, n'importe quelle taille de fenêtre, les écrans à haute résolution ([Système](options/system.md)).
- Une vue qui peut embrasser toute la carte, un paysage au-delà de ses bords, une nouvelle eau, des rivières qui coulent et des cascades, des falaises droites en travers de la diagonale de la grille sur les cartes de wkbai ([les falaises en diagonale](ui/editor/map-format.md#cliffs-across-the-diagonal)), des nuages, de l'herbe, des ombres, la lumière des feux et du ciel, le ray tracing, l'anticrénelage et la mise à l'échelle ([graphismes](options/graphics/index.md)).

**Le monde**

- [Le jour et la nuit](mechanics/day-night.md) ainsi que [les saisons et la météo](mechanics/seasons-weather.md) : neige, pluie, crues, rivières gelées, foudre et feux de forêt ; des paysans qui dorment la nuit et passent l'hiver à l'intérieur ([les paysans la nuit et en hiver](mechanics/peasant-lodging.md)) ; la pluie qui éteint les bâtiments en feu ; le [courant des rivières](mechanics/water-and-currents.md) qui emporte les unités et les oblige à nager. Tout cela est désactivé tant que vous ne l'activez pas dans le salon. Avec les saisons, chaque carte a un [climat](mechanics/climate.md) qui dépend de sa latitude et de son relief : de l'océanique au subarctique, désert, mousson, crue annuelle d'une oasis fluviale.
- Un [vent](ui/frontend/skirmish/wind.md) qui entraîne les nuages, la pluie, la fumée, les vagues, les arbres et l'herbe, creuse les vagues de la mer, attise les feux de forêt, refroidit les unités et accélère ou ralentit les bateaux. Il est activé au départ ; son onglet dans le salon le désactive.
- [Le flux et le reflux](mechanics/tides.md) en mer ouverte : des estrans qui se découvrent à basse mer, des unités coupées du rivage par la marée montante, des bateaux échoués. Activés au départ, dans le même onglet.
- Le brouillard de guerre garde en mémoire les arbres tels que vous les avez vus pour la dernière fois ([brouillard de guerre](mechanics/fog-of-war.md#trees)).

**Jouer**

- Toutes les touches peuvent être changées, et chaque action en a deux ([Clavier](options/controls/keyboard.md)).
- Des parties plus grandes : jusqu'à 10 000 personnes par joueur ([Limite de population](ui/frontend/skirmish/settings.md#population-limit)), et une recherche de chemin rapide qui garde fluides les parties à huit joueurs.
- N'importe quelle vitesse de jeu : chaque pression la double ou la réduit de moitié ([barre du haut](ui/hud/top-bar.md)).
- [L'histoire des unités et les héros](mechanics/unit-history.md), [les statistiques et la chronologie](ui/hud/chronicle.md), les barres de vie des bâtiments et les noms des héros.
- [L'enregistrement et la relecture](ui/hud/replay-controls.md) de parties entières, avec une barre de progression où figurent les batailles.

**Adversaires**

- De nouveaux choix pour les généraux IA : l'IA agressive, l'IA des ministères et les IA Lua ([adversaires IA](mechanics/ai-opponents.md)).
- [Contrôle par agent](options/agent-control.md) : un programme de votre ordinateur peut jouer à votre place, au vu de tous.

**Menus et outils**

- Un [écran Mods](ui/frontend/mods.md) avec votre propre ordre de chargement, un [éditeur de cartes](ui/frontend/map-editor.md), l'[Éditeur de généraux IA](ui/frontend/general-editor.md) et cette aide.
- [Un format de carte propre à wkbai](ui/editor/map-format.md) : des dossiers de carte qui conservent les retouches faites à la main, autant de lacs et de vitesses de rivière que l'on veut, des outils pour importer les cartes de l'original, énumérer ce qu'on peut placer sur une carte et décrire une carte, et un serveur pour les assistants IA qui conçoivent des cartes.
- [Bien plus d'options](options/index.md).
- Un multijoueur avec son propre jeu en réseau, une liste de parties locales, des mots de passe, des spectateurs, la possibilité de rejoindre une partie en cours et une IA qui remplace les joueurs qui partent ([Multijoueur](mechanics/multiplayer.md)).

## Ce qui n'est pas encore comme dans l'original <!-- #not-yet-as-in-the-original -->

Le développement de wkbai continue. Dans cette version :

- **Jeu en ligne :** le service GameSpy de l'original n'existe plus. wkbai a son propre jeu en réseau et ne peut pas jouer avec le jeu d'origine ([Multijoueur](mechanics/multiplayer.md)).
- **Codes de triche :** ceux que l'original acceptait dans la discussion n'existent pas. wkbai propose à la place un mode triche dans le salon d'escarmouche ([Mode triche](ui/frontend/skirmish/weather.md#cheat-mode)).
- **Les campagnes** sont gardées dans les fichiers propres à wkbai : les profils de campagne de l'original ne peuvent pas être chargés ([Campagne](ui/frontend/campaign.md)).
- **Déplacement :** toutes les unités terrestres suivent les mêmes règles de terrain ([déplacement et terrain](mechanics/movement.md)).
- **Combat :** les projectiles peuvent encore toucher des unités alliées ([combat](mechanics/combat.md)).
- **Les formations** ne répartissent pas les dégâts entre leurs membres, et une formation à l'arrêt se tourne pour faire face à une attaque sur son flanc ([formations](mechanics/formations.md)).
- **Voix :** les unités ne répondent pas de vive voix quand on les sélectionne ([sélectionner](controls/selection.md)).
- **Déguisements :** l'infobulle d'une unité déguisée dit ce qu'elle est vraiment ([déguisements et espions](mechanics/disguises-and-spies.md)).
- **Sauvegardes :** le plan que suivait l'IA reprend du début après le chargement ([sauvegardes et enregistrements](mechanics/saves-and-replays.md#not-kept-by-a-save)).
- **Réglages par défaut du salon :** « Sans brouillard de guerre » est désactivé au départ ([onglet « Paramètres »](ui/frontend/skirmish/settings.md)).
