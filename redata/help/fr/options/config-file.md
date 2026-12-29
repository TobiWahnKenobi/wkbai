---
title: Paramètres sans menu
order: 90
translation-of: 479fcce2e1a5
---

# Paramètres sans menu <!-- #settings-without-a-menu -->

Tous les paramètres sont conservés dans un seul fichier, `wkconfig.json`, dans le dossier de wkbai ([fichiers et dossiers](../files.md#wkbais-folder)) ; wkbai le lit au démarrage et l'écrit quand vous cliquez sur OK dans les options. Il est écrit en entier ou pas du tout : un plantage ou une coupure de courant pendant l'écriture laisse donc les paramètres comme ils étaient. Quelques paramètres n'ont pas leur place dans les menus : ils servent à des installations inhabituelles, ou ce sont les menus eux-mêmes qui les tiennent à jour. Vous pouvez les changer dans le fichier avec un éditeur de texte pendant que wkbai est fermé. Un paramètre absent du fichier a sa valeur par défaut.

Le fichier est au format JSON : des noms entre guillemets, puis deux-points et la valeur, séparés par des virgules, par exemple `"introVideo": false,`.

## gamePath <!-- #gamepath -->

Le dossier de votre installation de *Warrior Kings: Battles*, où wkbai lit les fichiers du jeu. Par défaut `"."`, le dossier où wkbai s'exécute. Quand ce dossier ne contient pas de `data.bcp`, wkbai cherche une installation Steam du jeu et y fait pointer `gamePath` ([installer wkbai](../install.md#the-first-start)). Écrivez chaque barre oblique inverse deux fois : `"D:\\Games\\Warrior Kings Battles"`.

## gameVersion <!-- #gameversion -->

Le jeu d'où viennent les fichiers : `2` pour *Warrior Kings: Battles*, `0` pour le premier *Warrior Kings*. wkbai le règle au premier démarrage : un dossier de jeu qui contient le programme de *Battles* ou son `WKB_Plus.bcp` est *Battles*. Si le sol s'affiche avec des textures noires ou fausses, vérifiez que la valeur est `2`.

## userPath <!-- #userpath -->

Votre propre dossier, où vont les sauvegardes, les enregistrements, les campagnes et les rapports de plantage. S'il est absent (par défaut), c'est `%APPDATA%\wkbai`. Voir [fichiers et dossiers](../files.md#your-own-folder).

## enhancedGraphics <!-- #enhancedgraphics -->

`true` (par défaut) : le moteur de rendu amélioré de wkbai, dont ont besoin toutes les options graphiques qui vont au-delà de l'original. `false` : le jeu dessiné comme l'original le dessine. Prend effet après un redémarrage.

## adapterIndex <!-- #adapterindex -->

La carte graphique à utiliser quand l'ordinateur en a plusieurs, par son numéro (0, 1, ...). Par défaut `-1` : le choix du système.

## windowWidth et windowHeight <!-- #windowwidth-and-windowheight -->

La taille de la fenêtre quand le [mode d'affichage](system.md#display-mode) est Fenêtré, en pixels. Par défaut 1280 x 720.

## ssaoRadius <!-- #ssaoradius -->

La portée de l'[occlusion ambiante](graphics/shadows-light.md#ambient-occlusion), en unités : 2,5 par défaut. Sa force se règle dans les options ([Force de l'occlusion ambiante](graphics/shadows-light.md#ambient-occlusion-strength)).

## fogOfWarBrightness <!-- #fogofwarbrightness -->

La luminosité des terres explorées qu'aucune de vos unités ne voit en ce moment, sous le [brouillard de guerre](help:mechanic/fog-of-war) : de 0 (noir) à 1 (aussi clair que les terres visibles). Par défaut 0,55.

## stainedGlass <!-- #stainedglass -->

`true` (par défaut) : le vitrail du panneau en bas à gauche est dessiné comme du vrai verre qui dévie la lumière. `false` : l'image plate de l'original.

## skyLight <!-- #skylight -->

`true` (par défaut) : avec les [reflets brillants des modèles](graphics/models.md#model-highlights), la lumière autour des modèles et leurs reflets prennent les couleurs du ciel.

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true` (par défaut) : avec le [modèle de ciel Physique](graphics/sky-weather.md#sky-model), le ciel est bleu clair à midi et plus bleu à l'aube et au crépuscule. `false` : le ciel des versions précédentes, bleu marine profond à midi. La brume, les reflets et la lumière du ciel sont les mêmes dans les deux cas.

## modelSpecular <!-- #modelspecular -->

Avec les reflets brillants des modèles : leur intensité. Par défaut 1.

## terrainOriginalLight <!-- #terrainoriginallight -->

`true` (par défaut) : les pentes tournées à l'opposé du soleil restent au moins un peu éclairées, comme dans l'original. Sert quand la [Lumière du ciel](graphics/shadows-light.md#light-from-the-sky) est désactivée.

## chimneySmoke <!-- #chimneysmoke -->

`true` (par défaut) : de la fumée sort des cheminées des modèles HD qui en ont.

## drips <!-- #drips -->

`true` (par défaut) : des gouttes tombent des modèles HD qui en ont.

## forest <!-- #forest -->

`true` (par défaut) : les arbres immobiles sont conservés et dessinés par la carte graphique, bien plus vite sur les cartes aux grandes forêts ([arbres dans le vent](graphics/terrain-grass.md#trees-in-the-wind)). `false` : chaque arbre est dessiné à l'ancienne, un par un.

## introVideo <!-- #introvideo -->

`true` (par défaut) : la vidéo d'introduction de l'original est jouée avant le menu principal, si elle se trouve dans le dossier du jeu. `false` : directement au menu.

## playerName <!-- #playername -->

Votre nom en multijoueur ; c'est l'[écran Multijoueur](../ui/frontend/multiplayer/index.md#name) qui le règle.

## joinAddress <!-- #joinaddress -->

La dernière adresse que vous avez rejointe ; c'est l'[Adresse de l'hôte](../ui/frontend/multiplayer/index.md#host-address) de l'écran Multijoueur qui la règle. Par défaut `localhost`.

## hostPort <!-- #hostport -->

Le port réseau d'une partie hébergée, et celui qu'interroge la liste des parties locales : 1234 par défaut. Les invités se connectent alors avec `address:port`.

## hostBind <!-- #hostbind -->

Pour héberger : l'adresse réseau sur laquelle accueillir les invités, quand l'ordinateur en a plusieurs. Par défaut : toutes.

## modsPath <!-- #modspath -->

Le dossier où le [gestionnaire de mods](../ui/frontend/mods.md) cherche les dossiers de mods. Par défaut `mods`.

## modAllowList <!-- #modallowlist -->

Pour un hôte dont le salon indique **Mods : ceux de l'hôte seulement** : les mods que les invités peuvent avoir en plus de ceux de l'hôte, sous la forme d'une liste de leurs noms de dossier ou de leurs identifiants, par exemple `["BetterTrees", "hd-music"]`.

## gfxValidation <!-- #gfxvalidation -->

`true` : l'interface graphique contrôle chaque appel et signale les erreurs ; bien plus lent. Uniquement pour chercher des bogues graphiques. Par défaut `false`.

## madeSwimAnimations <!-- #madeswimanimations -->

`true` (par défaut) : les unités sans animation de nage en reçoivent une que wkbai tire de leur marche, et sont dessinées à la surface de l'eau pendant qu'elles nagent ([la nage](../mechanics/water-and-currents.md#swimming)). `false` : aucune n'est créée ; un nageur joue son animation de marche, ralentie.

## editorSaveFormat <!-- #editorsaveformat -->

Le format dans lequel l'[éditeur de cartes](../ui/editor/saving.md#save-map) enregistre. Absent (par défaut) : le dossier de carte propre à wkbai, `saved\Maps\<name>.wkbai`. `"original"` : les fichiers du jeu d'origine à la place, un niveau `.lvl` et une carte `.bcm`, comme le faisaient les versions précédentes de wkbai ([le format d'origine](../ui/editor/saving.md#saving-in-the-original-format)).

## hiddenWindow <!-- #hiddenwindow -->

`true` : le jeu ouvre sa fenêtre cachée. Il dessine quand même, et les captures d'écran des tests de performances sont prises, mais rien n'apparaît à l'écran ; pour les outils qui font des images de cartes. Par défaut `false`.

## windowTitle <!-- #windowtitle -->

Un nom ajouté au titre de la fenêtre, affiché sous la forme `wkbai - <name>`, pour distinguer plusieurs jeux lancés en même temps. Absent : le nom de la variable d'environnement `WKBAI_TITLE`, si elle est définie ; sinon le titre est simplement `wkbai`.

## Tenus à jour par les menus <!-- #kept-by-the-menus -->

Ceux-ci se trouvent aussi dans le fichier, écrits par leurs menus : `graphicsPreset` et `graphicsPresetVersion` (la [qualité graphique](graphics/quality.md) sous laquelle les paramètres ont été enregistrés, pour les mises à jour futures ; les changer ici n'a aucun effet immédiat), `graphicsPresetNote` (après une mise à jour qui a changé Ultra : un avis que la page Qualité doit encore afficher, une seule fois), `keyBindings` (la page [Clavier](controls/keyboard.md)), `matchmaking` (la page [En ligne](online.md) ; pour le serveur lui-même : [Héberger un serveur Nakama](../multiplayer/nakama-server.md)), `disabledMods` et `modLoadOrder` (l'[écran Mods](../ui/frontend/mods.md)) et `agentControl` (la page [Contrôle par agent](agent-control.md)). Tous les autres réglages des options sont enregistrés sous un nom qui leur est propre ; leur identifiant dans l'aide (`option/<name>`) contient ce nom.
