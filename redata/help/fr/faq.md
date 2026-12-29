---
title: Questions et réponses
order: 920
translation-of: aec137de788a
---

# Questions et réponses <!-- #questions-and-answers -->

De courtes réponses aux questions courantes, chacune avec un lien vers l'explication complète.

## Pour commencer <!-- #getting-started -->

**Ai-je besoin du jeu d'origine ?**
Oui. wkbai ne contient aucune partie de *Warrior Kings: Battles* ; il lit les fichiers de votre propre exemplaire ([installer wkbai](install.md)).

**wkbai modifie-t-il le dossier de mon jeu ?**
Non. Il ne fait qu'y lire. Les sauvegardes, les paramètres et tout le reste vont dans le dossier de wkbai et dans votre dossier personnel ([fichiers et dossiers](files.md)).

**Fonctionne-t-il sous Linux ou sur Mac ?**
Pas encore : pour l'instant, wkbai ne fonctionne que sous Windows 64 bits.

**Pourquoi le premier lancement est-il si long ?**
wkbai prépare une seule fois ses shaders pour votre carte graphique, puis les conserve. Les lancements suivants sont bien plus rapides ([dépannage](troubleshooting.md#the-game-runs-slowly)).

**Comment revenir aux paramètres par défaut ?**
Fermez wkbai et supprimez `wkconfig.json` dans son dossier. Vous perdez aussi vos touches, et wkbai recherche à nouveau le jeu ([dépannage](troubleshooting.md#wkbai-doesnt-start)).

## Jouer <!-- #playing -->

**Par où commencer ?**
Par [votre première escarmouche](getting-started.md) ou par les [didacticiels](ui/frontend/tutorial.md).

**Comment obtenir de l'aide sur un bouton ou une unité ?**
Placez le curseur dessus et appuyez sur F1, ou faites un clic droit et choisissez Aide ([utiliser l'aide](using-help.md)).

**Puis-je changer les touches ?**
Oui, toutes, avec deux touches par action ([Clavier](options/controls/keyboard.md)).

**Puis-je charger mes sauvegardes du jeu d'origine ?**
Oui. wkbai lit et écrit les sauvegardes au format de l'original ([sauvegardes et enregistrements](mechanics/saves-and-replays.md)).

**Puis-je poursuivre une campagne commencée dans le jeu d'origine ?**
Non. wkbai garde les campagnes dans ses propres fichiers et ne sait pas lire les profils de l'original ([Campagne](ui/frontend/campaign.md)).

**Pourquoi fait-il nuit ? Pourquoi mes champs sont-ils nus ?**
Vous avez activé le jour et la nuit ou les saisons dans l'[onglet « Saisons et météo »](ui/frontend/skirmish/weather.md) du salon. Au départ, ils sont désactivés. Voir [jour et nuit](mechanics/day-night.md) et [saisons et météo](mechanics/seasons-weather.md).

**Pourquoi mes paysans cessent-ils de travailler le soir ?**
Avec le jour et la nuit, ils peuvent dormir à l'intérieur la nuit, et les fermiers peuvent passer l'hiver au chaud ([les paysans la nuit et en hiver](mechanics/peasant-lodging.md)).

**Y a-t-il des codes de triche ?**
Pas ceux que l'original acceptait dans la discussion. En escarmouche, vous pouvez activer le [Mode triche](ui/frontend/skirmish/weather.md#cheat-mode), qui donne accès aux [outils de développement et de triche](controls/developer-tools.md). Il n'est jamais disponible en multijoueur.

**Puis-je accélérer ou ralentir le jeu ?**
Oui, avec + et − du pavé numérique : chaque pression double la vitesse ou la réduit de moitié ([barre du haut](ui/hud/top-bar.md)).

**Puis-je revoir une partie ?**
Activez « Enregistrer la partie » dans les paramètres du salon avant de commencer ; une fois la partie finie, ouvrez Charger une partie > Enregistrements ([sauvegardes et enregistrements](mechanics/saves-and-replays.md#recordings)).

## Adversaires et multijoueur <!-- #opponents-and-multiplayer -->

**Les généraux IA sont trop passifs, ou trop forts. Que puis-je changer ?**
Leur rang, l'option « IA agressive », l'IA des ministères ou une IA Lua, dans le salon ([adversaires IA](mechanics/ai-opponents.md)).

**Puis-je affronter des joueurs qui ont le jeu d'origine ?**
Non. wkbai a son propre jeu en réseau ; GameSpy, le service en ligne de l'original, n'existe plus ([Multijoueur](mechanics/multiplayer.md)).

**Comment jouer par Internet ?**
Hébergez une partie et donnez votre adresse à vos amis, ou utilisez un serveur de mise en relation ([Multijoueur](ui/frontend/multiplayer/index.md), [options en ligne](options/online.md), [héberger un serveur Nakama](multiplayer/nakama-server.md)).

## Les mods et l'aspect du jeu <!-- #mods-and-the-look -->

**Puis-je utiliser des mods comme WKB Plus ?**
Oui. wkbai les charge comme le fait l'original, et son écran Mods permet de les activer, de les désactiver et de choisir leur ordre ([Mods](ui/frontend/mods.md)).

**Peut-il ressembler à l'original ?**
Oui. Mettez `enhancedGraphics` sur `false` dans `wkconfig.json` ([paramètres sans menu](options/config-file.md#enhancedgraphics)), ou réglez les options graphiques sur leur niveau Original ([graphismes](options/graphics/index.md)).

**Mon ordinateur est lent. Que faut-il baisser ?**
[Sur un ordinateur moins puissant](options/graphics/index.md#on-a-slower-computer) énumère les réglages, en commençant par ceux qui aident le plus.

## Problèmes <!-- #problems -->

**wkbai a planté. Que faire ?**
Il a enregistré un rapport d'erreur et vous a dit où. Voir [quand wkbai plante](troubleshooting.md#when-wkbai-crashes).

**wkbai est-il fait par les créateurs du jeu ?**
Non. C'est un projet de fans indépendant, sans affiliation avec Black Cactus Games ni avec les ayants droit de *Warrior Kings* ([à propos de wkbai](about.md)).
