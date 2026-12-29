---
title: Enregistrer, tester et partager
order: 90
translation-of: 04e6e4562abe
---

# Enregistrer, tester et partager <!-- #saving-testing-and-sharing -->

Les boutons au bas de la [fenêtre de l'éditeur de cartes](index.md#the-map-editor-window) conservent votre travail, le mettent à l'épreuve et créent de nouvelles cartes. Ils fonctionnent de la même façon dans tous les modes.

## Enregistrer la carte <!-- #save-map -->

Enregistre la carte sous le **Nom de la carte**, comme une carte à vous, dans le [format de carte](map-format.md) propre à wkbai : un seul dossier, `My map.wkbai`, qui contient la carte et son niveau. « Maps\My map.wkbai enregistré (dans Escarmouche) » le confirme.

- La carte que vous avez ouverte reste telle quelle. Enregistrer de nouveau sous le même nom met à jour votre enregistrement précédent.
- Le dossier garde ce que vous avez modifié à la main séparé de ce dont la carte est partie : vos coups de pinceau sur le relief, les cases que vous avez peintes, les objets que vous avez placés, déplacés ou supprimés, et l'eau. Les outils qui reconstruisent la carte d'après ses règles conservent vos retouches.
- Un nom ne peut pas contenir `\ / : * ? " < > |` ; sinon, l'éditeur répond « Nom non valide ».
- Si l'enregistrement ne peut pas être écrit (disque plein, fichier impossible à remplacer), l'éditeur affiche « Échec de l'enregistrement » et la raison, et la carte enregistrée auparavant est conservée telle quelle. Les parties annexes qui n'ont pas pu être écrites (les régions modifiées à la main, la latitude, le climat, les marées) sont énumérées en orange sous les boutons.
- Dès lors, la carte enregistrée figure dans la liste de l'[éditeur de cartes](../frontend/map-editor.md) et en escarmouche.
- Pour y retravailler plus tard : menu principal, **Éditeurs**, **Éditeur de cartes**, votre carte, **Modifier**.
- Le jeu d'origine ne sait pas lire ce format. Pour enregistrer plutôt les fichiers de l'original, voir [enregistrer au format d'origine](#saving-in-the-original-format) ; pour jouer votre carte dans l'original, voir [Exporter pour l'original](#export-for-the-original).

## Enregistrer et jouer <!-- #save-and-play -->

Enregistre votre carte, puis la lance en partie solo, pour que vous puissiez l'essayer aussitôt. L'éditeur est désactivé dans cette partie. Pour reprendre les modifications, revenez au menu principal et ouvrez votre carte depuis la liste de l'éditeur de cartes.

Pour y affronter des généraux IA avec vos propres réglages, lancez-la plutôt depuis [Escarmouche](../frontend/skirmish/index.md).

## Vérifier <!-- #check -->

Cherche les erreurs qui gâchent une partie et les énumère en orange sous les boutons :

- **« pas de caméra de départ » :** un joueur dont la vue commencerait dans le coin de la carte ;
- **« ni unités ni bâtiments » :** un joueur qui commence sans rien ;
- **« inaccessible par voie de terre » :** un joueur dont un paysan ne peut pas atteindre le départ à pied depuis celui du premier joueur. De l'eau, des montagnes ou d'autres sols infranchissables pour les unités terrestres barrent le chemin. Sur une carte d'îles, c'est voulu ; ailleurs, ouvrez un passage.

Le joueur neutre et celui des barbares ne sont pas pris en compte. « Aucun problème trouvé » signifie que tout va bien.

## Nouvelle carte vierge <!-- #new-blank-map -->

Demande d'abord confirmation, puis transforme la carte ouverte en une carte vide de même taille :

- un sol plat, d'une seule texture : celle qui est choisie dans le mode [Textures](textures.md), ou de l'herbe simple si aucune ne l'est ;
- pas de lacs ;
- pas d'objets, hormis les joueurs. Leurs caméras de départ et leurs ressources restent.

La carte garde sa taille, son ciel et ses textures. **Vider la carte** le fait ; **Annuler** y renonce. L'annulation ne peut pas ramener l'ancienne carte, mais le fichier que vous avez ouvert est intact : enregistrez la carte vierge sous un nouveau nom.

## Nouvelle carte d'une autre taille <!-- #new-map-of-another-size -->

Crée une nouvelle carte vide de n'importe quelle taille et l'ouvre dans l'éditeur.

1. Tapez d'abord le nom de la carte dans **Nom de la carte** : la nouvelle carte est enregistrée sous ce nom.
2. Cliquez sur **Nouvelle carte d'une autre taille…**
3. Réglez **Largeur (cases de 5 m)** et **Hauteur (cases de 5 m)** : de 16 à 1024 cases chacune (au départ, la taille de la carte ouverte). 128 cases font 640 m.
4. Cliquez sur **Créer**.

La nouvelle carte ressemble à une [carte vierge](#new-blank-map) : plate, une seule texture, sans lacs, avec les joueurs seulement. Leurs caméras de départ sont ramenées à l'intérieur de la nouvelle surface si elles étaient en dehors. Le jeu revient un instant au menu et ouvre la nouvelle carte avec l'éditeur. La carte qui était ouverte reste telle qu'elle a été enregistrée.

La nouvelle carte est d'abord écrite au format de l'original (`<name>.lvl`). **Enregistrer la carte** l'enregistre ensuite comme un dossier de carte du même nom, et les listes ne montrent plus dès lors que le dossier.

## Un nom pour l'escarmouche <!-- #name-it-for-skirmish -->

Le salon d'escarmouche déduit du nom d'une carte son nombre de positions de départ. Un nom qui commence par le nombre de joueurs et le mot « Player », comme **« 2 Player Green Vale »**, en donne autant ; tout autre nom, comme « Green Vale », en donne deux.

La place de la carte dans la liste dépend de la façon dont elle a été enregistrée :

- **Avec le nom « 2 Player Green Vale »** (un dossier de carte ou une carte au [format d'origine](#saving-in-the-original-format)) : elle figure parmi les cartes d'escarmouche sous « Green Vale (2) », et le [filtre des joueurs](../frontend/skirmish/settings.md#players-filter) la trouve.
- **Avec tout autre nom :** à la fin de la liste, sous son propre nom, seulement si le filtre est sur Toutes.

Indiquez le nombre de joueurs que votre carte a réellement : ceux que le mode [Joueurs](players.md) présente comme **Human Player**. C'est le nombre de la carte dont vous êtes parti.

## Où vont les fichiers <!-- #where-the-files-go -->

Tout va dans votre dossier utilisateur, `%APPDATA%\wkbai\saved`, jamais dans celui du jeu :

| Fichier | Contenu |
|---|---|
| `Maps\<name>.wkbai\` | Le dossier de carte : la carte, son niveau et son eau ([format de carte](map-format.md#whats-in-a-map-folder)) |
| `Regions\<name>.json` | Les régions de la chronologie (seulement si vous les avez modifiées) |

## Partager une carte <!-- #sharing-a-map -->

Pour donner votre carte à un ami qui joue à wkbai, envoyez-lui tout le dossier `<name>.wkbai` (et le fichier des régions, s'il y en a un). Il se place dans le dossier `saved\Maps` de son dossier utilisateur, ou dans le dossier `Maps` d'un mod. Vous pouvez omettre le dossier `build` qu'il contient : wkbai le recrée au premier chargement de la carte.

En multijoueur, un dossier de carte compte comme une règle du jeu, au même titre qu'un niveau : tous les joueurs doivent avoir la même copie ([les mods en multijoueur](../../mechanics/mods.md#mods-in-multiplayer)).

## Enregistrer au format d'origine <!-- #saving-in-the-original-format -->

Avec `"editorSaveFormat": "original"` dans `wkconfig.json` ([paramètres sans menu](../../options/config-file.md#editorsaveformat)), **Enregistrer la carte** et **Enregistrer et jouer** écrivent les fichiers du jeu d'origine au lieu d'un dossier de carte, comme le faisaient les versions précédentes de wkbai :

| Fichier | Contenu |
|---|---|
| `Save_Games\<name>.lvl` | Le niveau : joueurs, objets, zones, alias |
| `Maps\<name>\<name>.bcm` | La carte : hauteurs, cases, lacs, ciel et minicarte |
| `Maps\<name>\<name>.wkbmap` | Les ajouts de wkbai : hauteurs fines et lacs au-delà du 63e (seulement si nécessaire) |
| `Maps\<name>\<name>.water` | Le tracé des eaux (seulement s'il y en a un) |
| `Maps\Map_Textures\<name>.lttt` | La table de correspondance des textures de la carte, copiée de la carte dont vous êtes parti (si elle en a une) |

« My map.lvl enregistré (dans Escarmouche) » le confirme. Pour partager une telle carte, envoyez ces fichiers ; ils vont dans les mêmes dossiers du dossier utilisateur de l'autre joueur.

## Exporter pour l'original <!-- #export-for-the-original -->

Le jeu *Warrior Kings: Battles* d'origine peut jouer les cartes de l'éditeur de wkbai, mais il ne lit que les cartes emballées dans des archives placées dans son propre dossier, et son écran Escarmouche n'énumère que ses propres cartes. **Exporter pour l'original…** emballe la vôtre pour lui :

1. Cliquez sur **Exporter pour l'original…**
2. Sous **Remplacer aussi en escarmouche**, choisissez :
   - **Aucun (« Charger une partie » seul) :** vous lancez la carte depuis l'écran « Charger une partie » de l'original ;
   - **une des cartes d'escarmouche de l'original :** votre carte prend alors sa place dans la liste Escarmouche de l'original, sous le nom de cette carte. Prenez-en une qui a le même nombre de joueurs que la vôtre.
3. Cliquez sur **Exporter**. L'éditeur enregistre d'abord votre carte au format d'origine, puis écrit deux fichiers dans `saved\Export`, dans votre dossier utilisateur : `<name>.bcp` (la carte) et `<name>.sav` (le niveau).
4. Copiez `<name>.bcp` dans le dossier du jeu d'origine, à côté de son `data.bcp`, et `<name>.sav` dans son dossier `saved\Save_Games`.

Pour rétablir une carte d'escarmouche remplacée, retirez le fichier `.bcp` du dossier de l'original.

**Ce que voit l'original :** des hauteurs en paliers entiers (vos collines légèrement arrondies vers le bas), les 63 premiers lacs, ainsi que votre sol, vos objets, vos joueurs, vos zones et vos alias. Il ne connaît ni tracé des eaux, ni cascades, ni régions de mer, ni régions de la chronologie.
