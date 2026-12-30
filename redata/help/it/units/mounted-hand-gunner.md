---
title: Dragone
order: 10
translation-of: b80021e41b3e
---

# Dragone

<!-- gen:icon -->
![Dragone](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 20 oro |
| Consumo di cibo | 1 |
| Punti vita | 120 |
| Armatura | 7 (fronte 1, fianchi 0, retro 0) |
| Attacco corpo a corpo | 22 ogni 2 s |
| Attacco a distanza | 20 ogni 4 s, gittata 75 m |
| Velocità | 12 |
| Raggio visivo | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il dragone è un cavaliere con un'arma da fuoco: velocità 12, 120 punti vita e un tiro da 20 ogni 4 secondi fino a 75 m, per 100 cibo e 20 oro alla [scuderia](../buildings/stables.md). Richiede la [polvere da sparo](../upgrades/celestial-gunpowder.md) e non è disponibile sulla via pagana. È cavalleria leggera, quasi senza armatura (1 sul fronte, nulla altrove).

## Abilità <!-- #abilities -->

- **[Fuoco (proiettile)](../commands/fire-bullet.md):** 13 tiri con una barra di carica piena; la barra si ricarica di circa 1 al secondo, più in fretta vicino a un [carro di rifornimenti](supply-wagon.md). Ha bisogno di una linea di tiro libera e non spara oltre colline o mura.
- **I proiettili non sono frecce:** le unità che resistono alle frecce (macchine d'assedio, sacerdoti, l'Arcangelo) subiscono da un proiettile il danno pieno, meno la loro armatura.
- **[Tormentare il nemico](../commands/skirmish-mode.md):** quando fanteria pesante, cavalleria pesante o una bestia d'assedio nemica in combattimento arriva a circa 37 m, si allontana dalla parte opposta e continua a sparare. Non lo fa in formazione, né quando ha davanti, a poca distanza, una tua staccionata o la tua fanteria pesante. [Tenere la posizione](../commands/hold-ground.md) disattiva questo comportamento.
- **[Seguire la prossima unità selezionata](../commands/follow.md)** lo tiene accanto a un'altra unità.

## Forte contro <!-- #strong-against -->

- **Fanteria pesante, lenta**, che il gioco considera il bersaglio ideale della cavalleria leggera: 12 a tiro sul fronte di un [lanciere](spearman.md), 19 alle spalle, e il lanciere non può raggiungerlo.
- **Macchine d'assedio e sacerdoti**: 15 a tiro contro un [mangano](mangonel.md), al quale un arciere non fa nulla.
- **Fanteria leggera**: 18 a tiro contro un [arciere](archer.md).

## Debole contro <!-- #weak-against -->

- **Cavalleria pesante**: un [cavaliere](knight.md) infligge 28 a colpo e lo uccide in cinque.
- **Qualsiasi corpo a corpo**: il suo colpo vale 22, ma con armatura 1 perde ogni scontro ravvicinato.
- **Arcieri**: un [arciere](archer.md) infligge 14 a tiro.
- Colline, mura e boschi che gli tolgono la visuale.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Scuderia](../buildings/stables.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Polvere da sparo](../upgrades/celestial-gunpowder.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](../buildings/maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Tenere la posizione (formazione)](../commands/hold-ground.md)
- [Tormentare il nemico](../commands/skirmish-mode.md)
- [Seguire la prossima unità selezionata](../commands/follow.md)
- [Interrogare](../commands/interrogate.md)
- [Fuoco (proiettile)](../commands/fire-bullet.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Allenarsi](../commands/train.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Avvicinati, spara, allontanati: è un razziatore, non un'unità di linea. Lascia attivo Tormentare il nemico, così arretra da solo davanti alle truppe pesanti.
- Spara alle macchine d'assedio e al clero nemico, che gli arcieri scalfiscono appena.
- Tienigli vicino i tuoi lancieri per respingere la cavalleria.
