---
title: Diplomatie
order: 150
translation-of: 7bd4f3d975d9
---

# Diplomatie <!-- #diplomacy -->

## Les trois relations <!-- #the-three-relations -->

Entre deux joueurs, il n'y a qu'une relation, la même dans les deux sens :

| Relation | Ce qu'elle signifie |
|---|---|
| **Allié** | Vos unités ne s'attaquent jamais et peuvent se protéger les unes les autres. Vous voyez les unités de vos alliés même dans le brouillard. Leurs églises, leurs moulins à vent et autres servent aussi à vos paysans. |
| **Neutre** (en paix) | Les unités se laissent tranquilles, mais rien n'est partagé. |
| **Ennemi** | Les unités se battent dès qu'elles se voient. Au départ, chaque joueur est l'ennemi de tous, sauf si les équipes en décident autrement. |

## Changer de relation <!-- #changing-relations -->

Les choix faits dans le salon décident si les relations peuvent changer en cours de partie ([les paramètres du salon](../ui/frontend/skirmish/settings.md)) :

- **Autoriser la diplomatie activé, sans équipes :** chaque joueur peut changer ses relations.
- **Équipes choisies :** les coéquipiers sont alliés et tous les autres ennemis, pendant toute la partie.
- **Ni l'un ni l'autre :** chacun est l'ennemi de tous, pendant toute la partie.

Quand les changements sont autorisés :

- **Une relation moins bonne s'établit aussitôt, à votre seule initiative :** déclarez la guerre à un allié ou à un joueur neutre, ou rompez une alliance.
- **Une meilleure est une offre.** L'autre joueur la voit et peut l'accepter ; elle vaut alors pour tous les deux. Les offres n'expirent pas. Une offre est retirée quand vous l'annulez ou que vous établissez une moins bonne relation à la place.
- Il n'y a **pas de capitulation**.

## Les fenêtres <!-- #the-windows -->

La barre du haut a trois boutons ([les fenêtres de diplomatie](../ui/hud/diplomacy-window.md)) :

- **Diplomatie :** votre relation avec chaque joueur, les offres à faire, à accepter ou à annuler. Il n'est allumé que si les changements sont autorisés.
- **Diplomatie mondiale :** les relations de tous avec tous. Il faut une [taverne](../buildings/tavern-wood.md).
- **Tributs :** donnez de la nourriture, des matériaux ou de l'or à un autre joueur. Il faut un [comptoir](../buildings/trading-post.md), et que la diplomatie soit autorisée ou des équipes choisies.

## Tributs <!-- #tributes -->

- Choisissez les quantités par joueur et par ressource : un clic ajoute 10, Maj+clic 50, un clic droit en retire 10. Vous ne pouvez pas donner plus que ce que vous avez.
- **Envoyer** livre tout d'un coup, directement dans les réserves du destinataire. Il en est averti.
- Les généraux IA peuvent vous demander un tribut, parfois avec une menace.

## Les généraux IA et la diplomatie <!-- #ai-generals-and-diplomacy -->

- Les généraux IA font des offres et y répondent, entre eux et avec vous, selon leur personnalité : certains sont serviles, d'autres neutres, d'autres arrogants. Leurs messages apparaissent dans une fenêtre avec leur portrait.
- Leurs réglages dans l'éditeur (avidité, traîtrise, orgueil, amabilité, loquacité) déterminent leur comportement ([adversaires IA](ai-opponents.md)).

![La fenêtre Diplomatie avec une alliance proposée par un général IA](shot:mech-diplomacy-offer)

> **wkbai.** Les trois fenêtres, les offres, les tributs et les messages de l'IA fonctionnent comme dans l'original. wkbai avertit l'autre camp chaque fois qu'un script change une relation ; l'original se contentait d'actualiser sa fenêtre.
