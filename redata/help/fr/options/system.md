---
title: Système
order: 50
translation-of: d8e0cf03733d
---

# Système <!-- #system -->

La langue, la fenêtre, l'interface graphique du système et la taille de l'interface du jeu.

![La page Système](shot:options-system)

## Moteur de rendu <!-- #renderer -->

L'interface graphique avec laquelle wkbai dessine : **Direct3D 12** (par défaut) ou **Vulkan**. Les deux donnent la même image ; essayez l'autre si l'une pose des problèmes avec votre pilote graphique. Prend effet après un redémarrage.

## Langue <!-- #language -->

La langue des menus, des panneaux et des messages de wkbai, chacune écrite sous son propre nom. Un clic passe à la suivante, et l'effet est immédiat. Seules les langues fournies avec votre wkbai apparaissent ici.

- **Les textes du jeu d'origine** (noms, infobulles, messages) sont traduits eux aussi quand votre exemplaire du jeu est en anglais. Les textes d'un exemplaire dans une autre langue, et ceux des mods, restent tels quels.
- **La [chronologie](../ui/hud/chronicle.md#timeline)**, son export, les annonces, le journal des événements des enregistrements, les noms des généraux IA et [les noms, l'âge et les victimes](../mechanics/unit-history.md) des unités suivent aussi la langue.
- **« Incomplète : certaines parties sont en anglais » :** certains textes n'ont pas encore de traduction et s'affichent en anglais.
- **« Traduit par une machine » :** personne n'a encore vérifié certaines des traductions. Le fichier `redata\lang\TRANSLATING.md` dans le dossier de wkbai explique comment aider.
- **En multijoueur**, chaque joueur a sa propre langue. Ce que les joueurs écrivent dans la discussion reste tel qu'ils l'ont écrit.

Lors d'une nouvelle installation, wkbai [choisit la langue ou la demande](../install.md#the-language). Ensuite, elle ne change que si vous la changez, pas avec une mise à jour. Les paramètres d'un wkbai plus ancien, d'avant les langues, restent en anglais jusqu'à ce que vous en choisissiez une autre.

Cette aide a son propre choix, la [langue de l'aide](../using-help.md#the-help-window).

## Mode d'affichage <!-- #display-mode -->

- **Fenêtré** (par défaut) : une fenêtre que vous pouvez déplacer et redimensionner.
- **Plein écran sans bordure :** une fenêtre sans cadre de la taille du bureau ; on passe vite à d'autres programmes.
- **Plein écran :** l'écran est réservé au jeu, à la résolution du bureau.

Prend effet aussitôt.

## V-sync <!-- #v-sync -->

Activé (par défaut) : chaque image attend l'écran ; l'image ne se déchire donc jamais, et le jeu ne dépasse pas la fréquence de rafraîchissement de l'écran. Désactivé : les images sortent aussi vite qu'elles sont calculées ; utile pour mesurer la vitesse, mais l'image peut se déchirer.

## Limite d'images par seconde <!-- #frame-rate-limit -->

**Désactivé** (par défaut) : le jeu dessine autant d'images par seconde que le permettent la V-sync et votre ordinateur. **30** à **240** : au plus ce nombre. Une limite plus basse garde la carte graphique plus fraîche et plus silencieuse et économise de l'énergie, par exemple sur un portable. Si la V-sync est activée elle aussi, c'est la plus basse des deux limites qui compte. Prend effet aussitôt.

`"fpsLimit"` dans wkconfig.json accepte n'importe quelle valeur de 10 à 1000, et 0 pour aucune limite. Le test de performances des options tourne sans la limite.

## Afficher les i/s <!-- #show-fps -->

Désactivé par défaut. Activé : les images par seconde et les durées d'image s'affichent dans le coin supérieur gauche.

## Pleine résolution de l'écran (haute densité) <!-- #full-display-resolution-high-dpi -->

Désactivé par défaut. Sur un écran que Windows agrandit (125 %, 150 % et ainsi de suite) :

- **Désactivé :** Windows étire la fenêtre de wkbai ; le jeu dessine donc à la résolution inférieure et paraît plus flou.
- **Activé :** le jeu dessine à la vraie résolution de l'écran, et c'est l'interface qui est agrandie (voir Taille de l'interface).

Prend effet après un redémarrage.

## Taille de l'interface <!-- #interface-size -->

La taille à laquelle est dessinée l'interface en jeu (panneaux, boutons, texte) : **Automatique** (par défaut), ou **100 %** à **200 %**. Automatique correspond à l'échelle de l'écran si « Pleine résolution de l'écran » est activé, sinon à 100 %. Les menus suivent toujours la hauteur de la fenêtre. Prend effet après un redémarrage.

## Chercher les nouvelles versions une fois par jour <!-- #look-for-new-versions-once-a-day -->

Désactivé tant que vous n'avez pas dit oui : wkbai pose la question une fois, avant le menu principal. Activé : une fois par jour, quand le menu principal s'affiche, wkbai lit sur GitHub un petit fichier qui indique la version la plus récente. Si la vôtre est plus ancienne, le menu principal [vous le dit](../ui/frontend/main.md#new-versions).

- **Rien n'est téléchargé ni installé.** Vous prenez vous-même la nouvelle version sur sa page.
- **Ce que voit GitHub :** l'adresse IP de votre ordinateur et le nom « wkbai », rien d'autre sur vous.
- **Sans connexion**, il ne se passe rien, et wkbai réessaie au démarrage suivant.
- **Grisé :** votre wkbai a été livré sans cette fonction, par exemple par Nexus Mods, dont les règles ne l'autorisent pas sans accord. Il ne pose alors jamais la question et ne cherche jamais.

> wkbai : tous ces paramètres sont propres à wkbai.
