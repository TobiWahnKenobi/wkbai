---
title: Torre d'assedio
order: 10
translation-of: cb16bbfa7590
---

# Torre d'assedio

<!-- gen:icon -->
![Torre d'assedio](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 legna |
| Tempo di costruzione | 30 s |
| Consumo di cibo | 1 |
| Punti vita | 600 |
| Armatura | 5 (fronte 15, fianchi 15, retro 15) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Velocità | 3,5 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La torre d'assedio porta i fanti oltre un muro. La costruisce uno [zappatore](sapper.md) in 30 secondi. Ha 600 punti vita, armatura 15 su ogni lato finché è chiusa, e dalle frecce subisce solo un quarto del danno.

## Abilità <!-- #abilities -->

- **[Accostare la torre d'assedio al muro](../commands/siege-tower-dock-with-wall.md):** indica un tratto di palizzata o di mura di pietra. La torre lo raggiunge, si apre e si mette di fronte al muro. Se un'altra torre occupa già quel tratto, sceglie il più vicino libero entro 25 m.
- **Finché è aperta** non può muoversi e la sua armatura scende a 5 su ogni lato.
- **[Salire dalla torre d'assedio](../commands/scale-siege-tower.md):** i tuoi fanti salgono uno dopo l'altro sulla torre aperta e scendono circa 10 m più in là, dall'altra parte del muro. Possono salire arcieri, cacciatrici, moschettieri, lancieri, armigeri, guerriere dell'alba, mercenari, barbari, zappatori e anche esploratori; le unità a cavallo no. Solo le truppe del proprietario della torre possono usarla.
- **[Chiudere la torre d'assedio](../commands/close-siege-tower.md)** la richiude, così può muoversi di nuovo.

## Forte contro <!-- #strong-against -->

- **Mura**: fa passare le truppe oltre un muro senza abbatterlo.

## Debole contro <!-- #weak-against -->

- **Qualsiasi attacco mentre è aperta** (armatura 5).
- **Macchine d'assedio pesanti**: pietre di trabucco, razzi e mine.
- Non ha un vero attacco proprio (5 a colpo).

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Costruito da:** [Zappatore](sapper.md) (la macchina si monta sul posto come un edificio e poi si mette in moto)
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
- [Accostare la torre d'assedio al muro](../commands/siege-tower-dock-with-wall.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
- [Chiudere la torre d'assedio](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Prima di mandare gli uomini dall'altra parte, elimina i difensori del muro con le truppe da tiro.
- Fai salire gli uomini in un flusso continuo e radunali oltre il muro prima di combattere.
- Usa [Chiudere la torre d'assedio](../commands/close-siege-tower.md) appena le truppe sono passate, per ridarle la sua armatura.
