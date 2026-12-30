---
title: Inquisitore
order: 10
translation-of: 3bec3818ffc0
---

# Inquisitore

<!-- gen:icon -->
![Inquisitore](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 50 oro |
| Consumo di cibo | 6 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Attacco a distanza | 30 ogni 5 s, gittata 70 m |
| Danni agli edifici | 25 per proiettile |
| Velocità | 4 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'inquisitore è il cacciatore di streghe imperiale della [cattedrale](../buildings/cathedral-stone.md). Brucia gli eretici, esorcizza e scaccia i demoni e scaglia fuoco sacro sui nemici da 70 m. Ha 100 punti vita, armatura 5 sul fronte e un'armatura contro le frecce.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Cattedrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Statua dell'Arcangelo](../buildings/michael-statue.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Bruciare un eretico](../commands/burn-heretic.md)
- [Esorcizzare i demoni](../commands/exorcism.md)
- [Scacciare il demone](../commands/banish.md)
- [Interrogare](../commands/interrogate.md)
- [Fiamma sacra](../commands/holy-fire.md)
- [Pregare](../commands/pray-at-church.md)
- [Pregare per la rettitudine](../commands/pray-for-righteousness.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

I suoi poteri usano la sua barra di carica da 90, che si riempie da sola di circa 1 punto al secondo. I carri di rifornimenti non la riempiono.

- **[Fiamma sacra](../commands/holy-fire.md):** 15 punti di carica a tiro, quindi 6 tiri con la barra piena. Circa un tiro ogni 5 s, gittata 70 m, serve una linea di tiro libera. 30 danni e 25 danni agli edifici; le unità entro 8 m dal punto colpito ne subiscono un decimo. **Contro i demoni fa danni doppi.**
- **[Esorcizzare i demoni](../commands/exorcism.md):** 15 punti di carica, 70 m, solo su un demone. 200 danni, divisi tra i demoni di quel giocatore entro 10 m dal bersaglio: un demone solo li subisce tutti e 200.
- **[Scacciare il demone](../commands/banish.md):** 50 m, richiede almeno 20 punti di carica. Costa 1 punto di carica ogni 17 punti vita che restano al demone; se ne hai abbastanza, il demone viene rispedito al palazzo del suo proprietario.
- **[Bruciare un eretico](../commands/burn-heretic.md):** raggiunge un contadino che predica l'eresia e lo brucia.
- **[Pregare](../commands/pray-at-church.md)** in una chiesa (devozione 4: i fedeli riportano di più) e **[Pregare per la rettitudine](../commands/pray-for-righteousness.md)** in una cattedrale, che riempie la riserva per gli Atti di Dio del [vescovo](bishop.md), circa 0,9 al secondo per inquisitore.

Sono demoni l'orda farneticante, la succube, la somma sacerdotessa, l'arcidruido, il demone ragno, il verme della morte, la bestia fomoriana, gli elementali, il Behemoth e Abaddon.

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Maghi e mostri pagani.** La Fiamma sacra fa 58 danni a un [arcidruido](arch-druid.md) o a un demone ragno, 55 a una [succube](succubus.md) o a una [somma sacerdotessa](high-priestess.md), 35 perfino a un Behemoth o ad Abaddon. Un esorcismo ne fa fino a 200.
- **Arcieri**: grazie all'armatura contro le frecce, una freccia non gli fa nulla di fronte. Il gioco lo considera efficace contro arcieri e macchine d'assedio.

## Debole contro <!-- #weak-against -->

- **Soldati comuni.** Contro un cavaliere la sua Fiamma sacra fa solo 18 danni, e lui ha 100 punti vita: un cavaliere gli fa 24 danni a colpo, un proiettile 15.
- **Restare a secco**: 6 tiri, poi circa 15 s per ogni tiro nuovo.

## Consigli <!-- #tips -->

- Manda gli inquisitori contro succubi, arcidruidi, sacerdotesse e mostri nemici: è lì che rendono.
- Conserva un esorcismo per il demone più grande, o per un gruppo ben stretto.
- Tienigli davanti della fanteria pesante: non è in grado di reggere una linea.
