---
title: Esploratore
order: 10
translation-of: f238741e37e9
---

# Esploratore

<!-- gen:icon -->
![Esploratore](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 60 cibo |
| Consumo di cibo | 1 |
| Punti vita | 50 |
| Armatura | 5 (fronte 1, fianchi 0, retro 0) |
| Attacco corpo a corpo | 4 ogni 2 s |
| Velocità | 8 |
| Raggio visivo | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'esploratore esplora. È veloce (velocità 8) e vede fino a 100 m (raggio visivo 20), più lontano di ogni altra unità a piedi o a cavallo, ma ha solo 50 punti vita e un colpo da 4. Si addestra alla [stazione commerciale](../buildings/trading-post.md) per 60 cibo. Può salire su pendii di montagna inaccessibili alle altre unità.

## Abilità <!-- #abilities -->

- **[Perlustrare](../commands/recon.md):** l'esploratore esplora da solo, puntando alla base nemica meno esplorata. Quando una torre, un forte, una porta fortificata, una residenza, un arciere o un cavaliere leggero del nemico lo vede per la prima volta, arretra di 100 m e prova un'altra strada, ed evita i luoghi in cui si è spaventato. Sotto la metà dei punti vita torna a casa a curarsi, se hai un carro di rifornimenti o un monastero.
- **[Smettere di esplorare](../commands/stop-recon.md)** ti ridà il controllo.
- **Avvisi:** quando non esplora da solo, dà l'allarme ogni volta che vede un soldato nemico. Non riconosce una spia travestita.
- **[Cannocchiale](../upgrades/telescope.md):** dopo questa ricerca (100 oro all'[osservatorio](../buildings/observatory.md)) un esploratore fermo punta il cannocchiale e vede al doppio della distanza, 200 m.

## Forte contro <!-- #strong-against -->

- Nulla in combattimento.

## Debole contro <!-- #weak-against -->

- **Tutto.** Il gioco considera gli esploratori un bersaglio ideale per la cavalleria leggera, che è più veloce.
- **Torri:** con 50 punti vita non dura molto vicino a una torre.
- L'[Arcangelo](michael.md), [Abaddon](abaddon.md) e il [Behemoth](behemoth.md) mettono in fuga gli esploratori inattivi.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Stazione commerciale](../buildings/trading-post.md)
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
- [Prendere il carretto](../commands/take-cart.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Perlustrare](../commands/recon.md)
- [Smettere di esplorare](../commands/stop-recon.md)
- [Allenarsi](../commands/train.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Mandalo presto a [perlustrare](../commands/recon.md) per scoprire dove costruisce il nemico.
- Con il cannocchiale, metti degli esploratori in cima alle colline lungo le vie da cui arriva il nemico: sono vedette a buon mercato.
- Lasciane uno fermo vicino al tuo confine perché ti avverta degli attacchi.
