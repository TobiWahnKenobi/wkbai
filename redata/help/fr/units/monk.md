---
title: Moine
order: 10
translation-of: e32dd917e806
---

# Moine

<!-- gen:icon -->
![Moine](game:interface/icons/characters/celestial_monk.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monk
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 10 nourriture |
| Points de vie | 80 |
| Armure | 5 (avant 5, côtés 3,75, arrière 0,5) |
| Attaque au corps à corps | 8 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

The monk is a healer. A finished [Monastery](../buildings/monastery.md) or [Holy Chapter](../buildings/holy-chapter.md) brings one monk with it; there is no button to train more, so a dead monk is not replaced. Monks take no orders at all: they work on their own.

## Capacités <!-- #abilities -->

- **Healing:** every 4 seconds the monks of a Monastery look for wounded allies within 50 m of it, go to them and heal them quickly (15 hit points every half second, 25 after [Surgery](../upgrades/surgery.md)), at no cost. When everyone is whole they go back to the Monastery.
- **Hiding:** when an enemy soldier comes within 50 m, the monks shut themselves in the Monastery until the danger has passed.
- **Holy protection:** enemy spells (Charm, Possess, Berserker Rage) fail on your units within 50 m of a monk.

## Fort contre <!-- #strong-against -->

- Nothing in a fight (an 8-point blow).

## Faible contre <!-- #weak-against -->

- **Any attacker.** It has 80 hit points.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Monastère](../buildings/monastery.md), [Saint chapitre](../buildings/holy-chapter.md)
- **Provient de :** construire : [Saint chapitre](../buildings/holy-chapter.md), construire : [Monastère](../buildings/monastery.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- construire : [Monastère](../buildings/monastery.md)
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- Seulement les ordres de base.
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Monks are not fighters: they stay near their Monastery. Bring wounded troops back there to be healed for free.
- A Monastery near the front is a free field hospital, but its monk hides whenever enemies come close.
