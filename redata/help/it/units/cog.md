---
title: Cocca
order: 10
translation-of: 11258b803fbc
---

# Cocca

<!-- gen:icon -->
![Cocca](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 25 cibo, 150 legna, 10 oro |
| Consumo di cibo | 1 |
| Punti vita | 700 |
| Armatura | 5 (fronte 25, fianchi 10, retro 5) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Velocità | 6 |
| Raggio visivo | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La cocca è la nave da trasporto: porta truppe, carretti e macchine d'assedio attraverso l'acqua e può trasferire merci tra i porti. Ha 700 punti vita e armatura 25 a prua, 10 sulle fiancate e 5 a poppa, e nessuna arma. Costa 25 cibo, 150 legna e 10 oro al [porto](../buildings/dock-wood.md).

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
- [Consegnare risorse (cocca, porto di destinazione)](../commands/cog-set-up-drop-off-dock.md)
- [Riparare (in porto)](../commands/docking.md)
- [Imbarcare la prossima unità selezionata](../commands/pick-up-passenger.md)
- [Sbarcare](../commands/unload-passengers.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **Passeggeri.** Ha 40 posti: un soldato, a piedi o a cavallo, ne occupa 1, un carretto 3, un ariete, una bombarda o un carretto esplosivo 5. Le altre navi, l'Arcangelo e Abaddon non possono salire a bordo.
  - **[Salire a bordo](../commands/board-vessel.md)** (sull'unità) o **[Imbarcare la prossima unità selezionata](../commands/pick-up-passenger.md)** (sulla cocca): le unità salgono da una distanza massima di 6 m; la cocca aspetta chi deve imbarcarsi fino a 40 m di distanza.
  - **[Sbarcare](../commands/unload-passengers.md):** ogni passeggero viene sbarcato sulla terra più vicina. La cocca deve trovarsi accanto a un terreno su cui le truppe possano camminare.
  - **Affondamento.** Se la cocca affonda in mare aperto, tutti a bordo annegano; vicino alla costa vengono messi a riva.
- **[Consegnare risorse (cocca, porto di destinazione)](../commands/cog-set-up-drop-off-dock.md):** una linea di rifornimento via mare. La cocca aspetta al tuo porto finché non ci sono 50 merci o più, ne carica fino a 500, le porta al deposito d'oltremare di quel porto (o al tuo porto più vicino collegato da una strada al palazzo) e ricomincia.
- **[Riparare (in porto)](../commands/docking.md):** entro 25 m dal tuo porto la nave recupera 10 punti vita al secondo, per 1 legna al secondo.

## Forte contro <!-- #strong-against -->

- Niente: non ha attacchi.

## Debole contro <!-- #weak-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Navi da guerra.** La palla di una [galeazza](bombard-boat.md) le fa 25 danni a prua e 40 sulla fiancata; un [brulotto](fire-boat.md) 20 a freccia sulla fiancata, tre frecce ogni 2 s.
- **Carretti esplosivi a bordo**: se uno esplode, la cocca è distrutta.

## Consigli <!-- #tips -->

- Libera le acque con navi da guerra prima di mandare una cocca carica.
- Rivolgi la prua al nemico: armatura 25 sul fronte contro 10 sulle fiancate.
- Sbarca le truppe dove la riva è piatta e aperta, altrimenti non possono scendere.
