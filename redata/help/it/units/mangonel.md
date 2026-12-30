---
title: Mangano
order: 10
translation-of: 092c78d3f829
---

# Mangano

<!-- gen:icon -->
![Mangano](game:interface/icons/characters/tech_mangonel.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 200 legna |
| Consumo di cibo | 2 |
| Punti vita | 200 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 30 ogni 2 s |
| Attacco a distanza | 30 ogni 7 s, gittata 90 m |
| Danni agli edifici | 40 per proiettile |
| Velocità | 3,7 |
| Raggio visivo | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il mangano è la prima catapulta d'assedio che puoi addestrare, senza alcuna ricerca: 200 punti vita e una pietra da 30 (40 contro gli edifici) ogni 7 secondi circa, da 15 m fino a 90 m di distanza. Costa 200 cibo e 200 legna all'[armeria](../buildings/armoury-stone.md). Non può entrare nei boschi o nel terreno roccioso.

## Abilità <!-- #abilities -->

- **[Fuoco (mangano)](../commands/fire-mangonel.md):** se il bersaglio è fuori gittata, si avvicina da solo. Ogni pietra ferisce anche tutte le unità entro 8 m dal punto d'impatto, comprese le tue e quelle dei tuoi alleati, per un decimo del suo danno meno l'armatura di ciascuna.
- **Munizioni:** una barra di carica piena vale tre pietre; la barra si ricarica di circa 1 al secondo, e molto più in fretta vicino a un [carro di rifornimenti](supply-wagon.md). Dopo le prime tre, quindi, lancia circa una pietra ogni 19 secondi.
- **Le frecce** gli fanno solo un quarto del loro danno; e a chi si avvicina assesta persino un colpo da 30.

## Forte contro <!-- #strong-against -->

- **Altre macchine d'assedio**, che il gioco considera i bersagli migliori per un'arma d'assedio: arieti, trabucchi, lanciarazzi, torri d'assedio.
- **Torri e mura**: ogni pietra toglie 40 di solidità, da oltre la gittata della maggior parte delle torri.
- **Fanteria ammassata**: 22 a pietra sul fronte di un [lanciere](spearman.md), più il danno ad area su chi gli sta accanto.
- **Arcieri**, le cui frecce lo scalfiscono appena.

## Debole contro <!-- #weak-against -->

- **Cavalleria**: un [cavaliere](knight.md) infligge 24 a colpo (armatura 5 sul fronte, quasi nulla alle spalle), e il mangano non può tirare a meno di 15 m.
- **Moschettieri e dragoni**: i loro proiettili fanno 15 a tiro.
- **I tuoi stessi uomini**: il danno ad area colpisce le truppe che combattono vicino al bersaglio.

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
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Interrogare](../commands/interrogate.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Fuoco (mangano)](../commands/fire-mangonel.md)
- [Attaccare](../commands/attack.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Tienilo dietro le truppe: non può colpire nulla a meno di 15 m.
- Usa le prime tre pietre su ciò che conta di più; poi rallenta finché un carro di rifornimenti non lo ricarica.
- Fallo proteggere dai lancieri contro la cavalleria.
