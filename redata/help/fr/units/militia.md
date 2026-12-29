---
title: Milice
order: 10
translation-of: e6c284dc2430
---

# Milice

<!-- gen:facts -->
```facts
blueprint: Militia
```

<!-- facts:static -->
| | |
|---|---|
| Coût | 75 nourriture |
| Points de vie | 80 |
| Armure | 10 (avant 7, côtés 2, arrière 0) |
| Attaque au corps à corps | 20 toutes les 2 s |
| Vitesse | 4 |
| Champ de vision | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rôle <!-- #role -->

Militia are peasants with weapons. You get them by [converting a peasant](../commands/convert-to-militia.md): it walks to your nearest Manor or [Village](../buildings/village-wood.md) and takes up arms there, at no cost. Militia eat no food. With 80 hit points, a 20-point blow every 2 seconds and armour 7 from the front (2 on the sides, none behind) they count as heavy infantry, but they hold off raiders, not a real army. They don't go back to work on their own.

## Capacités <!-- #abilities -->

- **[Convert to Peasant](../commands/convert-to-peasant.md):** point at your own Manor or Village. The militiaman walks there, waits 2 seconds and becomes a peasant again.

## Fort contre <!-- #strong-against -->

- **Raiders and light foot**: 18 a blow to an [Archer](archer.md), 15 to a [Vandavar Barbarian](vandavar.md).
- **Peasants and other civilians**, which have almost no armour.

## Faible contre <!-- #weak-against -->

- **Real soldiers.** A [Spearman](spearman.md) hits militia for 23 and takes 12; a [Knight](knight.md) kills one in four blows.
- **Their back**, armour 0.
- The [Archangel](michael.md) and similar demons make idle militia flee.

## Formé à / construit par <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Provient de :** [Enrôler les paysans dans la milice](../commands/convert-to-militia.md)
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
- [Rejoindre la formation](../commands/join-formation.md)
- [Halte](../commands/halt.md)
- [Attaquer à volonté](../commands/aggression.md)
- [Tenir la position](../commands/passivity.md)
- [Prendre la charrette](../commands/take-cart.md)
- [Entrer dans le Portail obscur](../commands/enter-dark-portal.md)
- [Interroger](../commands/interrogate.md)
- [Renvoyer aux champs](../commands/convert-to-peasant.md)
- [Attaquer](../commands/attack.md)
- [Mettre en garnison](../commands/garrison.md)
- [Se mettre en formation](../commands/formation.md)
- [Refaire le plein de munitions](../commands/resupply.md)
- [Garder la prochaine unité sélectionnée](../commands/guard.md)
- [Fuir](../commands/run-away.md)
- [Se déplacer](../commands/move.md)
<!-- /gen:commands -->

## Conseils <!-- #tips -->

- Call them up when the town is attacked and send them back to work with [Convert to Peasant](../commands/convert-to-peasant.md) afterwards.
- Every peasant under arms is a peasant not gathering, so keep it short.
- They can [form up](../commands/formation.md) like other heavy infantry; a Line makes them a little sturdier.
