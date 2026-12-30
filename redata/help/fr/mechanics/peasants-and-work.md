---
title: Les paysans et leur travail
order: 20
translation-of: 945875f645de
---

# Les paysans et leur travail <!-- #peasants-and-their-work -->

Les [paysans](../units/peasant.md) font tout le travail de votre ville. Un paysan coûte 50 de nourriture et n'en consomme pas : seule votre limite de population borne donc leur nombre.

## Donner du travail <!-- #giving-work -->

Sélectionnez des paysans et faites un clic droit sur ce qui doit les occuper. Le curseur montre la tâche :

| Clic droit sur | Tâche | Ce qu'ils font |
|---|---|---|
| une ferme | [Cultiver](../commands/farm.md) | travaillent le champ et rapportent la nourriture |
| un arbre | [Récolter des matériaux](../commands/chop-tree.md) | coupent du bois, puis passent à l'arbre voisin |
| un affleurement rocheux | [Extraire de la pierre](../commands/mine.md) | taillent de la pierre (chaque pierre = 2 matériaux) |
| un gisement d'or | [Extraire de l'or](../commands/mine-gold.md) | extraient de l'or |
| une boutique | [Commercer à la boutique](../commands/shop.md) | changent des matériaux en or ([ressources](resources.md#gold)) |
| des fondations | [Construire](../commands/build.md) | élèvent le bâtiment |
| un bâtiment endommagé | [Réparer](../commands/repair.md) | le réparent, contre paiement |
| un bâtiment en feu | [Éteindre le feu](../commands/extinguish.md) | éteignent l'incendie |
| un sac | [Ramasser le sac de ressources](../commands/peasant-pick-up-sack.md) | rapportent son contenu |

- **Un fermier par ferme.** Un second paysan envoyé dans une ferme occupée en cherche une libre.
- **Après la construction,** un bâtisseur passe aux fondations inachevées les plus proches, à moins de 50 m ; un paysan qui a construit une scierie va couper l'arbre le plus proche.
- **Les nouveaux paysans** vont au point de ralliement du bâtiment. Si vous le placez sur un arbre, une ferme ou une mine, ils s'y mettent aussitôt au travail.
- **Les paysans oisifs** restent plantés là et somnolent. Leur nombre et un bouton pour les sélectionner se trouvent sur le panneau d'activité des paysans, au-dessus de la minicarte ([activité des paysans](../ui/hud/peasant-activity.md)).

## À quelle vitesse ils travaillent <!-- #how-fast-they-work -->

- Chaque coup de hache, de pic ou de houe ajoute 1 au chargement (pour un fermier 0,5 à 1,5 selon le sol de la ferme ; voir [les fermes et le sol](resources.md#farms-and-the-ground)).
- Le chargement est complet à **10**. Le paysan part alors livrer, puis revient. C'est un trajet court qui rapporte le plus : construisez un [village](../buildings/village-wood.md) près du lieu de travail, ou un [entrepôt](../buildings/warehouse-stone.md).
- Un [moulin à vent](../buildings/windmill.md) ou une [scierie](../buildings/sawmill.md) à moins de 40 m du chemin du retour double le chargement d'un fermier ou d'un bûcheron (×2,5 après la recherche perfectionnée).

## Église et arbre de mai <!-- #church-and-maypole -->

Une livraison sur sept est suivie d'un jour de repos. Sur le chemin du retour, un paysan visite un lieu de culte à vous ou à un allié dans un rayon de 50 m, s'il y en a un :

- **[Église](../buildings/church-stone.md) :** il prie, et porte ensuite **12** au lieu de 10. Plus on prie dans une église ([Prier](../commands/pray-at-church.md)), plus sa piété augmente, avec jusqu'à 3 de plus.
- **[Arbre de mai](../buildings/maypole.md) :** il danse, et cultive ensuite **1,5 fois** plus vite, mais porte les 10 habituels.

Le bonus dure jusqu'au jour de repos suivant, où une nouvelle visite le renouvelle ; un paysan qui ne trouve alors aucun lieu de culte revient à ses valeurs habituelles. C'est la dernière visite qui compte : un paysan qui prie après avoir dansé perd le bonus de la danse, et inversement.

## Le danger <!-- #danger -->

- **Panique.** Un paysan touché alors qu'il ne combat pas s'enfuit à environ 15 m de l'attaquant et retourne au travail après 5 secondes environ.
- **Riposte.** Les paysans peuvent attaquer, faiblement (5 dégâts par coup, 80 points de vie).
- **Milice.** [Enrôler les paysans dans la milice](../commands/convert-to-militia.md) fait des paysans des [miliciens](../units/militia.md) le temps d'un combat, puis ils redeviennent paysans. Une résidence peut lever tous vos paysans d'un coup ([Enrôler tous les paysans dans la milice](../commands/conscript-all-peasants.md)).
- **Refuge.** Les paysans peuvent se [mettre en garnison](../commands/garrison.md) dans votre manoir, votre donjon, votre château ou votre palais (50 places).

![Des paysans cultivent, coupent du bois et portent des charges, le panneau d'activité des paysans ouvert](shot:mech-peasants-at-work)

> **wkbai.** Avec le jour et la nuit ou les saisons de wkbai activés, les paysans peuvent dormir à l'intérieur la nuit et les fermiers y passer l'hiver : voir [les paysans la nuit et en hiver](peasant-lodging.md).
