---
title: Sacerdote
order: 10
translation-of: 079456174683
---

# Sacerdote

<!-- gen:icon -->
![Sacerdote](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 150 cibo, 150 legna |
| Consumo di cibo | 4 |
| Punti vita | 80 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Velocità | 4 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il sacerdote è l'uomo di fede dell'Impero, addestrato alla [chiesa](../buildings/church-stone.md) per 150 cibo e 150 legna. Raddoppia il danno delle tue truppe, brucia i demoni, smaschera spie e succubi e fa rendere di più i tuoi contadini. Ha solo 80 punti vita e un colpo da 15, ma le frecce gli fanno poco: subisce un quarto del loro danno.

## Abilità <!-- #abilities -->

- **Carica:** i suoi incantesimi usano una barra di carica di 60, che si ricarica di circa 1 al secondo.
- **[Benedire](../commands/bless.md)** (60 punti di carica, raggio 50 m): il bersaglio e fino a 7 suoi alleati più vicini, entro 20 m, infliggono **danni doppi**, in corpo a corpo e a distanza, per 30 secondi. Una benedizione toglie anche una maledizione. Un sacerdote che [protegge](../commands/guard.md) un'unità la benedice da solo quando ha la carica.
- **[Esorcizzare i demoni](../commands/exorcism.md)** (15 punti di carica, raggio 70 m): 100 danni a un'unità demoniaca, ripartiti con le unità demoniache dello stesso giocatore entro 10 m da essa. Sono demoniache la [succube](succubus.md), la [somma sacerdotessa](high-priestess.md), l'[arcidruido](arch-druid.md), gli elementali, la [bestia fomoriana](rock-thrower.md), il [verme della morte](infernal-engine.md), il [demone ragno](horde-spewer.md), l'[orda farneticante](gibbering-horde.md), il [Behemoth](behemoth.md) e [Abaddon](abaddon.md).
- **[Bruciare un eretico](../commands/burn-heretic.md):** brucia un eretico che predica (un contadino posseduto da una succube) e libera i contadini che lo ascoltavano. Non serve carica.
- **Smascherare:** le spie, le succubi e i contadini posseduti del nemico che entrano nel suo raggio visivo (25 m) perdono il travestimento.
- **Protezione sacra:** gli incantesimi nemici (Ammaliare, Possedere, Furia berserker) falliscono sulle tue unità entro 50 m da lui.
- **[Pregare](../commands/pray-at-church.md):** indicagli una chiesa che nessun altro sta usando. Finché vi prega, i tuoi contadini si fermano a pregare in quella chiesa ogni sette consegne e ne escono capaci di portare 1 unità di merci in più.
- **[Pregare per la rettitudine](../commands/pray-for-righteousness.md):** nella tua cattedrale, o presso l'edificio in cui si sta evocando l'Arcangelo, accelera i tempi (0,3 ogni 1,1 secondi).

## Forte contro <!-- #strong-against -->

- **Demoni e incantatori pagani**: un esorcismo toglie 100 punti vita a una [succube](succubus.md) isolata (che ne ha 100).
- **Spie e contadini posseduti**, che smaschera.
- **Arcieri**: le loro frecce lo graffiano appena.

## Debole contro <!-- #weak-against -->

- **Qualsiasi soldato che lo raggiunga**, soprattutto cavalleria e moschettieri (i proiettili fanno il danno pieno, meno la sua armatura di 5).
- Un demone in mezzo a un gruppo divide l'esorcismo con gli altri, quindi ognuno subisce meno.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Chiesa](../buildings/church-stone.md)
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
- [Esorcizzare i demoni](../commands/exorcism.md)
- [Interrogare](../commands/interrogate.md)
- [Bruciare un eretico](../commands/burn-heretic.md)
- [Benedire](../commands/bless.md)
- [Attaccare](../commands/attack.md)
- [Pregare](../commands/pray-at-church.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Pregare per la rettitudine](../commands/pray-for-righteousness.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- [Benedici](../commands/bless.md) la prima linea poco prima dell'urto con il nemico; 30 secondi di danni doppi decidono quasi ogni battaglia.
- Contro i pagani tieni un sacerdote con ogni esercito: smaschera le succubi e fa fallire i loro incantesimi.
- Esorcizza i demoni isolati; contro un gruppo il danno si disperde.
- Un sacerdote inattivo mettilo a [pregare](../commands/pray-at-church.md) in città.
