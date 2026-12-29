---
title: Créer des campagnes et des missions
order: 235
translation-of: 2483cbc6a02a
---

# Créer des campagnes et des missions <!-- #making-campaigns-and-missions -->

Dans wkbai, une campagne est un fichier, `campaign.json`, et les objectifs, les déclencheurs, les fenêtres de texte et les trajets de caméra d'une mission peuvent aussi tenir dans un fichier, `mission.json`. Tous deux sont du texte brut : une campagne se fait donc sans les outils d'origine et se livre dans un [mod](mods.md). L'écran de campagne énumère toutes les campagnes qu'il trouve, Kingmaker en tête ([l'écran de campagne](help:ui/frontend/campaign)).

## campaign.json <!-- #campaignjson -->

Une campagne est le fichier `Campaigns\<id>\campaign.json`, où `<id>` est le nom de la campagne. Il est lu dans un mod (format 3, [mods](mods.md#mod-format-3)), dans `saved\Campaigns\<id>\` de votre [dossier utilisateur](../files.md#your-own-folder), ou dans les données du jeu.

- **Kingmaker** est convertie à partir du fichier d'origine `Campaigns\Kingmaker.cam` à son chargement : rien du jeu n'est donc copié, et elle se joue exactement comme avant, avec les mêmes provinces, les mêmes voisinages, les mêmes généraux et le même tirage. Un `Kingmaker\campaign.json` dans un mod ou dans `saved` remplace la conversion, ce qui permet à un mod de modifier Kingmaker.
- **Son type :** `conquest` (une carte de provinces voisines, comme Kingmaker), `chapters` (les nœuds à la suite) ou `branching` (la façon dont un nœud est gagné décide de la suite ; voir plus bas).
- **La campagne :** son nom, l'image de la carte de campagne (sans image, la carte est un simple panneau avec les repères et les noms des nœuds), l'histoire montrée au début, les options de départ (les ressources et les progrès de départ de Kingmaker, ou un départ fixe), le premier nœud, la possibilité ou non de rejouer les nœuds gagnés, et ce qui passe d'un nœud au suivant (les éléments conservés : tous, aucun ou une liste).
- **Un calendrier :** une année et une saison de départ, qui avancent d'une saison, d'une année ou de plusieurs saisons à chaque nœud gagné. La date est gardée dans la campagne, et sa saison est celle où commence le nœud.
- **L'environnement :** jour et nuit, saisons, météo, latitude et climat, sous la même forme que l'`environment` d'un [dossier de carte](../ui/editor/map-format.md), pour toute la campagne et pour chaque nœud. Une campagne qui n'en définit pas se joue comme Kingmaker, avec tout cela désactivé.
- **Un nœud** est une bataille : son niveau, son nom, son bonus et le texte de son histoire, sa région sur la carte et son repère, ses voisins, les nœuds à gagner avant lui (`requires`), les nœuds qu'il ouvre (`unlocks`) et le niveau de chaque général IA (Conscrit, Vétéran, Élite ; [adversaires IA](ai-opponents.md)). Les généraux de l'histoire peuvent être placés sur des nœuds choisis ; les autres sont tirés par niveau de la graine de la campagne.
- **Le texte** est écrit dans le fichier, ou donné comme clé d'une ligne des textes du jeu (`Languages\Language.txt`, ou les ajouts d'un mod).
- Un nœud est gagné quand son script appelle `CONQUER_LEVEL`. La campagne garde alors le nœud, les éléments conservés et la nouvelle date. Un nœud rejoué ne change rien.

## Campagnes à embranchements <!-- #branching-campaigns -->

Dans une campagne à embranchements (`campaign.json` version 2), la façon dont un nœud est gagné décide du suivant.

- **Issues :** une mission se gagne avec une issue nommée, par exemple `spared` ou `razed`. Chaque issue d'un nœud désigne les nœuds suivants, les indicateurs qu'elle modifie et son propre épilogue ; `*` vaut pour toute autre issue. Le nœud suivant peut aussi dépendre d'indicateurs.
- **La fin :** quand l'issue avec laquelle un nœud a été gagné ne mène nulle part, cette branche est terminée, et la carte de campagne annonce que la campagne est arrivée à sa fin.
- **Prologue et épilogue :** une campagne, comme chaque nœud, peut avoir des étapes jouées avant (prologue) ou après sa première victoire (épilogue). Une étape est un texte dans un cadre avec OK, une vidéo (lue comme la vidéo d'introduction) ou un **niveau cinématique** : un niveau joué avec sa propre mission, qui ne fait rien gagner ; la carte de campagne reprend quand il se termine, et le quitter depuis le menu le passe.

## Issues et indicateurs <!-- #outcomes-and-flags -->

Les indicateurs sont des nombres nommés qui passent d'une mission à l'autre, par exemple pour retenir si vous avez fait preuve de clémence. La partie d'un nœud commence avec les indicateurs de la campagne ; son script les lit et les modifie. Quand le nœud est gagné, les indicateurs de la partie et ceux de l'issue sont gardés dans la campagne, avec l'issue elle-même. Un indicateur jamais défini vaut 0. Comme pour les éléments conservés, un nœud rejoué ne change rien.

## mission.json <!-- #missionjson -->

Un nœud peut désigner un `mission.json` (un nom seul se trouve dans le dossier de la campagne). Il contient :

- **Des objectifs**, chacun avec son texte et un repère sur la minicarte, affichés, grisés ou cachés, et marqués comme remplis.
- **Des déclencheurs**, vérifiés à chaque seconde de temps de jeu : au début, au bout de quelques secondes, selon un indicateur, selon un élément d'un joueur, selon les unités d'un joueur près d'un lieu, quand les objets d'un alias ont disparu, quand un objectif ou un autre déclencheur est rempli, et toute combinaison de ces conditions (toutes, l'une d'elles, négation). Un déclencheur agit une fois, ou à chaque seconde où il est vrai, et peut être désactivé au départ.
- **Des actions :** objectifs et repères, fenêtres de texte d'une ou plusieurs pages (avec jusqu'à 4 boutons, chacun avec ses propres actions, pour offrir un choix), indicateurs et éléments fixés ou augmentés, trajets de caméra, cinématiques, déclencheurs activés et désactivés, actions quelques secondes plus tard, victoire avec une issue, défaite, blocage du temps et de l'interface.
- **Des trajets de caméra** faits de positions clés, chacune avec l'endroit où se trouve la caméra, celui qu'elle regarde et le nombre de secondes pour y arriver.
- **Des cinématiques** (le prologue, l'épilogue ou n'importe quelle action) : l'interface est masquée et le temps suspendu pendant qu'un trajet de caméra se joue et qu'une fenêtre de texte s'affiche ; elles se terminent par OK, par un bouton ou à la fin du trajet.
- **Des paramètres :** un bloc d'environnement, appliqué après ceux de la campagne et du nœud.

wkbai transforme une mission en script ordinaire des données du jeu au début de son nœud ; elle fonctionne donc comme les missions d'origine : la [fenêtre des objectifs](help:ui/hud/objectives), les fenêtres de texte, les trajets de caméra et le blocage du temps. Une partie sauvegardée pendant une mission garde la mission, qui reprend donc après le chargement ; il en va de même des enregistrements.

## Nouveaux mots de script <!-- #new-script-words -->

Les scripts des données du jeu, ceux d'une mission compris, disposent de quatre nouveaux mots :

| Mot | Type | Ce qu'il fait |
|---|---|---|
| `CONQUER_LEVEL "<outcome>"` | action | gagne le niveau, comme le `CONQUER_LEVEL` d'origine, avec une issue pour une campagne à embranchements (sans issue, comme avant) |
| `SET_CAMPAIGN_FLAG "<name>" <value>` | action | fixe un indicateur de campagne |
| `CAMPAIGN_FLAG "<name>"` | valeur | un indicateur de campagne, 0 s'il n'a jamais été défini |
| `UNITS_NEAR_POSITION <players> <position> <radius>` | valeur | combien de personnages des joueurs se trouvent dans ce rayon en mètres autour du lieu |

## Vérifier et convertir <!-- #checking-and-converting -->

Depuis une invite de commandes dans le dossier de wkbai :

- `wkbai --campaign check <id>` charge une campagne et dit ce qui n'y va pas ; `wkbai --campaign list` énumère les campagnes trouvées et leur provenance.
- `wkbai --campaign convert` écrit la conversion de Kingmaker dans `exported\Campaigns\Kingmaker\campaign.json` de votre dossier utilisateur, comme point de départ pour la vôtre.
- `wkbai --mission check <mission.json>` vérifie une mission ; `wkbai --mission compile <mission.json>` écrit son script de données du jeu dans `exported\Missions`.

Un fichier erroné est refusé avec la raison, de même qu'une version du format plus récente que celle que lit votre wkbai.

## L'exemple : Jarl's Ford <!-- #the-sample-jarls-ford -->

Le code source de wkbai (pas le jeu installé) contient une campagne d'exemple, `samples\JarlsFord` : un mod de format 3. Copiez le dossier dans votre dossier de mods, et l'écran de campagne propose « Jarl's Ford » à côté de Kingmaker. Elle se joue sur la carte d'origine Quatre pics (4 Peaks) : elle ne contient donc rien du jeu, et tout son texte se trouve dans ses propres fichiers.

- Quatre nœuds : le gué, puis la grande salle ou la poursuite, puis la couronne.
- Le gué a un prologue en texte et un niveau cinématique (la caméra tourne autour du gué). Il se termine par un choix : épargner le jarl (l'indicateur `mercy` passe à 1 et la grande salle vient ensuite) ou brûler sa grande salle (la poursuite vient ensuite), chacun avec son propre épilogue.
- La grande salle lit l'indicateur : si vous avez été clément, les hommes du jarl apportent de l'or et de la nourriture. La couronne, au bout des deux branches, le relit pour ses derniers mots.

> wkbai : les campagnes d'origine sont des fichiers `.cam` et leurs missions ne sont que des scripts des données du jeu ; campaign.json, mission.json, les embranchements, les indicateurs et les quatre mots de script sont propres à wkbai.
