---
title: Arciere
order: 10
translation-of: ece76fd146b8
---

# Arciere

<!-- gen:icon -->
![Arciere](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 60 cibo, 20 legna |
| Consumo di cibo | 1 |
| Punti vita | 50 |
| Armatura | 6 (fronte 2, fianchi 1, retro 0) |
| Attacco corpo a corpo | 15 ogni 1,5 s |
| Attacco a distanza | 15 ogni 3,2 s, gittata 70 m |
| Velocità | 5,5 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'arciere è la truppa da tiro di base: 60 cibo e 20 legna alla [caserma](../buildings/barracks-stone.md), senza alcuna ricerca. Scocca frecce da 15 danni ogni 3,2 secondi fino a 70 m, ma ha solo 50 punti vita e armatura 2 sul fronte e 0 sul retro.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Caserma](../buildings/barracks-stone.md)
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
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Tenere la posizione (formazione)](../commands/hold-ground.md)
- [Tormentare il nemico](../commands/skirmish-mode.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Scoccare una freccia](../commands/fire-arrow.md)
- [Mangiare carogne](../commands/eat-carrion.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Scoccare una freccia](../commands/fire-arrow.md):** 15 danni, circa una freccia ogni 3,2 s, gittata 70 m. Se non vede direttamente il bersaglio, tira a parabola sopra muri e colline, ma con meno precisione.
- **Munizioni:** 6 frecce. Le munizioni si ricaricano da sole di circa 1 punto al secondo, e più in fretta entro 25 m da un [carro di rifornimenti](supply-wagon.md) (50 m dopo [Logistica](../upgrades/logistics.md)). Una freccia impiega circa 14 s a tornare da sola.
- **Frecce infuocate.** Dopo [Frecce infuocate](../upgrades/flaming-arrow.md) (alla [sede delle gilde](../buildings/guildhall-stone.md)), gli arcieri tirano da soli frecce infuocate contro edifici, navi e carretti esplosivi. Una freccia infuocata consuma munizioni per due frecce. L'edificio colpito può incendiarsi, a seconda della sua protezione dal fuoco, e il fuoco si propaga agli edifici entro 25 m.
- **[Tormentare il nemico](../commands/skirmish-mode.md):** arretra fino a 30 m dai nemici che si avvicinano, continuando a tirare.
- **[Prendere il carretto](../commands/take-cart.md)** e **[Mangiare carogne](../commands/eat-carrion.md)** (un arciere ferito può mangiare carne di pecora).

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Truppe senza armatura.** Una freccia fa 14 danni a un contadino o a un giavellottista, 13 a un arciere o a un moschettiere, 13 a una cacciatrice a cavallo.
- **Moschettieri**: il gioco considera gli arcieri più efficaci contro i moschettieri che viceversa, e gli arcieri possono tirare sopra i ripari, i moschettieri no.
- **Cavalleria di fianco o alle spalle**: 10 contro il fianco di un cavaliere, 14 contro il retro, invece dei 3 contro il fronte.

## Debole contro <!-- #weak-against -->

- **Armature di fronte.** Colpito di fronte, un cavaliere subisce 3 danni, un [armigero](pikeman.md) 3, un [picchiere imperiale](man-at-arms.md) 1.
- **Chiunque abbia un'armatura contro le frecce.** Macchine d'assedio, religiosi, carri di rifornimenti, elementali, il Behemoth, Abaddon e l'Arcangelo subiscono solo un quarto dei danni di una freccia: contro il fronte di un mangano non resta nulla.
- **Cavalleria pesante.** Un cavaliere uccide un arciere in due colpi (27 ciascuno); il gioco considera ogni tipo di cavalleria pesante efficace contro gli arcieri.

## Consigli <!-- #tips -->

- Metti gli arcieri dietro a lancieri o picchieri e falli tirare sopra la linea.
- Mira ai fianchi e alle spalle; di fronte, le truppe corazzate sentono appena le frecce.
- Nei combattimenti lunghi tieni vicino un carro di rifornimenti: 6 frecce finiscono in fretta.
- Contro le macchine d'assedio usa moschettieri o altre macchine, non arcieri.
