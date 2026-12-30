---
title: Flux et reflux
order: 106
translation-of: 3d4056041a30
---

# Flux et reflux <!-- #ebb-and-tide -->

Avec [Flux et reflux](../ui/frontend/skirmish/wind.md#ebb-and-tide) activé dans le salon (il l'est au départ), la mer descend et monte deux fois par jour de jeu, de la même façon pour tous les joueurs. L'eau de la carte, telle que son auteur l'a dessinée, est le niveau le plus haut que la marée atteigne jamais : elle ne fait que descendre en dessous, si bien que les terres, les bâtiments et les ports du rivage ne sont jamais inondés.

## Le jour et le mois de la marée <!-- #the-tides-day-and-month -->

- **Deux pleines mers et deux basses mers par jour de jeu.** Avec un jour de 20 minutes, une pleine mer revient environ toutes les 10 minutes. La lune se lève chaque jour un peu plus tard, et les pleines mers se décalent avec elle.
- **Vive-eau et morte-eau :** à la nouvelle et à la pleine lune, la marée est la plus forte (vive-eau) : de la ligne d'eau de la carte jusqu'à toute son amplitude. Aux demi-lunes, elle est la plus faible (morte-eau) : environ un tiers de l'amplitude (37 %), si bien que même la pleine mer reste un peu sous la ligne.
- La [ligne météo](../ui/hud/top-bar.md#weather-line) montre la marée, par exemple « Marée montante, pleine mer dans 1,5 h (vive-eau) » (en heures de jeu).

## Où la marée agit <!-- #where-the-tide-runs -->

- **Seule la mer ouverte** a une marée : la mer qui atteint le bord de la carte. Les lacs, les rivières et les eaux fermées n'en ont pas. Dans l'embouchure d'une rivière, la marée s'éteint sur quelques cases, et l'eau ne fait donc pas de marche.
- **L'amplitude** (de la pleine à la basse mer en vive-eau) est d'environ 1,5 m sur une côte ouverte. Les hauts-fonds et les baies en ont davantage, jusqu'à 3 m ; une mer presque enfermée par les terres en a moins, jusqu'à un quart de mètre seulement.
- Une carte peut fixer ses propres amplitudes et l'heure de sa pleine mer, pour chaque région marine ([le panneau des marées de l'éditeur](../ui/editor/tides.md)).
- La marée s'arrête au bord de la carte : la mer dessinée au-delà reste à la ligne de la carte.

## Estrans et passages <!-- #flats-and-crossings -->

- Les unités traversent à gué l'eau de mer jusqu'à 1,5 m de profondeur, comme elles passent les gués. À marée basse, les estrans et les bancs de sable du rivage se découvrent : les unités y marchent, et leurs chemins les empruntent là où c'est plus court.
- À marée haute, les estrans redeviennent la mer. Tant que la marée monte, les chemins évitent les estrans ; quand elle descend, ils les empruntent.

## Coupé par le flot <!-- #cut-off-by-the-flood -->

Une unité encore sur l'estran quand l'eau revient au-dessus de 1 m (0,5 m pour les morts-vivants) est en eau profonde. Elle perd 5 % de ses points de vie par seconde (les morts-vivants 10 % ; les machines de siège coulent) et nage vers la terre la plus proche où elle peut se tenir, comme dans une [inondation](seasons-weather.md). Ramenez vos unités avant que la marée ne tourne.

## Bateaux échoués <!-- #boats-aground -->

Un bateau a besoin de 0,8 m d'eau. Là où la marée descendante en laisse moins, il s'échoue : il ne peut plus bouger avant le retour de l'eau (à 0,9 m) et fait entre-temps une cible facile. Les chemins des bateaux évitent l'eau trop peu profonde. À marée basse, un port en eau peu profonde peut rester un moment hors d'atteinte des bateaux ([navires](naval.md)).

## Les généraux IA <!-- #the-ai-generals -->

L'IA connaît la marée : elle retire ses unités des estrans avant le retour de l'eau, retient jusqu'au reflux une attaque à travers les estrans (4 minutes au plus) et ne débarque des troupes que là où l'eau restera assez profonde.

## À quoi cela ressemble <!-- #how-it-looks -->

- La surface de la mer descend avec la marée, et le fond marin et les estrans apparaissent.
- Le sol que l'eau a quitté est sombre et mouillé, avec des flaques dans ses creux et le reflet du ciel et du soleil ; la bande juste au-dessus de l'eau qui se retire est la plus mouillée.
- Quand il y a de la neige, elle descend jusqu'à l'eau, où que soit la marée : les estrans découverts sont blancs comme la terre, pas sombres.

> wkbai : le jeu d'origine n'a pas de marées. Avec Flux et reflux désactivé, ou sur une carte sans mer ouverte, la mer reste à la ligne de la carte. Les sauvegardes et les enregistrements gardent les réglages de la marée ; le niveau lui-même découle de l'horloge du jeu, et tous les ordinateurs voient donc la même marée.
