---
title: Brouillard de guerre et champ de vision
order: 120
translation-of: b353353108ee
---

# Brouillard de guerre et champ de vision <!-- #fog-of-war-and-sight -->

Vous ne voyez que ce que voient vos unités et vos bâtiments. Tout le reste de la carte est plus sombre, et les unités ennemies y sont cachées, sur la carte comme sur la minicarte.

## Ce qui est caché <!-- #what-is-hidden -->

- **Les unités ennemies** (avec leurs flèches et leurs tirs) hors de votre champ de vision ne sont pas affichées.
- **Les bâtiments ennemis** n'apparaissent qu'une fois que vous les avez vus, et ensuite **tels que vous les avez vus en dernier** : un bâtiment détruit hors de votre vue reste sur votre carte jusqu'à ce que vous regardiez de nouveau. Les bâtiments neutres qui font partie de la carte sont toujours affichés.
- **Les arbres** apparaissent tels que vous les avez vus en dernier (ci-dessous).
- **Le sol** lui-même est toujours dessiné, seulement plus sombre.
- **Les unités de vos alliés** sont toujours affichées, mais n'éclairent pas la carte pour vous s'ils ne partagent pas leur vision (ci-dessous).

## Les arbres <!-- #trees -->

Vous connaissez chaque arbre de la carte tel qu'il est au début. Ensuite, vous ne voyez un arbre changer que là où vous, ou un allié qui partage sa vision avec vous, pouvez le voir :

- **Abattu, épuisé ou retiré hors de votre vue :** il est encore dessiné debout, sur la carte et sur la minicarte, jusqu'à ce que vous revoyiez l'endroit.
- **Nouveau ou repoussé hors de votre vue :** il n'est pas affiché avant que vous le voyiez.
- Un arbre qui tombe dans le brouillard ne fait ni bruit ni effet.

Les bûcherons d'un ennemi peuvent donc raser un bois derrière le brouillard sans que votre carte le montre. Votre souvenir des arbres est conservé dans une sauvegarde. En multijoueur, celui d'un invité reste sur son ordinateur et n'est pas sauvegardé.

## Jusqu'où voit une unité <!-- #how-far-a-unit-sees -->

- Chaque type a un **champ de vision** (7 pour un paysan, soit 35 m ; davantage pour bien des soldats). Il se compte en cases de 5 m, dans les trois dimensions.
- **La hauteur.** Chaque mètre d'une unité au-dessus du point le plus bas de la carte ajoute 0,6 m à son champ de vision. Un éclaireur sur une colline de 50 m voit 30 m plus loin que dans la vallée. Les bâtiments en profitent de la même façon.
- **La portée de tir est le champ de vision.** Un archer tire aussi loin qu'il voit : un terrain élevé allonge donc aussi sa portée ([combat](combat.md#missiles)).
- **La nuit et le temps** (propres à wkbai, quand le salon les active) le réduisent loin de toute lumière : la nuit à une valeur entre 0,40 et 0,70 selon la lune et les nuages ([vision de nuit](day-night.md#night-sight)), dans le brouillard à 0,6, dans un blizzard à la moitié ([voir par mauvais temps](seasons-weather.md#sight-in-bad-weather)). Avec les [types de brouillard](seasons-weather.md#the-kinds-of-fog) activés dans le salon, le brouillard le plus dense n'en laisse que 0,25, et un brouillard peut aussi ne couvrir qu'une partie de la carte et n'y raccourcir la vue que là.
- Certains pouvoirs et bâtiments modifient le champ de vision : la recherche de l'observatoire, les actes de Dieu *Visions* et *Cécité*, et d'autres cités sur leurs pages.

## Alliés <!-- #allies -->

- Avec **Reconnaissance d'équipe** activé dans le salon, les alliés voient dès le début ce que voient les autres.
- Sinon, un joueur partage sa vision avec ses alliés dès qu'il a fait la recherche [Vision partagée](../upgrades/reconnaissance.md) (au comptoir).

## Révélations passagères <!-- #brief-reveals -->

Certains événements vous montrent l'ennemi un instant, même dans le brouillard :

- une unité touchée par un projectile voit son tireur pendant environ 3 secondes ;
- l'artillerie qui vous bombarde et l'acte de Dieu d'un prêtre contre vous sont montrés pendant 10 secondes autour de leur auteur ;
- l'ordre [Espionner l'infanterie](../commands/spy-on-infantry.md) d'un espion révèle les troupes ennemies pendant 10 secondes.

## Paramètres <!-- #settings -->

- **Sans brouillard de guerre** (salon) montre toute la carte à tout le monde pendant toute la partie. Désactivé par défaut. La campagne a toujours le brouillard.
- **Une fois la partie terminée** pour vous (gagnée ou perdue) alors que d'autres jouent encore, le brouillard se lève et vous observez tout. Vous ne pouvez plus alors discuter qu'avec les autres spectateurs.
- **Les enregistrements et les spectateurs** voient toute la carte.

![La même vallée vue par un éclaireur sur une colline et par un autre en contrebas](shot:mech-fog-hill-scout)

> **wkbai.** Les versions précédentes de wkbai montraient chaque arbre dans le brouillard tel qu'il était vraiment. L'assombrissement exact du brouillard d'origine n'a pas été lu dans ses fichiers ; celui de wkbai est estimé d'après des captures d'écran.
