---
title: Déplacement et terrain
order: 100
translation-of: 6f06e8c52702
---

# Déplacement et terrain <!-- #movement-and-terrain -->

## La vitesse et le sol <!-- #speed-and-ground -->

Chaque type d'unité a une vitesse de base (un paysan marche à 4, la plupart des cavaliers vont bien plus vite). Le sol sous ses pieds la modifie :

| Sol | À pied | À cheval |
|---|---|---|
| Pavés (routes, rues) | ×1,65 | ×1,65 |
| Herbe de toute sorte | ×1 | ×1 |
| Collines, herbe rocailleuse, herbe et forêt | ×0,85 | ×0,8 |
| Sable | ×0,8 | ×0,8 |
| Neige, terre, forêt, gué | ×0,75 | ×0,7 à ×0,75 |
| Rivage | ×0,7 | ×0,75 |
| Herbe et eau | ×0,6 | ×0,5 |
| Roche, montagnes | ×0,5 | ×0,5 |
| Marais | ×0,5 | ×0,45 |

- **Les pentes ne ralentissent personne.** Prendre de la hauteur vaut tout de même la peine : voir [combat](combat.md#hand-to-hand-damage) et [champ de vision](fog-of-war.md#how-far-a-unit-sees).
- **Un trajet se fait par étapes.** La vitesse est fixée au début de chaque étape : une unité garde donc l'allure de la route sur quelques mètres dans l'herbe.
- **La cavalerie qui charge** accélère près de sa cible ([combat](combat.md#hand-to-hand-damage)).
- **Les formations** ont leur propre allure ([formations](formations.md#bonuses)).

## Où les unités peuvent aller <!-- #where-units-can-go -->

- **Selon le sol.** Chaque type d'unité a une liste de terrains qu'il peut traverser. Les unités terrestres évitent l'eau profonde, les côtes et les lits de rivière ; les engins de siège et les chariots évitent aussi la forêt et la roche. Les bateaux ne font que naviguer.
- **Selon la pente.** La plupart des unités gravissent des pentes jusqu'à 45°. Les machines lourdes (le bélier, la bombarde, le ver de mort) seulement 30°. Sur les cartes propres à wkbai, on peut marcher sur la moitié plate d'une case de falaise quand elle est à niveau ([falaises en diagonale](../ui/editor/map-format.md#cliffs-across-the-diagonal)).
- **L'eau.** Les unités terrestres passent à gué l'eau peu profonde. L'Archange, Abaddon et les grands élémentaires traversent n'importe quelle profondeur. Avec le [courant des rivières](water-and-currents.md) de wkbai activé, l'eau en mouvement pousse et blesse les unités qui s'y trouvent, et elles nagent vers la rive.
- **Les bâtiments et les murs** barrent le passage ; une porte fortifiée ouverte laisse passer les unités. Les unités ne se gênent pas entre elles : elles se traversent, et s'écartent là où elles s'arrêtent.

## Les chemins <!-- #paths -->

- Faites un clic droit sur une destination : l'unité cherche un chemin autour des obstacles. Si l'endroit est inaccessible, elle s'en approche le plus possible.
- Les groupes se répartissent autour de la destination au lieu de s'entasser au même endroit.
- **Points de passage :** Maj+clic droit ajoute un point de passage, Ctrl+clic droit en place un en premier ([commandes](../controls/index.md)).

![Une colonne en marche sur une route pavée le long d'une forêt](shot:mech-movement-road)

> **wkbai.** Dans cette version de wkbai, les listes de terrains par type et les limites de pente ne sont pas encore appliquées : toutes les unités terrestres suivent les mêmes règles et gravissent jusqu'à 45°, les engins de siège et les chariots peuvent entrer en forêt et sur la roche, et une eau de plus de 1,5 m arrête tout le monde sauf les bateaux (l'Archange, Abaddon et les élémentaires aussi). L'alignement sur l'original est en cours.

> **wkbai.** La recherche de chemins occupe plusieurs fils d'exécution et va bien plus vite que dans l'original : les grandes parties restent donc fluides. Avec les saisons de wkbai activées, un sol mouillé ou enneigé ralentit encore tout le monde, et on peut marcher sur les rivières gelées ([saisons et météo](seasons-weather.md#effects-on-play)). Avec le courant des rivières activé, les chemins évitent l'eau qui emporterait ou blesserait une unité ([courant des rivières et nage](water-and-currents.md#paths-and-the-ai)).
