---
title: Soleil et latitude
order: 85
translation-of: a8c1599f2a59
---

# Soleil et latitude <!-- #sun-and-latitude -->

La section **Soleil et latitude** règle à quelle distance de l'équateur se trouve votre carte, au nord ou au sud. Elle s'affiche dans tous les modes de l'[éditeur de cartes](index.md), au-dessus du nom de la carte.

La latitude détermine la course du soleil et la durée du jour selon la saison, dans les parties avec [jour et nuit](../../mechanics/day-night.md) ou [saisons](../../mechanics/seasons-weather.md). Plus on s'éloigne de l'équateur, plus le soleil est bas et plus les jours d'été et les nuits d'hiver sont longs. Elle fixe aussi la hauteur du pôle céleste dans le ciel nocturne, et le [climat](climate.md) déduit pour la carte.

## La latitude <!-- #the-latitude -->

- **Latitude :** le curseur, de 75° S à 75° N.
- **Grande-Bretagne :** règle 53° N. Une carte sans latitude propre s'ouvre à celle de la Grande-Bretagne ; une carte d'origine s'ouvre à sa latitude dans la table de wkbai ([les cartes d'origine](../../mechanics/climate.md#the-original-maps)).
- **Comme… :** une liste de lieux pour commencer : l'équateur, le Sahara, Rome, l'Europe centrale, Londres, Édimbourg, Oslo et le cercle arctique.

Au sud de l'équateur, l'été du jeu reste la saison des longues journées ; à midi, le soleil est alors au nord.

## Les trois journées <!-- #the-three-days -->

Une image montre la hauteur du soleil au-dessus de l'horizon sur 24 heures au solstice d'été, à l'équinoxe et au solstice d'hiver. En dessous, pour chacune de ces journées :

- **la durée du jour,** ou **soleil de minuit** quand le soleil ne se couche pas, ou **nuit polaire** quand il ne se lève pas ;
- **la hauteur du soleil à midi.**

La dernière ligne convertit les heures en temps de jeu : combien de minutes de clarté compte un jour de jeu au solstice d'été et au solstice d'hiver.

| Latitude | Jour au solstice d'été | Jour au solstice d'hiver | Soleil à midi au solstice d'été |
|---|---|---|---|
| 0° (l'équateur) | 12 h | 12 h | 67° |
| 47° N (Europe centrale) | 15,7 h | 8,3 h | 66° |
| 53° N (Grande-Bretagne) | 16,7 h | 7,3 h | 60° |
| 70° N | soleil de minuit | nuit polaire | 43° |

Avec un jour de jeu de 20 minutes à 53° N, cela fait environ 14 minutes de clarté au solstice d'été et 6 au solstice d'hiver.

## Aperçu de la journée ici <!-- #preview-the-day-here -->

**Aperçu de la journée ici** active le jour et la nuit ainsi que les saisons, par temps clair, pour que vous voyiez le soleil sur votre carte. Deux réglages apparaissent alors :

- **Saison :** printemps, été (solstice d'été), automne ou hiver (solstice d'hiver).
- **Heure :** l'heure du jour, de 0 à 24 h.

L'horloge repart de l'heure que vous réglez. Décochez la case, et les réglages d'avant reviennent ; la carte est enregistrée sans l'aperçu.

## Enregistrement <!-- #saving -->

[L'enregistrement](saving.md#save-map) écrit la latitude dans le `map.json` de la carte, sous `environment.latitude` ([le format de carte de wkbai](map-format.md)). Elle prend effet dans toutes les parties lancées sur la carte.

> wkbai : dans le jeu d'origine, le soleil suit toujours sa course à 47° N. wkbai donne aux cartes d'origine leurs propres latitudes (de 35° à 62° N) ; vos cartes sans latitude gardent 47° N. La [Latitude](../frontend/skirmish/weather.md#latitude) du salon peut en choisir une autre pour une partie.
