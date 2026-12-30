---
title: Zappatore
order: 10
translation-of: 873e65f8e7b7
---

# Zappatore

<!-- gen:icon -->
![Zappatore](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 150 cibo, 25 oro |
| Consumo di cibo | 1 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Danni agli edifici | 20 per colpo |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Lo zappatore è il geniere dell'esercito. Costruisce macchine d'assedio ([arieti](battering-ram.md), [torri d'assedio](siege-tower.md), [trabucchi](trebuchet.md), [lanciarazzi](rocket-launcher.md)), [staccionate](../buildings/palings.md) di legno, [fantocci da addestramento](../buildings/training-dummy.md) e mine esplosive, e ripara le macchine sul campo. Costa 150 cibo e 25 oro all'[armeria](../buildings/armoury-stone.md) e ha 100 punti vita; i suoi colpi tolgono 20 di solidità agli edifici.

## Abilità <!-- #abilities -->

- **Mina esplosiva:** dopo la ricerca [Mina esplosiva](../upgrades/explosive-mine.md) (100 oro all'armeria) ogni zappatore può piazzare una [mina](../buildings/explosive-mine.md), gratis e in mezzo secondo. Se ne piazza una nuova, la vecchia scompare; e la mina scompare se lo zappatore muore.
- **[Mina esplosiva](../commands/detonate-mine.md) (far esplodere):** lo zappatore accende una miccia che corre fino alla mina. Lo scoppio colpisce ogni unità ed edificio entro 30 m, di qualsiasi schieramento, togliendo fino a 480 punti vita e 300 di solidità al centro, meno a maggiore distanza. Poi lo zappatore può piazzarne un'altra.
- **[Disinnescare](../commands/defuse-mine.md):** 5 secondi accanto a una mina qualsiasi la eliminano.
- **[Riparare (unità)](../commands/repair-character.md):** ripara macchine d'assedio, carri e barche, 3 punti vita alla volta per 1 legna.
- **[Riparare (zappatore)](../commands/sapper-repair.md):** accelera la costruzione delle tue staccionate.
- **Le staccionate** (20 legna, 5 secondi per costruirle) sono barriere che nessuna unità può attraversare. Quando ne hanno una davanti, i tuoi arcieri non arretrano davanti al nemico.

## Forte contro <!-- #strong-against -->

- **Mura ed edifici**, grazie alle macchine che costruisce e alle sue mine.
- **Truppe ammassate** che passano sopra una mina.

## Debole contro <!-- #weak-against -->

- **Qualsiasi soldato**: ha 100 punti vita e armatura 5.
- **Le tue stesse truppe** vicino alla sua mina: lo scoppio non risparmia nessuno.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Armeria](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruisce:** [Mina esplosiva](../buildings/explosive-mine.md), [Fantoccio da addestramento](../buildings/training-dummy.md), [Staccionata](../buildings/palings.md), [Ariete](battering-ram.md), [Torre d'assedio](siege-tower.md), [Trabucco](trebuchet.md), [Lanciarazzi](rocket-launcher.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Mina esplosiva](../commands/detonate-mine.md)
- [Disinnescare](../commands/defuse-mine.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Riparare (unità)](../commands/repair-character.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Costruire](../commands/build.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Riparare (zappatore)](../commands/sapper-repair.md)
- [Terminare l'edificio](../commands/finish-building.md)
- [Terminare il muro](../commands/finish-wall.md)
- [Riparare il muro](../commands/repair-wall.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Porta gli zappatori con l'esercito: le macchine d'assedio si costruiscono sul posto, vicino alle mura che vuoi abbattere.
- Piazza una mina sotto una porta o in un passaggio stretto, porta i tuoi uomini oltre i 30 m e falla esplodere quando il nemico ci sta sopra.
- Circonda gli arcieri di staccionate, così la cavalleria non può raggiungerli.
