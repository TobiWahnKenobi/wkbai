---
title: Carretto
order: 10
translation-of: 8244ef2a7335
---

# Carretto

<!-- gen:icon -->
![Carretto](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 cibo, 50 legna |
| Punti vita | 400 |
| Armatura | 5 (fronte 5, fianchi 3,5, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Velocità | 5 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il carretto trasporta merci: fino a 500 tra cibo, legna e oro, da un villaggio o da un porto alle tue scorte, oppure a un edificio che accetta consegne. Ha 400 punti vita e armatura 5 sul fronte, ma il suo colpo da 15 non è una vera difesa.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Castello imperiale](../buildings/castle-celestial.md), [Castello pagano](../buildings/castle-pagan.md), [Castello rinascimentale](../buildings/castle-tech.md), [Maniero](../buildings/manor.md), [Mastio imperiale](../buildings/keep-celestial.md), [Mastio pagano](../buildings/keep-pagan.md), [Mastio rinascimentale](../buildings/keep-tech.md), [Palazzo imperiale](../buildings/palace-celestial.md), [Palazzo pagano](../buildings/palace-pagan.md), [Palazzo rinascimentale](../buildings/palace-tech.md), [Villaggio](../buildings/village-wood.md)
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
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Portare le risorse del villaggio nelle scorte](../commands/transport-resources-from-village-to-global-stocks.md)
- [Consegnare risorse (carretto, ritorno al villaggio)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Portare le risorse del villaggio nelle scorte](../commands/transport-resources-from-village-to-global-stocks.md):** fai clic destro su un villaggio o un porto. Il carretto aspetta che ci siano almeno 50 merci, le carica, le porta alla destinazione della linea di rifornimento del villaggio oppure al palazzo, magazzino o villaggio più vicino, e torna indietro. Continua così finché non gli dai un altro ordine.
- **[Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)** e **[Consegnare risorse (carretto, ritorno al villaggio)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** porta il carico a un edificio che accetta consegne.
- **Perdere il conducente.** Quando al carretto resta un quarto dei punti vita (100), il conducente viene ucciso. Il carretto si ferma, conserva il carico e ha solo 40 punti vita. Qualsiasi soldato con l'ordine [Prendere il carretto](../commands/take-cart.md) (arcieri, moschettieri, giavellottisti, barbari, cavalieri e altri) può salirci: il carretto passa al suo giocatore, di nuovo con tutti i punti vita e con il carico.
- Può essere trasportato su una [cocca](cog.md); occupa il posto di 3 soldati.

## Forte contro <!-- #strong-against -->

- Niente: è un mezzo di trasporto.

## Debole contro <!-- #weak-against -->

- **Predoni.** Cavalleria, barbari e giavellottisti uccidono in fretta il conducente; una freccia gli fa 10 danni.

## Consigli <!-- #tips -->

- I villaggi lontani dal maniero hanno bisogno di carretti per portare a casa le merci: sorveglia la strada che li collega.
- Se un carretto nemico perde il conducente, manda un arciere o un cavaliere a prenderlo, carico compreso.
- Non lasciare carretti da soli vicino al fronte.
