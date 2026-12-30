---
title: Curseurs
order: 110
translation-of: 8c542a385e99
---

# Curseurs <!-- #cursors -->

Quand quelque chose est sélectionné, le pointeur de la souris montre **ce que ferait un clic droit** à cet endroit. Au-dessus d'un arbre, celui d'un paysan devient une hache ; au-dessus d'un ennemi, celui d'un soldat devient une épée. Si rien n'est sélectionné, ou s'il n'y a rien à faire là, c'est la simple flèche.

Le curseur et le clic droit sont toujours d'accord : l'ordre que montre le curseur est celui que donne le clic droit.

## Les curseurs courants <!-- #the-common-cursors -->

Les images sont celles du jeu ; les fichiers se trouvent dans `Interface\` de votre installation.

| Curseur | Fichier | Ordre | Quand il s'affiche |
|---|---|---|---|
| ![](game:Interface/C_DEFAULT.TGA) | C_Default | – | Rien à faire ici |
| ![](game:Interface/C_Move.tga) | C_Move | Se déplacer | Sur un terrain dégagé |
| ![](game:Interface/c_attack_normal.tga) | c_attack_… | Attaquer | Sur un ennemi : voir [plus bas](#attack-cursors) |
| ![](game:Interface/c_chop_wood.tga) | c_chop_wood | Récolter des matériaux | Un paysan sur un arbre qui a encore du bois et moins de 5 bûcherons |
| ![](game:Interface/c_minerock.tga) | c_minerock | Extraire (pierre ou or) | Un paysan sur un rocher ou un gisement d'or |
| ![](game:Interface/C_Food.tga) | C_Food | Cultiver | Un paysan sur une de vos fermes où personne ne travaille |
| ![](game:Interface/C_Deliver.tga) | C_Deliver | Livrer les ressources | Un porteur chargé, sur un bâtiment qui accepte sa charge |
| ![](game:Interface/c_repair.tga) | c_repair | Terminer le bâtiment, Réparer | Un bâtisseur sur un bâtiment inachevé ou endommagé qui ne brûle pas |
| ![](game:Interface/c_entre.tga) | c_entre | Mettre en garnison, Entrer | Sur un bâtiment ou une charrette où il reste de la place |
| ![](game:Interface/C_Defend.tga) | C_Defend | Garder | Sur toute unité ou tout bâtiment à vous ou à un allié |
| ![](game:Interface/C_Train.tga) | C_Train | S'entraîner | Un soldat encore novice, sur un mannequin d'entraînement où il reste de la place |
| ![](game:Interface/c_heal.tga) | c_heal | Soigner, Refaire le plein de munitions | Un soigneur sur une unité ou une formation blessée |
| ![](game:Interface/c_shop.tga) | c_shop | Commercer à la boutique, Changer les marchandises en or | Un boutiquier ou un marchand sur une boutique ou un marché |
| ![](game:Interface/c_board.tga) | c_board | Embarquer | Sur un bateau où il reste de la place |
| ![](game:Interface/c_follow.tga) | c_follow | Suivre | Sur une unité (maintenez **F**) |
| ![](game:Interface/c_join_formation.tga) | c_join_formation | Rejoindre la formation | Un soldat sur une formation |
| ![](game:Interface/c_arson.tga) | c_arson | Incendier | Sur un bâtiment ennemi |

**Garder est l'ordre par défaut sur ce qui est à vous.** Sur une ferme où quelqu'un travaille déjà, sur un mannequin d'entraînement occupé par cinq soldats, ou avec un soldat déjà à moitié entraîné, le curseur est Garder : c'est normal, les autres ordres ne conviennent pas là.

Chaque ordre des données du jeu peut avoir son propre curseur : sorts, actes de Dieu, capture de bâtiments, portes à faire sauter, travaux des prêtres et des druides. Les ordres d'un mod apportent les leurs.

## Curseurs d'attaque <!-- #attack-cursors -->

Sur une unité ennemie, un combattant montre l'une de ces trois épées :

- **verte :** ce duel est à l'avantage de votre unité (d'après les valeurs des données du jeu, qui disent quels types d'unités réussissent contre quels autres) ;
- **rouge :** il est à l'avantage de l'ennemi ;
- **simple :** aucun des deux n'a de net avantage, ou la cible est un bâtiment.

## Projectiles et engins de siège <!-- #missiles-and-siege-engines -->

Les archers, les mousquetaires et les engins de siège montrent :

- **une flèche** là où ils peuvent tirer ;
- **une flèche enflammée** contre un bâtiment quand ils tirent des projectiles enflammés ;
- **« trop près »** en deçà de la portée minimale d'un engin de siège ;
- **« hors de portée »** au-delà de sa portée.

## Plusieurs ordres possibles <!-- #more-than-one-order -->

Souvent, plusieurs ordres conviennent au même endroit : un soldat sur un bâtiment allié peut le garder ou s'y mettre en garnison. Le curseur montre le premier qui convient, dans l'ordre où les données du jeu les énumèrent ; Se déplacer vient toujours en dernier.

- **E** passe à l'ordre suivant qui convient là ([Ordre suivant sous le curseur](../../controls/keys.md#selection-and-orders)) ; après le dernier, on revient au premier. Ce choix vaut jusqu'à votre prochain clic gauche.
- **F** maintenue : l'ordre Suivre, là où il convient ; **G** maintenue : Garder.

## Curseurs de patrouille <!-- #patrol-cursors -->

Si vous maintenez **R** (avec quelque chose de sélectionné), le curseur devient celui de la patrouille ; avec **Maj+R**, celui des points de passage. Un clic droit lance alors la patrouille. Voir [Ordres](../../controls/orders.md#patrol).

> wkbai : le curseur est choisi comme dans l'original : parmi les ordres qui ont un curseur, sans les sorts ni les actes de Dieu, Se déplacer en dernier. Une formation n'offre que ce qu'offrent ses membres, plus ses propres attaques de formation.
