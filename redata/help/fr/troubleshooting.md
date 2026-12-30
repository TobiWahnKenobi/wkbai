---
title: Dépannage
order: 910
translation-of: ecdfc1ca4ff0
---

# Dépannage <!-- #troubleshooting -->

Que faire quand wkbai ne démarre pas, s'affiche mal, tourne lentement ou plante.

## wkbai ne démarre pas <!-- #wkbai-doesnt-start -->

- **Le fichier « data.bcp » est introuvable :** wkbai ne sait pas où se trouve le jeu. Indiquez `gamePath` dans `wkconfig.json` ([installer wkbai](install.md#when-wkbai-cant-find-the-game)).
- **« Le fichier de paramètres wkconfig.json est illisible » :** le fichier de paramètres contient une erreur, souvent une virgule, un guillemet ou une accolade qui manque après une modification. Le message dit où. Corrigez-la, ou supprimez `wkconfig.json` : wkbai démarre alors avec ses paramètres par défaut et écrit un nouveau fichier. Vous perdez vos paramètres et vos touches, et wkbai recherche à nouveau le jeu.
- **Il se ferme aussitôt, sans message :** consultez le [journal](#the-log) dans sa fenêtre de texte et vérifiez, comme ci-dessus, que `wkconfig.json` ne contient pas d'erreur.
- **Il démarre sur la mauvaise carte graphique,** ou ne démarre plus depuis que vous avez changé le [Moteur de rendu](options/system.md#renderer) : ouvrez `wkconfig.json`, réglez `"diligentBackend": "d3d12"` (ou `"vulkan"`) pour choisir le moteur de rendu, et `adapterIndex` pour choisir la carte ([paramètres sans menu](options/config-file.md#adapterindex)).

## Problèmes d'affichage <!-- #graphics-problems -->

- **« Carte graphique perdue » :** la carte graphique a cessé de répondre (redémarrage du pilote ou blocage de la carte) et wkbai ne peut plus rien afficher ; il le signale donc et se ferme au lieu de planter. Le journal donne la raison indiquée par Windows. Si cela se reproduit, baissez les paramètres graphiques ou mettez à jour le pilote graphique. (Direct3D 12.)
- **Des ennuis avec l'un des moteurs de rendu** (zones noires, scintillement, plantage au chargement d'une carte) : passez de Direct3D 12 à Vulkan ou inversement dans [Options > Système](options/system.md#renderer) et redémarrez. Mettez aussi à jour votre pilote graphique.
- **Textures du sol noires ou fausses :** wkbai prend peut-être le jeu pour le premier *Warrior Kings*. Mettez `"gameVersion": 2` dans `wkconfig.json` ([gameVersion](options/config-file.md#gameversion)).
- **Une image floue sur un écran à haute résolution :** activez [Pleine résolution de l'écran (haute densité)](options/system.md#full-display-resolution-high-dpi), et réglez la [Taille de l'interface](options/system.md#interface-size) si l'interface est ensuite trop petite.
- **Des images déchirées :** activez [V-sync](options/system.md#v-sync).
- **Quelque chose n'a pas le même aspect que dans l'original :** avec [enhancedGraphics](options/config-file.md#enhancedgraphics) sur `false`, le jeu s'affiche comme l'original, sans les effets de wkbai.

## Le jeu est lent <!-- #the-game-runs-slowly -->

- Activez [Afficher les i/s](options/system.md#show-fps) pour voir la fréquence d'images.
- Baissez d'abord les réglages graphiques les plus coûteux : [sur un ordinateur moins puissant](options/graphics/index.md#on-a-slower-computer) les donne dans l'ordre. C'est la [mise à l'échelle](options/graphics/anti-aliasing.md#upscaling-amd-fsr) qui rapporte le plus pour le moins de perte.
- **Le premier lancement et le premier chargement d'une carte sont lents :** wkbai prépare ses shaders pour votre carte graphique une fois, puis de nouveau après une mise à jour du pilote ou une nouvelle version de wkbai ; avec l'eau sur Ultra, cela peut prendre plusieurs minutes. Les lancements suivants sont bien plus rapides.
- **Une carte met longtemps à se charger :** [Étendre la carte](options/graphics/terrain-grass.md#extend-map) construit le pays au-delà du bord de la carte, ce qui peut prendre environ 12 secondes sur Ultra. [Garder le lointain sur le disque](options/graphics/terrain-grass.md#keep-the-far-land-on-disk) accélère le chargement suivant de la même carte.
- **Le jeu lui-même tourne au ralenti** (les unités se déplacent lentement, la ligne de vitesse affiche moins que la vitesse choisie) : l'ordinateur ne suit pas la simulation. C'est rare, même à huit joueurs ; moins de généraux IA, cela aide.

## Quand wkbai plante <!-- #when-wkbai-crashes -->

wkbai écrit un rapport d'erreur et vous dit où il se trouve : un fichier `crash-<date>-<time>.dmp` dans le dossier `crashes` de votre dossier personnel, `%APPDATA%\wkbai\crashes` ([fichiers et dossiers](files.md#your-own-folder)).

Pour signaler un plantage :

1. Notez ce que vous faisiez : la carte, l'écran, le dernier ordre.
2. Joignez le fichier `.dmp` et le [journal](#the-log).
3. Envoyez-les au projet wkbai ; `SOURCE.txt`, à côté de `wkbai.exe`, dit où le trouver.

Le rapport contient l'état du programme au moment du plantage, à l'intention du débogueur d'un programmeur. Il ne contient aucun fichier du jeu.

## Le journal <!-- #the-log -->

La fenêtre de texte qui s'ouvre avec wkbai montre son journal : ce qu'il charge, le dossier du jeu et les mods qu'il utilise, les messages de la mise en relation et les erreurs. Fermer cette fenêtre ferme wkbai.

Pour garder tout le journal dans un fichier, lancez wkbai depuis une invite de commandes ouverte dans son dossier :

```
wkbai.exe > wkbai-log.txt
```

Le journal va alors dans `wkbai-log.txt` au lieu de la fenêtre, jusqu'au moment d'un éventuel plantage.

## Autres problèmes <!-- #other-problems -->

- **Un mod pose problème :** désactivez-le dans l'[écran Mods](ui/frontend/mods.md), ou revenez à l'**Ordre d'origine**.
- **Les touches ne font pas ce qu'elles devraient :** [Tout remettre par défaut](options/controls/keyboard.md#reset-all-to-defaults), dans la page Clavier.
- **Vous ne pouvez ni cliquer ni déplacer la caméra pendant une scène de campagne :** le niveau a verrouillé l'interface pour sa scène ([quand l'interface est verrouillée](ui/hud/index.md#when-the-interface-is-locked)). Le bouton de sa fenêtre vous la rend ; Échap ouvre toujours le menu.
- **Les invités ne peuvent pas rejoindre votre partie :** une partie hébergée utilise le port réseau 1234, en UDP ([hostPort](options/config-file.md#hostport)). Votre pare-feu doit laisser passer wkbai. Par Internet et sans service de mise en relation, le port doit atteindre votre ordinateur, ce qui peut obliger à le rediriger sur votre routeur. Voir [Multijoueur](ui/frontend/multiplayer/index.md) et les options [En ligne](options/online.md).
- **Un invité disparaît du salon :** l'hôte voit seulement que la connexion de l'invité a pris fin. Le [journal](#the-log) sur l'ordinateur de l'invité dit pourquoi, dans une ligne qui commence par `Lobby: left it:` (le bouton Retour, la carte de l'hôte non téléchargée, invité refusé).
- **L'aide montre des cadres au lieu des captures d'écran :** elles n'ont pas encore été prises sur votre ordinateur ([utiliser l'aide](using-help.md#the-help-window)).
