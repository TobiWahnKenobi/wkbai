---
title: Mercante
order: 10
translation-of: 5feb42ec389e
---

# Mercante

<!-- gen:icon -->
![Mercante](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 20 oro |
| Consumo di cibo | 2 |
| Punti vita | 80 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 8 ogni 1,5 s |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il mercante trasforma la tua legna in oro. Si addestra al [magazzino](../buildings/warehouse-stone.md) per 100 cibo e 20 oro; in una [bottega](../buildings/shop-stone.md) rende una volta e mezza quanto un contadino, poi porta a casa il denaro. Ha 80 punti vita e in combattimento non vale nulla.

## Abilità <!-- #abilities -->

- **[Commerciare alla bottega](../commands/shop.md):** in una tua bottega che nessun altro sta usando, ogni giro di affari (circa 2,75 secondi) consuma 1 legna dalle tue scorte e frutta 0,42 oro (0,28 con un contadino). Il mercante porta con sé fino a 20 oro, il ricavo di circa 48 legna.
- **Banche:** sulla via di casa si ferma alla tua [banca](../buildings/bank.md), se ce n'è una entro 60 m (o più vicina del villaggio), e il carico aumenta della metà, fino a 30 oro.
- Si ferma quando finisce la legna o quando la bottega è in pausa.

## Forte contro <!-- #strong-against -->

- Nulla: combatte solo per difendersi (colpi da 8).

## Debole contro <!-- #weak-against -->

- **Tutto.** Razziatori e cavalleria leggera uccidono in fretta i mercanti, e l'[Arcangelo](michael.md), [Abaddon](abaddon.md) e il [Behemoth](behemoth.md) li mettono in fuga.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Magazzino](../buildings/warehouse-stone.md)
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
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Interrogare](../commands/interrogate.md)
- [Cambiare merci in oro](../commands/convert-goods-to-gold.md)
- [Commerciare alla bottega](../commands/shop.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- I mercanti sono una fonte d'oro costante quando le miniere si esauriscono, purché ti avanzi della legna.
- Costruisci una banca vicino alle botteghe: aumenta ogni carico della metà.
- Fai in modo che il loro tragitto sia breve e lontano dalle pattuglie nemiche.
