---
title: Bombarde
order: 10
translation-of: 0060df1fe37a
---

# Bombarde

<!-- gen:icon -->
![Bombarde](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 100 nourriture, 100 bois, 50 or |
| Consommation de nourriture | 2 |
| Points de vie | 100 |
| Armure | 5 (avant 5, côtés 3,5, arrière 0,5) |
| Attaque à distance | 45 toutes les 10 s, portée 150 m |
| Dégâts aux bâtiments | 50 par projectile |
| Vitesse | 3,7 |
| Champ de vision | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

La bombarde est un canon primitif : 45 points de dégâts (50 aux bâtiments) toutes les 10 secondes environ, de 20 m à environ 150 m. Elle nécessite [Bombarde (recherche)](../upgrades/gunpowder.md) et n'est plus proposée une fois que vous suivez une voie pure. Elle n'a que 100 points de vie, une armure de 5 à l'avant et presque rien à l'arrière, et commence avec l'ordre Ne pas tirer.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Armurerie](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- [Bombarde (recherche)](../upgrades/gunpowder.md)
- Pas sur les voies pures : le bouton disparaît dès que vous construisez l'un de ces bâtiments : [Statue de l'Archange](../buildings/michael-statue.md) ou [L'Homme d'osier](../buildings/wickerman.md).
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Halte](../commands/halt.md)
- [Ne pas tirer](../commands/hold-fire.md)
- [Interroger](../commands/interrogate.md)
- [Tirer à volonté](../commands/fire-at-will.md)
- [Feu (bombarde)](../commands/fire-bombard.md)
- [Monter à bord](../commands/board-vessel.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Capacités <!-- #abilities -->

- **[Feu (bombarde)](../commands/fire-bombard.md) :** 45 points de dégâts et 50 aux bâtiments, un tir toutes les 8–12 s. Elle choisit elle-même ses cibles jusqu'à 140 m environ et tire jusqu'à 150 m. Elle ne peut rien toucher à moins de 20 m. Chaque unité à moins de 8 m de l'impact, les vôtres comprises, subit un dixième des dégâts.
- **Munitions :** 3 tirs. Les munitions reviennent d'elles-mêmes d'environ 1 point par seconde, et plus vite à moins de 25 m d'un [chariot de ravitaillement](supply-wagon.md) (50 m après [Logistique](../upgrades/logistics.md)). Sans aide, un tir met environ 43 s à revenir.
- **[Ne pas tirer](../commands/hold-fire.md) :** elle commence sans tirer ; donnez-lui l'ordre [Tirer à volonté](../commands/fire-at-will.md) ou une cible.
- **Protection contre les flèches :** flèches et javelots n'infligent que le quart de leurs dégâts. Elle ne peut pas gravir de pentes de plus de 30°.

## Fort contre <!-- #strong-against -->

Les chiffres de dégâts ci-dessous valent par coup ou par tir, sans les bonus de recherche, d'expérience, de hauteur et de formation : l'attaque moins l'armure du côté touché (voir [Combat](../mechanics/combat.md)).

- **Tours, forts et bâtiments** : 50 points de dégâts aux bâtiments par tir, hors de leur portée.
- **Cibles lourdes.** Un boulet inflige 33 à un chevalier, 30 à un [piquier impérial](man-at-arms.md) et encore 20 à un [béhémoth](behemoth.md) ou à [Abaddon](abaddon.md), là où les flèches ne font rien.
- **Archers** : de face, leurs flèches ne lui font rien.

## Faible contre <!-- #weak-against -->

- **Cavalerie et tout ce qui s'approche.** À moins de 20 m, elle ne peut pas tirer ; un chevalier lui inflige 24 par coup et elle a 100 points de vie. Toute la cavalerie et toute l'infanterie sont jugées efficaces contre elle.
- **Mousquetaires** : 15 par balle.

## Conseils <!-- #tips -->

- Pilonnez tours et forts à bonne distance.
- Amenez un [chariot de ravitaillement](supply-wagon.md) : trois tirs partent vite, et la recharge sans aide est lente.
- Protégez-la de la cavalerie avec des piquiers ou des lanciers.
