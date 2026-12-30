---
title: Éclaireur
order: 10
translation-of: f238741e37e9
---

# Éclaireur

<!-- gen:icon -->
![Éclaireur](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 60 nourriture |
| Consommation de nourriture | 1 |
| Points de vie | 50 |
| Armure | 5 (avant 1, côtés 0, arrière 0) |
| Attaque au corps à corps | 4 toutes les 2 s |
| Vitesse | 8 |
| Champ de vision | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

L'éclaireur explore. Il est rapide (vitesse de 8) et voit à 100 m (champ de vision de 20), plus loin que toute autre unité à pied ou à cheval, mais il n'a que 50 points de vie et un coup à 4. Formez-le au [comptoir](../buildings/trading-post.md) pour 60 nourriture. Il peut gravir des pentes de montagne inaccessibles aux autres unités.

## Capacités <!-- #abilities -->

- **[Partir en reconnaissance](../commands/recon.md) :** l'éclaireur explore de lui-même, en se dirigeant vers la base ennemie la moins explorée. Dès qu'une tour, un fort, une porte fortifiée, une résidence, un archer ou un cavalier léger de l'ennemi l'aperçoit, il recule de 100 m et cherche un autre chemin ; il évite les endroits où il a pris peur. À moins de la moitié de ses points de vie, il rentre se faire soigner si vous avez un chariot de ravitaillement ou un monastère.
- **[Arrêter la reconnaissance](../commands/stop-recon.md)** vous en rend le contrôle.
- **Alertes :** quand il n'explore pas de lui-même, il donne l'alarme chaque fois qu'il voit un soldat ennemi. Il ne perce pas le déguisement d'un espion.
- **[Longue-vue](../upgrades/telescope.md) :** après cette recherche (100 or à l'[observatoire](../buildings/observatory.md)), un éclaireur immobile lève sa longue-vue et voit deux fois plus loin, à 200 m.

## Fort contre <!-- #strong-against -->

- Rien au combat.

## Faible contre <!-- #weak-against -->

- **Tout.** Pour la cavalerie légère, l'éclaireur est une cible idéale, et elle est plus rapide que lui.
- **Les tours** : avec 50 points de vie, il ne tient pas longtemps à proximité de l'une d'elles.
- L'[Archange](michael.md), [Abaddon](abaddon.md) et le [béhémoth](behemoth.md) mettent en fuite les éclaireurs inactifs.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Formé à :** [Comptoir](../buildings/trading-post.md)
<!-- /gen:trained -->

## Conditions <!-- #needs -->

<!-- gen:needs -->
- Rien d'autre que le bâtiment qui la forme et le coût.
<!-- /gen:needs -->

## Mène à <!-- #leads-to -->

<!-- gen:leads -->
- Rien : ne débloque ni bâtiment, ni unité, ni recherche.
<!-- /gen:leads -->

## Ordres <!-- #commands -->

<!-- gen:commands -->
- [Capturer](../commands/capture.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Halte](../commands/halt.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Attaquer](../commands/attack.md)
- [Convertir les troupes en paysans](../commands/military-unit-convert-to-peasant.md)
- [Mettre en garnison](../commands/garrison.md)
- [Monter à bord](../commands/board-vessel.md)
- [Gravir la tour de siège](../commands/scale-siege-tower.md)
- [Partir en reconnaissance](../commands/recon.md)
- [Arrêter la reconnaissance](../commands/stop-recon.md)
- [S'entraîner](../commands/train.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Envoyez-le tôt avec [Partir en reconnaissance](../commands/recon.md) pour découvrir où l'ennemi construit.
- Avec la longue-vue, postez des éclaireurs sur les hauteurs près des voies d'approche de l'ennemi : c'est un poste de guet bon marché.
- Laissez-en un immobile près de votre frontière pour être averti des attaques.
