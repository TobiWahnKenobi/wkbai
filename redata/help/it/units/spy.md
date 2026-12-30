---
title: Spia
order: 10
translation-of: f07182205d80
---

# Spia

<!-- gen:icon -->
![Spia](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 50 oro |
| Consumo di cibo | 1 |
| Punti vita | 120 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Velocità | 3 |
| Raggio visivo | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La spia agisce dietro le linee nemiche. Gira travestita da contadino, si nasconde nei carretti, incendia edifici, fa saltare le porte e attira dalla tua parte i contadini nemici. Costa 100 cibo e 50 oro alla [taverna](../buildings/tavern-wood.md), ha 120 punti vita e vede fino a 50 m, ma non combatte meglio di un contadino (colpo da 15, armatura 5).

## Abilità <!-- #abilities -->

- **Travestimento:** agli occhi del nemico una spia sembra sempre un contadino, e i soldati nemici non la attaccano di loro iniziativa. Viene smascherata quando la vede un [sacerdote](priest.md) o un vescovo (25 m), un inquisitore (70 m), una somma sacerdotessa (30 m), un arcidruido (35 m) o una spia (50 m) del nemico; allora tutti la attaccano. Quando non vede più nessuno di loro si traveste di nuovo. Esploratori e torri non la riconoscono. Per saperne di più: [travestimenti e spie](../mechanics/disguises-and-spies.md).
- **[Salire sul carretto](../commands/enter-cart.md):** la spia si nasconde in un carretto, una sola per carretto, e viaggia senza essere vista. Scende quando il carretto consegna il carico o viene distrutto. Ogni 4 secondi intravedi dove si trova il carretto.
- **[Far saltare le porte](../commands/blow-open-gates.md):** 10 secondi accanto a una porta fortificata nemica la distruggono del tutto.
- **[Spiare la fanteria](../commands/spy-on-infantry.md):** 5 secondi accanto a una caserma o a una sala dei guerrieri nemica rivelano per breve tempo sulla mappa tutti i fanti di quel giocatore.
- **[Appiccare il fuoco](../commands/arson.md):** 15 secondi accanto a un edificio nemico lo incendiano.
- **[Santa missione](../commands/start-mission.md):** se hai costruito un [monastero](../buildings/monastery.md), ogni 20 secondi il contadino nemico più vicino entro 25 m viene a pregare con la spia, raggiunge il tuo monastero e diventa un tuo [arciere](archer.md), [scudiero](mounted-spearman.md) o [lanciere](spearman.md) (finché non raggiungi il limite di popolazione). [Smettere di convertire contadini nemici](../commands/stop-mission.md) vi pone fine.

## Forte contro <!-- #strong-against -->

- **Porte fortificate ed edifici**, con i suoi trucchi più che con la lama.
- **Contadini nemici**, che la sua missione trasforma in tuoi soldati.

## Debole contro <!-- #weak-against -->

- **Clero e incantatori** che la smascherano, e a quel punto qualsiasi soldato.
- In campo aperto perde contro quasi tutto.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Taverna](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Può trasformarsi in, o far apparire:** [Arciere](archer.md), [Scudiero](mounted-spearman.md), [Lanciere](spearman.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Salire sul carretto](../commands/enter-cart.md)
- [Alt](../commands/halt.md)
- [Far saltare le porte](../commands/blow-open-gates.md)
- [Spiare la fanteria](../commands/spy-on-infantry.md)
- [Interrogare](../commands/interrogate.md)
- [Appiccare il fuoco](../commands/arson.md)
- [Attaccare](../commands/attack.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Presidiare](../commands/garrison.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
- [Santa missione](../commands/start-mission.md)
- [Smettere di convertire contadini nemici](../commands/stop-mission.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Apri una porta nemica con [Far saltare le porte](../commands/blow-open-gates.md) proprio mentre arriva il tuo esercito.
- Entra in una città nemica dentro un carretto, poi sguscia fuori quando consegna il carico.
- Prima di mandare una spia, controlla che non ci siano sacerdoti nemici: basta che uno la veda perché sia smascherata.
- I tuoi sacerdoti e le tue spie smascherano le spie nemiche; tienine qualcuno vicino alla caserma e alle porte.
