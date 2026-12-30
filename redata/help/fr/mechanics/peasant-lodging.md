---
title: Les paysans la nuit et en hiver
order: 35
translation-of: 45610cde73b3
---

# Les paysans la nuit et en hiver <!-- #peasants-at-night-and-in-winter -->

> **wkbai.** Tout cela est propre à wkbai. Le jeu d'origine n'a ni jour, ni nuit, ni saisons. Rien de tel ne se produit tant que l'onglet *Saisons et météo* du salon ne l'active pas ([l'onglet météo](../ui/frontend/skirmish/weather.md)).

Deux réglages en décident :

| Réglage | Nécessite | Par défaut dans le salon |
|---|---|---|
| **Les Paysans dorment la nuit** | jour et nuit activés | activé |
| **Fermiers au chaud l'hiver** | saisons activées | activé |

## La nuit <!-- #night -->

- **Au crépuscule** (quand la lumière du jour tombe sous la moitié), chaque paysan gagne à pied l'abri le plus proche parmi les vôtres : une maison, un village, le manoir, un donjon, un château ou un palais. Des fondations ne comptent pas, ni un bâtiment à moins de 10 % de sa solidité. Les départs s'échelonnent sur une demi-minute.
- **En chemin et à l'intérieur,** le paysan ne peut être ni sélectionné ni commandé. En chemin, les ennemis peuvent toujours l'attaquer.
- **Les bâtisseurs, les réparateurs, ceux qui combattent un incendie** et les paysans en route pour devenir miliciens finissent d'abord leur tâche, puis rentrent.
- **À l'aube,** ils ressortent et reprennent leur travail : le même arbre, la même mine, la même ferme ou la même boutique, ou le plus proche du même genre à moins de 40 m s'il n'existe plus.
- **Pas de récolte la nuit.** Un paysan à l'intérieur ne rapporte rien.
- **Visible sur le bâtiment :** sous la barre de santé de chacun de vos abris où se trouvent des paysans, un insigne montre une lune (la nuit) ou un flocon de neige (l'hiver) et leur nombre. Sélectionnez le bâtiment, et son panneau dit par exemple « 4 paysans dorment ici » ou « 3 paysans à l'abri pour l'hiver ». Ils comptent toujours dans vos statistiques.
- **Les trajets sont pressés.** L'aller et le retour sont accélérés (jusqu'à deux fois la vitesse) pour durer au plus un vingtième du jour.
- **Sans abri :** un paysan dont le joueur n'en a aucun s'arrête où il est jusqu'à ce qu'on en construise un.
- **Abri perdu :** si son bâtiment tombe sous 10 % ou est détruit, le paysan sort et cherche l'abri suivant (ou va travailler, s'il fait jour).
- **Incendie :** quand un abri brûle, ses dormeurs et ceux qui sont en route sortent éteindre le feu, puis réparent le bâtiment. Ensuite, ils rentrent s'il fait encore nuit, sinon ils retournent au travail. Personne n'entre dans un abri en feu.
- **L'alerte :** la nuit ou en hiver, un soldat ennemi à moins de 30 m d'un abri réveille les paysans qui dorment dans ce bâtiment, et eux seuls. Ceux qui sont en route vers lui vont dans un autre abri ([réveillés par l'ennemi](#woken-by-the-enemy)).
- **Colonie supprimée :** quand un village ou une ville est supprimé, les paysans qui y dorment passent à une autre de vos colonies et marchent jusqu'à l'abri suivant, au lieu d'être perdus avec elle.

## Réveillés par l'ennemi <!-- #woken-by-the-enemy -->

Les paysans réveillés par un ennemi à leur porte font la première de ces choses qui leur est possible :

1. **Éteindre un incendie** dans un de vos abris à moins de 60 m.
2. **Réparer** un abri endommagé à moins de 60 m, s'il y a là au moins cinq de ses paysans pour chaque soldat ennemi présent.
3. **Fuir** vers l'abri sûr le plus proche et y continuer leur nuit. Un abri sûr n'a pas d'ennemi à proximité et ne brûle pas.
4. **Courir** loin de l'ennemi, s'il n'y a pas d'abri sûr. Ils retournent se coucher quand l'ennemi est parti.

**Ils ne travaillent pas la nuit.** Les paysans éveillés la nuit, à cause d'un ennemi ou d'un incendie, refusent jusqu'à l'aube de cultiver, de couper du bois, d'extraire, de tenir une boutique ou d'élever de nouveaux bâtiments, même si vous l'ordonnez. Vous pouvez toujours les déplacer, leur faire éteindre des incendies et réparer, et les appeler dans la milice. Les fermiers réveillés en hiver refusent le travail de la même façon.

## L'hiver <!-- #winter -->

- **Les fermiers** rentrent au premier crépuscule de l'hiver et ressortent à la première aube du printemps. Les autres paysans gardent leurs journées habituelles.
- **Le ravitaillement continue.** Un fermier à l'intérieur compte toujours dans votre ravitaillement, réduit pour l'hiver comme celui de tout fermier ([les champs en hiver](seasons-weather.md#fields-in-winter)).
- **Artisanat d'hiver.** Chaque fermier à l'intérieur ajoute **0,2 %** au bois et à l'or que livrent vos paysans, au plus **5 %** (25 fermiers). La pierre en profite aussi, sous forme de matériaux. Pas la nourriture. La barre du haut l'affiche, par exemple « Artisanat +1,4 % ».

## Ce que cela signifie pour vous <!-- #what-it-means-for-you -->

- La nuit, vos revenus s'arrêtent. Récoltez de jour ce que la nuit n'apportera pas, et gardez des réserves de nourriture pour l'hiver.
- Les champs et les mines d'une ville endormie sont déserts : la nuit est un bon moment pour un raid, pour vous comme pour vos ennemis. Un raid sur une maison ou un village ne réveille pas le reste de la ville : gardez donc des soldats près de vos abris isolés.
- Le compte des paysans oisifs laisse de côté ceux qui rentrent, qui sont à l'intérieur ou qui attendent.

![Des paysans rentrent au village au crépuscule](shot:mech-peasants-dusk)
