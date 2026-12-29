---
title: Mods
order: 80
translation-of: 20256ab7471d
---

# Mods <!-- #mods -->

Le gestionnaire de mods montre tous les mods que wkbai a trouvés ; vous pouvez activer ou désactiver chacun d'eux et choisir leur ordre.

![L'écran Mods avec quelques mods](shot:frontend-mods)

## D'où viennent les mods <!-- #where-mods-come-from -->

- **Archives :** les fichiers `.bcp` placés à côté du `data.bcp` du jeu, dans le dossier du jeu.
- **Dossiers :** le dossier `data\` du dossier du jeu, et chaque dossier de mod placé dans le dossier `mods` (le paramètre `modsPath` de `wkconfig.json` peut en désigner un autre, voir [paramètres sans menu](../../options/config-file.md#modspath)).
- Le `data.bcp` du jeu est toujours chargé en premier, sous tous les mods. La deuxième ligne de l'écran le rappelle.

## La liste des mods <!-- #the-list-of-mods -->

Une ligne par mod, avec son nom et sa version, et au-dessous sa description (ou le genre de mod dont il s'agit) et les campagnes qu'il apporte. Si un mod activé a un problème, celui-ci s'affiche en rouge sous son nom à la place. Quand la liste ne tient pas à l'écran, la molette la fait défiler.

## Activé et désactivé <!-- #on-and-off -->

Le premier bouton de chaque ligne met le mod sur **Activé** ou **Désactivé**. Un mod désactivé est grisé et n'est pas chargé.

## Monter et descendre <!-- #up-and-down -->

**Monter** et **Descendre** déplacent un mod dans la liste. Dès que vous en déplacez un, la liste devient votre propre ordre de chargement : un mod placé plus bas l'emporte sur ceux du dessus partout où ils changent le même fichier. La ligne en haut de l'écran indique l'ordre en vigueur.

## Appliquer <!-- #apply -->

Charge les mods tels que la liste les montre à présent. Le bouton s'éclaire dès que vous avez changé quelque chose. Rien ne prend effet tant que vous n'avez pas cliqué dessus.

## Ordre d'origine <!-- #original-order -->

Revient à la règle du jeu d'origine : chaque fichier provient de l'archive ou du dossier qui en a la copie la plus récente, quel que soit l'ordre de la liste. Le bouton n'est éclairé que si votre propre ordre est en vigueur ; cliquez ensuite sur Appliquer.

## Retour <!-- #back -->

Revient au [menu principal](main.md) sans appliquer les changements en attente. Échap fait de même.

## Conseils <!-- #tips -->

- Si deux mods se disputent le même fichier, placez plus bas celui qui doit l'emporter.
- En multijoueur, un mod qui change les règles du jeu doit correspondre à celui de l'hôte ; ceux qui ne changent que l'aspect ou les sons sont libres. C'est l'hôte qui décide à quel point il est strict, voir [les paramètres de l'hôte](multiplayer/host.md#mods).

> wkbai : le jeu d'origine n'a pas de gestionnaire de mods ; il lit simplement toutes les archives et le dossier `data`, et le fichier le plus récent l'emporte. wkbai conserve cette règle sous le nom d'« Ordre d'origine ».
