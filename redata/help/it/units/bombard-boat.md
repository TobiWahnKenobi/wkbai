---
title: Galeazza
order: 10
translation-of: 83ff6c0c5633
---

# Galeazza

<!-- gen:icon -->
![Galeazza](game:interface/icons/characters/unaligned_bombard_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard Boat
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 800 legna, 100 oro |
| Consumo di cibo | 4 |
| Punti vita | 700 |
| Armatura | 30 (fronte 22, fianchi 22, retro 22) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Attacco a distanza | 50 ogni 10 s, gittata 150 m |
| Danni agli edifici | 35 per proiettile |
| Velocità | 5 |
| Raggio visivo | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La galeazza è la nave da guerra più pesante: 700 punti vita, armatura 22 su ogni lato e un cannone che spara palle da 50 danni (35 agli edifici) ogni 10 secondi fino a circa 150 m. Costa 800 legna e 100 oro. Le munizioni non le finiscono mai.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Porto](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (ricerca)](../upgrades/gunpowder.md)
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
- [Fuoco (bombarda)](../commands/fire-bombard.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Riparare (in porto)](../commands/docking.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Fuoco (bombarda)](../commands/fire-bombard.md):** 50 danni e 35 danni agli edifici, ogni 10 s. Ogni unità entro 8 m dal punto colpito, comprese le tue, subisce un decimo dei danni. A differenza della bombarda di terra non ha una gittata minima né un limite di munizioni.
- **[Riparare (in porto)](../commands/docking.md):** entro 25 m dal tuo porto la nave recupera 10 punti vita al secondo, per 1 legna al secondo.

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Altre navi.** 42 danni a palla contro un [corsaro](arrow-boat.md), 25 contro la prua di una [cocca](cog.md) e 40 contro la fiancata; un [brulotto](fire-boat.md) affonda con due palle.
- **Città costiere e truppe sulla riva**, da ben oltre la loro portata.

## Debole contro <!-- #weak-against -->

- **Brulotti in gran numero.** Attraverso la sua armatura ciascuno fa 8 danni a freccia, tre frecce ogni 2 s, e sono veloci.
- **Tiri lenti.** Una palla ogni 10 s manca facilmente i bersagli in movimento.

## Consigli <!-- #tips -->

- Domina il mare e bombarda le città costiere da fuori della loro portata.
- Affiancale dei corsari che affondino i brulotti prima che si avvicinino.
