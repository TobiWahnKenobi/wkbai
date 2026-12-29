---
title: Mods
order: 230
translation-of: dc624d97d3bb
---

# Mods <!-- #mods -->

Un mod complète ou remplace les fichiers du jeu. wkbai lit les règles dans les données du jeu : un mod peut donc changer presque toutes les règles de ces pages. Comment activer et désactiver des mods est expliqué dans [l'écran Mods](help:ui/frontend/mods).

## Ce qu'un mod peut changer <!-- #what-a-mod-can-change -->

| Type | Ce qu'il change |
|---|---|
| **Les données du jeu** (`Warrior Kings Game Set\*.cpp`, `.gsf`) | les règles : unités, bâtiments, coûts, points de vie, dégâts, recherche, entretien, allégeance, victoire, scripts de l'IA |
| **Cartes et niveaux** | nouvelles cartes, niveaux de campagne, scénarios ; aussi les [dossiers de carte](../ui/editor/map-format.md) propres à wkbai dans le dossier `Maps` du mod |
| **Modèles, textures, sons, musique** | l'aspect et le son des choses (wkbai accepte aussi des textures `.png`, `.dds` et `.ktx2` de toute taille à la place des originales) |
| **Scripts Lua** | les menus et l'interface en jeu ; nouvelles entrées de menu et nouveaux écrans |
| **Campagnes** (`Campaigns\<id>\campaign.json`, format 3) | nouvelles campagnes à côté de Kingmaker, ou Kingmaker modifiée ([créer des campagnes et des missions](campaigns-and-missions.md)) |
| **Textes** (`Languages\Add\<name>.txt`, format 3) | nouvelles lignes des textes du jeu, ou lignes modifiées, par clé (plus bas) |
| **IA Lua** (`LuaAI\<name>.lua`) | nouveaux joueurs de l'ordinateur, choisis pour chaque position dans le salon ([adversaires IA](ai-opponents.md)) |

- Un mod ne livre que ses propres fichiers. Un fichier qui a le même chemin qu'un fichier du jeu le remplace.
- Les tableaux de coûts et de points de vie de l'aide lisent les données du jeu chargées : ils montrent donc les nombres du mod.
- **Les corrections de wkbai aux données du jeu** se trouvent dans un dossier de correctifs (`Warrior Kings Game Set\wkbai patches`), chargé après les données du jeu. Un mod peut remplacer un correctif par sa propre copie, ou ajouter les siens. Les correctifs actuels réparent la fin de partie du Roi de la colline (King of the Hill), font que la foudre égratigne seulement les bâtiments, ajoutent le bonus d'artisanat d'hiver et laissent la neige sur un toit protéger un bâtiment du feu (`Snow and Fire.cpp`, [pluie et neige sur les bâtiments en feu](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- WKB.exe connaît quelques dizaines de mots-clés de script qu'aucun script livré n'utilise. wkbai les prend tous en charge : les mods écrits pour l'original qui s'en servent fonctionnent donc.

## Remplacer des modèles et des textures <!-- #replacing-models-and-textures -->

wkbai lit davantage de types de modèles et de textures que l'original : un mod peut donc apporter de nouveaux graphismes sans les vieux outils du jeu.

- **Modèles glTF :** un fichier `X.glb` ou `X.gltf` à côté d'un modèle du jeu `X.mesh3`, au même chemin, est dessiné à sa place. Il peut se trouver dans un mod, ou dans le dossier `saved` de [votre propre dossier](../files.md#your-own-folder). Un modèle glTF a au plus 65 535 sommets et pas d'animation propre, et il garde les points d'attache du modèle d'origine (drapeaux, fumée, endroit où apparaissent les nouvelles unités).
- **Exporter les modèles du jeu :** `"exportGltf": ["Warrior Kings Game Set\\Buildings\\Manor"]` dans `wkconfig.json` écrit chaque modèle de ce dossier et de ses sous-dossiers (ou un seul `.mesh3` qui y est nommé) sous forme de fichier `.glb` dans le dossier `exported` de votre propre dossier, à son propre chemin. wkbai se ferme ensuite. Retirez le réglage après coup. Modifiez un modèle exporté et placez-le dans `saved` au même chemin pour l'essayer, par exemple `saved\Warrior Kings Game Set\Buildings\Manor\Fully Built\DEFAULT.glb`.
- **Textures de matériau :** à côté d'une texture `T.tga`, les fichiers `T_albedo`, `T_normal`, `T_orm` (occlusion ambiante, rugosité et métal) et `T_emissive` (lumière propre, comme des fenêtres éclairées), chacun en `.png`, `.tga`, `.dds` ou `.ktx2`, donnent au rendu amélioré plus de détails pour tous les modèles qui utilisent cette texture. C'est avec [Reflets brillants des modèles](../options/graphics/models.md#model-highlights) activé qu'on les voit le mieux. Une texture `T_height` ajoute du relief ([relief par parallaxe](../options/graphics/models.md#parallax-occlusion-mapping-models)).

Quand les règles d'un mod nomment une image de curseur que le mod ne fournit pas, wkbai utilise le curseur normal du jeu et l'indique dans son fichier journal.

## Textures de matériau pour le sol <!-- #material-maps-for-the-ground -->

Les images du sol (`Maps\Map_Textures\<name>`, chacune un atlas de 4 x 4 cellules) peuvent aussi avoir des textures de matériau, à côté de l'image de remplacement d'un mod dans le même dossier ; n'importe laquelle peut manquer :

- **`<name>_normal` :** les bosses de la surface sous forme de texture de normales (+z vers l'extérieur, convention DirectX). Sans elle, la texture de relief du jeu sert comme avant.
- **`<name>_orm` :** occlusion, rugosité et métal, pour que le sol accroche le soleil et le ciel comme les modèles. Sans elle, le sol est éclairé comme avant.
- **`<name>_height` :** le relief pour le [relief par parallaxe](../options/graphics/terrain-grass.md#parallax-occlusion-mapping-terrain) : le blanc est la surface, le noir se trouve 12 cm plus bas.

Les textures couvrent tout l'atlas dans la disposition de l'image, cellule pour cellule. Floutez et créez les mipmaps à l'intérieur de chaque cellule, jamais par-dessus son bord, car les cellules sont des images sans rapport entre elles. Elles sont lues comme données linéaires, pas en sRGB, et la texture de normales doit correspondre aux pentes de la texture de hauteur.

Les [transitions générées](../ui/editor/map-format.md#generated-transitions) du sol sont mélangées à partir des images telles qu'elles sont chargées, celles d'un mod comprises, et refaites au chargement suivant quand un mod change l'une d'elles. Pour les refaire toutes, supprimez `saved\Maps\Map_Textures\Generated` dans votre dossier utilisateur.

## Les niveaux qui nomment ce que les données du jeu n'ont pas <!-- #levels-that-name-what-the-game-set-lacks -->

Un niveau fait pour d'autres données du jeu, ou pour un mod qui n'est pas activé, peut donner à ses objets des ordres ou des tâches que vos données du jeu ne connaissent pas. wkbai le charge quand même :

- **Un ordre inconnu des données du jeu** est ignoré.
- **Une tâche inconnue** est remplacée par la tâche propre à l'ordre quand il y en a une, sinon ignorée.

Un ordre sans aucune tâche, que les données du jeu d'un mod pourraient définir, est refusé au moment où il est donné.

Chaque cas écrit dans le fichier journal du jeu (la fenêtre de console, voir [le journal](../troubleshooting.md#the-log)) une ligne qui commence par `WARNING:`, avec l'objet et le nom. Si une carte se comporte bizarrement, regardez d'abord là : c'est souvent le signe qu'un mod nécessaire à la carte est désactivé ([l'écran Mods](../ui/frontend/mods.md)).

## Ordre de chargement <!-- #load-order -->

- **Ordre d'origine** (par défaut) : comme dans le jeu d'origine, la copie la plus récente de chaque fichier l'emporte, quel que soit le mod ou l'archive qui la contient. Des mods comme WKB Plus comptent là-dessus.
- **Votre propre ordre :** déplacez un mod vers le haut ou le bas dans l'écran Mods ; les mods placés plus bas dans la liste l'emportent alors sur ceux du dessus.
- Le `mod.json` d'un mod peut nommer les mods dont il a besoin. Un mod manquant s'affiche en rouge ; le mod se charge quand même.

## Format de mod 3 <!-- #mod-format-3 -->

Le `mod.json` d'un mod indique pour quel format il est fait (`"wkbai": 3`). Le format 3 ajoute deux choses :

- **Campagnes :** `Campaigns\<id>\campaign.json` dans le mod, avec ses missions ([créer des campagnes et des missions](campaigns-and-missions.md)). L'écran Mods nomme les campagnes d'un mod, et l'écran de campagne les énumère.
- **Textes par clé :** un fichier `Languages\Add\<name>.txt`, écrit comme le `Language.txt` du jeu (`KEY "text"`), est fusionné avec les textes du jeu : les nouvelles clés sont ajoutées, et une clé que le jeu a déjà est remplacée. Donnez au fichier le nom de votre mod, car des fichiers du même nom se remplacent comme tout fichier du jeu. Un fichier entièrement valide en UTF-8 est lu en UTF-8, tout autre comme les textes propres au jeu.

Les mods de format 1 ou 2, ou sans format, se chargent comme avant. Un mod d'un format plus récent que celui que lit votre wkbai porte la mention « conçu pour un wkbai plus récent » et se charge quand même.

## Les mods en multijoueur <!-- #mods-in-multiplayer -->

Chaque ordinateur charge lui-même les données du jeu et la carte et, par défaut, calcule aussi toute la partie ([lockstep](multiplayer.md)) : les règles doivent donc concorder.

- **Les mods de règles** (scripts des données du jeu, cartes, niveaux et sauvegardes) doivent être les mêmes que ceux de l'hôte.
- **Les mods d'apparence** (modèles, textures, sons, scripts d'interface) sont libres : chaque joueur peut utiliser les siens.
- **Le choix de l'hôte** (paramètres du salon) : les mêmes règles que l'hôte (par défaut), l'hôte envoie ses mods de règles aux invités pour cette partie, aucun mod, ou seulement les mods de l'hôte. Un invité qui ne convient pas apprend pourquoi. Quand l'hôte envoie ses mods, un invité dont l'ordinateur ne peut pas écrire l'un d'eux (disque plein, par exemple) n'est pas admis avec la moitié d'entre eux : le refus du salon dit « Les mods de l'hôte sont inutilisables » et nomme le fichier. Les mods restés d'une partie précédente sont d'abord effacés.

![L'écran Mods avec deux mods activés](shot:mech-mods-screen)
