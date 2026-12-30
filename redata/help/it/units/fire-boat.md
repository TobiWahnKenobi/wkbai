---
title: Brulotto
order: 10
translation-of: 7a6e6c8c6365
---

# Brulotto

<!-- gen:icon -->
![Brulotto](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 200 legna |
| Consumo di cibo | 2 |
| Punti vita | 70 |
| Armatura | 10 (fronte 1, fianchi 1, retro 1) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Attacco a distanza | 30 ogni 2 s, gittata 35 m |
| Danni agli edifici | 5 per proiettile |
| Velocità | 10 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il brulotto è una nave veloce (velocità 10) ma fragile, con 70 punti vita e armatura 1, che copre navi e riva di frecce infuocate: tre ogni 2 secondi, da 30 danni ciascuna. Costa 100 cibo e 200 legna al [porto](../buildings/dock-wood.md).

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Porto](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Salva di frecce infuocate](../commands/arrow-boat-attack.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Riparare (in porto)](../commands/docking.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Salva di frecce infuocate](../commands/arrow-boat-attack.md):** ogni 2 s tira 3 frecce infuocate ai nemici entro 35 m: 30 danni e 5 danni agli edifici ciascuna. Non sono frecce normali, quindi l'armatura contro le frecce non serve. Non incendiano gli edifici, ma possono far esplodere un [carretto esplosivo](explosive-cart.md).
- **[Riparare (in porto)](../commands/docking.md):** entro 25 m dal tuo porto la nave recupera 10 punti vita al secondo, per 1 legna al secondo.

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Navi a distanza ravvicinata.** 22 danni a freccia contro un [corsaro](arrow-boat.md), 20 contro la fiancata di una [cocca](cog.md), 8 perfino contro una [galeazza](bombard-boat.md), tre frecce ogni 2 s.
- **Truppe sulla riva**, comprese macchine d'assedio e religiosi con armatura contro le frecce: 18 contro il fronte di un cavaliere, 25 contro quello di un mangano.

## Debole contro <!-- #weak-against -->

- **Corsari.** Una salva di tre dardi (25 ciascuno) lo affonda.
- **Chiunque risponda al tiro**: 70 punti vita reggono due palle di galeazza o cinque frecce.
- **Gittata**: con 35 m deve avvicinarsi molto.

## Consigli <!-- #tips -->

- Mandane diversi insieme: bruciano in fretta e muoiono in fretta.
- Sfrutta la loro velocità per arrivare addosso a galeazze e cocche, e stai alla larga dai corsari.
