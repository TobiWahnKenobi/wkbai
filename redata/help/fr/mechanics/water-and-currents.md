---
title: Courant des rivières et nage
order: 105
translation-of: ede9609d5bc0
---

# Courant des rivières et nage <!-- #river-currents-and-swimming -->

> **wkbai.** Le courant des rivières est propre à wkbai ; dans l'original, l'eau ne fait qu'arrêter les unités ou les laisser passer à gué. Il va avec les saisons : le réglage **Courant des rivières** de l'[onglet Saisons et météo](../ui/frontend/skirmish/weather.md#river-currents) du salon (activé au départ) apparaît dès que Saisons et météo est activé. C'est l'hôte qui décide, et le jeu calcule le courant de la même façon pour tous les joueurs, quels que soient leurs réglages graphiques.

L'eau en mouvement pousse les unités qui s'y trouvent. Là où elle est profonde ou rapide, elle les blesse, et elles nagent vers la rive. Le courant est celui que vous voyez : les rivières suivent leur cours, plus vite sous la pluie et en crue. Une eau gelée n'a pas de courant.

## La profondeur de l'eau <!-- #how-deep-the-water-is -->

- **Peu profonde :** jusqu'à 0,75 m. Les unités continuent d'y marcher ; seule une eau rapide les pousse.
- **Normale :** de 0,75 à 1,5 m, la limite pour les unités terrestres.
- **Crue :** toute l'eau, et les terres inondées, tant que les rivières ont monté de 0,3 m ou plus ([inondations](seasons-weather.md#floods)).

## La vitesse de l'eau <!-- #how-fast-the-water-flows -->

- **Lente :** la plupart des eaux guéables par beau temps.
- **Normale :** les mêmes eaux sous la pluie et la forte pluie, qui les accélèrent d'autant plus qu'elles montent.
- **Rapide :** les passages les plus rapides d'une rivière sous la pluie et en crue.

L'auteur d'une carte peut aussi fixer la vitesse d'une rivière (voir [vitesses des cours d'eau](../ui/editor/water.md#waterway-speeds)) ; le temps l'accélère ensuite de la même façon.

## Effet <!-- #what-it-does -->

Une fois par seconde, chaque unité dans une eau en mouvement est poussée dans le sens du courant et peut perdre une partie de ses points de vie :

| Eau | Lente | Normale | Rapide |
|---|---|---|---|
| Peu profonde | rien | rien | poussée de 0,4 m par seconde |
| Normale | poussée de 0,5 m/s | poussée de 1 m/s, 0,5 % par seconde | poussée de 1,8 m/s, 1,5 % par seconde |
| Crue | poussée de 0,6 m/s, 3 % par seconde | poussée de 1,2 m/s, 3 % par seconde | poussée de 2 m/s, 3 % par seconde |

- 0,5 % par seconde tue une unité en 3 minutes environ, 1,5 % en une minute environ, 3 % en 30 secondes environ. Les morts-vivants perdent le double.
- Des terres inondées assez profondes pour noyer les unités les noient toujours comme avant ([inondations](seasons-weather.md#floods)) ; le courant n'y ajoute rien.

## Nager <!-- #swimming -->

- **Les unités s'en sortent à la nage.** Une unité emportée par l'eau nage à la moitié de sa vitesse, à laquelle s'ajoute le courant : elle continue vers sa destination, ou gagne la rive la plus proche si elle n'avait pas d'ordre. Une fois au sec, elle reprend sa route.
- **En eau peu profonde,** les unités ne perdent pas pied ; elles continuent de marcher.
- **Les formations, les bateaux et les bâtiments** ne sont pas emportés. Les membres d'une formation sont tout de même blessés.
- **Les nageurs sont dessinés à la surface de l'eau** avec des mouvements de nage : le corps penché en avant et la tête haute, les jambes qui battent et les bras qui tirent. Les unités en robe se penchent moins ; les unités montées nagent à plat, les jambes du cheval pédalant dans l'eau ; la horde hurlante s'enfonce jusqu'aux têtes. wkbai crée ces mouvements à partir de la marche de chaque unité (l'éclaireur a les siens dans les fichiers du jeu, et la nage propre au modèle d'un mod ou à un modèle HD est utilisée quand il y en a une).

## Ceux qui réagissent autrement <!-- #who-fares-differently -->

- **Les machines de guerre** (béliers, bombardes, trébuchets, mangonneaux, tours de siège, charrettes, ver de mort et autres) ne savent pas nager. Là où l'eau est assez profonde ou en crue pour les emporter, elles coulent et perdent 15 % par seconde, entraînées au tiers de la vitesse du courant pendant qu'elles sombrent. En eau peu profonde, elles ne sont qu'un peu entraînées.
- **Les créatures géantes** (le Béhémoth, les grands élémentaires, le démon araignée) dérivent avec le courant sans pouvoir s'en sortir à la nage, et sont blessées comme les autres.
- **L'Archange et Abaddon** marchent sur le fond de la rivière sans dommage : l'eau ne les emporte ni ne les blesse. Ils ne se noient plus non plus dans les inondations et ne passent plus au travers de la glace qui fond, que le courant soit activé ou non.

## Les chemins et l'IA <!-- #paths-and-the-ai -->

- **Les chemins** contournent l'eau dangereuse quand ils le peuvent : le trajet d'une unité terrestre évite l'eau qui l'emporterait ou la blesserait, d'autant plus qu'elle est dangereuse. Une rivière gelée n'a pas de courant : les chemins traversent donc sa glace tout droit.
- **Les généraux IA** font sortir leurs unités de l'eau qui les blesse, et leurs machines de guerre de l'eau qui les emporterait, vers la terre sèche la plus proche.

## Paramètres <!-- #settings -->

- **Courant des rivières** (salon) : sans lui, ou sans les saisons, rien de tout cela ne se produit.
- **Mouvements de nage :** `"madeSwimAnimations": false` dans `wkconfig.json` ([réglages sans menu](../options/config-file.md#madeswimanimations)) empêche wkbai de créer ces mouvements ; un nageur joue alors sa marche au ralenti.
