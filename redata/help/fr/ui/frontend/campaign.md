---
title: Campagne
order: 40
translation-of: 8d86f06629a9
---

# Campagne <!-- #campaign -->

La campagne Kingmaker est une guerre de conquête dans 22 provinces. Chaque campagne est gardée sous son propre nom (un profil) : les provinces que vous avez prises, et les ressources, la population et les progrès que vous emportez d'une province à l'autre. Cet écran commence une nouvelle campagne ou en reprend une ; les provinces elles-mêmes se trouvent sur la [carte de la campagne](campaign-map.md).

![L'écran Campagne](shot:frontend-campaign)

## La campagne <!-- #the-campaign -->

Avec un mod qui apporte ses propres campagnes ([créer des campagnes et des missions](../../mechanics/campaigns-and-missions.md)), un bouton à gauche, sous les ressources de départ, montre la campagne choisie, `< Kingmaker >` au départ ; un clic passe à la suivante. Le titre porte alors le nom de la campagne, la liste ne montre que les parties commencées dans cette campagne, et les ressources de départ n'apparaissent que si la campagne en a. Sans un tel mod, il n'y a que Kingmaker, et pas de bouton.

## Ressources de départ <!-- #starting-resources -->

Le panneau de gauche règle le début d'une **nouvelle** campagne :

- **Nourriture de départ, Matériaux de départ, Or de départ :** de 0 à 10 000 chacun (500, 500 et 200 au départ), par pas de 100, 100 et 50.
- **Progrès païens, Progrès impériaux, Progrès Renaissance :** de 0 à 3 chacun : jusqu'où vous êtes déjà avancé sur chaque voie de recherche.

Maintenez le bouton **-** ou **+** pour aller plus vite. Ces valeurs ne servent que lorsque vous cliquez sur Nouvelle campagne ; une campagne chargée garde les siennes.

## Vos campagnes <!-- #your-campaigns -->

Les campagnes que vous avez commencées. Un clic en sélectionne une ; un double clic la charge.

## Entrer le nom de la campagne <!-- #enter-campaign-name -->

Le nom d'une nouvelle campagne, 40 caractères au plus.

## Nouvelle campagne <!-- #new-campaign -->

Commence une campagne sous le nom saisi, avec les ressources de départ indiquées à gauche, joue l'introduction de la campagne s'il y en a une, puis ouvre sa carte. Entrée dans le champ du nom fait de même. Si une campagne de ce nom existe déjà, le jeu demande s'il faut la remplacer.

## Charger une campagne <!-- #load-campaign -->

Ouvre la carte de la campagne sélectionnée. Un double clic sur elle fait de même.

## Supprimer <!-- #delete -->

Supprime la campagne sélectionnée, après confirmation. C'est irréversible.

## Retour <!-- #back -->

Revient au [menu principal](main.md).

## Conseils <!-- #tips -->

- La limite de population d'une nouvelle campagne est celle qui est réglée dans l'[onglet « Paramètres »](skirmish/settings.md#population-limit) du salon d'escarmouche.
- Vos campagnes sont gardées dans votre dossier personnel (`%APPDATA%\wkbai\saved\Campaigns`).

> wkbai : les campagnes sont gardées dans les fichiers propres à wkbai, et non dans les fichiers de profil de l'original ; les campagnes de l'original ne peuvent donc pas être reprises. Le fichier d'une campagne est écrit en entier ou pas du tout : un plantage ou une coupure de courant pendant l'écriture laisse la campagne telle qu'elle était.
