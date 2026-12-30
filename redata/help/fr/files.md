---
title: Fichiers et dossiers
order: 3
translation-of: 436a4a06c693
---

# Fichiers et dossiers <!-- #files-and-folders -->

wkbai utilise trois dossiers. Il lit celui du jeu, garde ses paramètres dans le sien et écrit tout le reste dans un dossier qui vous est propre.

## Le dossier du jeu <!-- #the-games-folder -->

Le dossier de votre *Warrior Kings: Battles*, avec son fichier `data.bcp`. wkbai ne fait qu'y lire et n'y écrit jamais. Le paramètre correspondant est `gamePath` ([installer wkbai](install.md#when-wkbai-cant-find-the-game)).

Les archives (`.bcp`) placées à côté de `data.bcp` et le dossier `data` du jeu sont lus comme des mods, comme dans le jeu d'origine ([l'écran Mods](ui/frontend/mods.md)). Les sauvegardes du dossier `saved` du jeu peuvent aussi être chargées.

## Le dossier de wkbai <!-- #wkbais-folder -->

Le dossier où wkbai est installé, normalement `%LOCALAPPDATA%\Programs\wkbai`, ou celui où vous l'avez décompressé (à proprement parler, le dossier depuis lequel wkbai est lancé) :

- **`wkconfig.json` :** tous vos paramètres, touches comprises ([paramètres sans menu](options/config-file.md)).
- **`mods` :** vos dossiers de mods, chacun avec son `mod.json`. Le paramètre `modsPath` peut désigner un autre dossier.
- **`redata` :** les menus de wkbai, les scripts de l'interface, les IA Lua et cette aide. N'y touchez pas : une mise à jour le remplace.

## Votre dossier personnel <!-- #your-own-folder -->

`%APPDATA%\wkbai` : tapez cela dans la barre d'adresse de l'Explorateur Windows pour l'ouvrir. Tout ce que wkbai écrit va là :

| Dossier ou fichier | Ce qu'il contient |
|---|---|
| `saved\Save_Games` | vos sauvegardes ([Sauvegarder sous](ui/frontend/save.md)) |
| `saved\Recordings` | les parties enregistrées, un dossier par partie ([sauvegardes et enregistrements](mechanics/saves-and-replays.md)) |
| `saved\Campaigns` | vos campagnes ([Campagne](ui/frontend/campaign.md)), et les campagnes de votre création, chacune dans son dossier (`saved\Campaigns\<id>\campaign.json`, [créer des campagnes et des missions](mechanics/campaigns-and-missions.md)) |
| `saved\Armies` | les armées du mode Valhalla que vous avez sauvegardées ([Composition des armées](ui/frontend/skirmish/army.md)) |
| `saved\Warrior Kings Game Set\AI Generals` | les généraux IA que vous avez créés ([Éditeur de généraux IA](ui/frontend/general-editor.md)) |
| `saved\Unlocked Levels.txt` | les niveaux débloqués par une campagne |
| `saved`, autres dossiers | les cartes créées dans l'éditeur de cartes et les fichiers qui remplacent ceux du jeu (voir plus bas) |
| `crashes` | les rapports d'erreur ([dépannage](troubleshooting.md#when-wkbai-crashes)) |
| `shadercache` | les shaders préparés pour votre carte graphique ; vous pouvez le supprimer, wkbai les refait |
| `farlandcache` | le pays au-delà du bord de la carte, gardé sur le disque ([Étendre la carte](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)) ; vous pouvez le supprimer |
| `mapcache` | l'eau, les côtes et les zones inondables de chaque carte, calculées une fois puis conservées pour que la carte se charge plus vite ensuite ; 512 Mo au plus, les cartes non jouées depuis 90 jours sont retirées ; vous pouvez le supprimer, wkbai le refait (`"mapDataCache": false` dans `wkconfig.json` le désactive) |
| `help\shots` | les captures d'écran montrées par cette aide, une fois prises |
| `HostMods` | les mods envoyés par l'hôte d'une partie multijoueur, pour cette partie seulement ; wkbai les supprime ensuite |
| `chronicles` | les chronologies que vous avez exportées en Markdown ou en pages web ([Exporter](ui/hud/chronicle.md#export)) |
| `exported` | les modèles exportés pour la création de mods ([mods](mechanics/mods.md#replacing-models-and-textures)) |
| `plugins` | vos propres modules de mise en relation et de mise à l'échelle, si vous en avez (les fichiers d'AMD pour [FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4) vont en revanche dans `plugins\fsr4`, dans le dossier de wkbai) |
| `agent` | les images prises par un programme qui joue grâce au [contrôle par agent](options/agent-control.md) |
| `matchmaking.json` | l'identifiant de cet ordinateur pour la mise en relation en ligne |

**Un fichier de `saved` remplace le fichier du jeu qui a le même chemin,** quand ni le jeu ni un mod ne le contient. Les mods s'en servent aussi.

**Un autre emplacement :** le paramètre `userPath` de `wkconfig.json` déplace votre dossier personnel, par exemple `"userPath": "D:\\wkbai-files",`. wkbai utilise alors ce dossier et ne regarde plus dans `%APPDATA%\wkbai`.

**Depuis wkbre2 :** wkbai s'appelait autrefois wkbre2. Au premier lancement, wkbai copie un ancien dossier `%APPDATA%\wkbre2` dans `%APPDATA%\wkbai`. L'ancien dossier reste tel quel.

## Faire une copie de sécurité <!-- #backing-up -->

Pour mettre vos parties à l'abri, copiez le dossier `saved` de votre dossier personnel et le fichier `wkconfig.json` du dossier de wkbai. Rien d'autre n'a besoin d'être copié : les autres dossiers se recréent d'eux-mêmes.
