---
title: Riparare il muro
order: 10
translation-of: af224aa61494
---

# Riparare il muro

## Ruolo <!-- #role -->

The [Sapper](../units/sapper.md)'s way of mending damaged walls and gatehouses. Right-click a damaged wall piece or gatehouse; the cursor shows the repair cursor.

## Funzionamento <!-- #how-it-works -->

- **Target:** a finished, damaged wall piece, corner or gatehouse that isn't burning.
- **Speed:** each sapper adds 3 strength a second. A [Stockade](../buildings/stockade.md) piece (100 strength) takes a lone sapper about 33 seconds from nothing.
- **Cost:** like [Repair](repair.md): a full repair costs half of the piece's repair price, paid step by step from your stock (a Stockade piece: 15 materials).
- **Short of wood:** the sapper then waits, checks every 5 seconds, and goes back to work once you have more than 50 materials.
- **Afterwards:** he goes on to the nearest damaged wall piece or gatehouse within 100 m that has fewer than two workers, and stops when none is left.

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Zappatore](../units/sapper.md)
- Nessun pulsante proprio: si dà con un clic destro sul bersaglio (vedi [Dare ordini](../controls/orders.md#the-right-click)).
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

