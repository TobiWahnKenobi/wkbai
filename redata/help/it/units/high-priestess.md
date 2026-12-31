---
title: Somma sacerdotessa
order: 10
translation-of: efb143ebc49c
---

# Somma sacerdotessa

<!-- gen:icon -->
![Somma sacerdotessa](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 50 oro |
| Consumo di cibo | 3 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 10 ogni 2 s |
| Velocità | 3,6 |
| Raggio visivo | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La somma sacerdotessa è la religiosa pagana del [bosco sacro](../buildings/temple.md). Costruisce il [cerchio di pietre](../buildings/henge.md), trasforma i soldati nemici in orde farneticanti, maledice il nemico, apre portali oscuri e può evocare un esercito fantasma. Non è una combattente: 100 punti vita e un colpo da 10.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Bosco sacro](../buildings/temple.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Solo schieramento pagano o neutrale: il pulsante scompare appena costruisci questo edificio: [Chiesa](../buildings/church-stone.md) (la via imperiale).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruisce:** [Cerchio di pietre](../buildings/henge.md)
- **Può trasformarsi in, o far apparire:** [Orda farneticante](gibbering-horde.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Costruire](../commands/build.md)
- [Alt](../commands/halt.md)
- [Creare un portale oscuro](../commands/dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Bruciare un infedele](../commands/burn-unbeliever.md)
- [Riparare (somma sacerdotessa)](../commands/high-priestess-repair.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Trasformare in Orda farneticante](../commands/summon-gibbering-horde.md)
- [Maledire](../commands/curse.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
- [Esercito fantasma](../commands/ghost-army.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

I suoi incantesimi usano una barra di carica da 60 che parte vuota e si riempie da sola di circa 1 punto al secondo: serve quindi circa un minuto per riempirla del tutto. I carri di rifornimenti non la riempiono. La maledizione arriva a 50 m, la metamorfosi a 60 m.

- **[Costruire](../commands/build.md):** costruisce il [cerchio di pietre](../buildings/henge.md). [Riparare (somma sacerdotessa)](../commands/high-priestess-repair.md) aiuta a terminare un cerchio di pietre in costruzione, a 7,5 punti al secondo; non ripara un cerchio di pietre già finito.
- **[Trasformare in Orda farneticante](../commands/summon-gibbering-horde.md):** la barra piena (60), 60 m. L'unità nemica bersaglio muore subito e al suo posto compare un branco di tue [orde farneticanti](gibbering-horde.md), una per ogni 10 punti vita che aveva. Servono 3 posti liberi nella tua popolazione. Funziona su contadini, arcieri, lancieri, picchieri, cavalieri, esploratori, miliziani, monaci e quasi tutti gli altri soldati comuni.
- **[Maledire](../commands/curse.md):** 45 punti di carica. Il bersaglio e i suoi 7 compagni più vicini entro 10 m fanno metà danni per 30 s e perdono un'eventuale benedizione.
- **[Creare un portale oscuro](../commands/dark-portal.md):** 60 punti di carica. Un passaggio verso uno dei tuoi contadini posseduti, aperto circa 120 s o finché non sono passate unità per un totale di 1200 punti vita. Serve un [Arcanum](../buildings/arcanum.md).
- **[Esercito fantasma](../commands/ghost-army.md)** e **[Bruciare un infedele](../commands/burn-unbeliever.md)** (brucia un contadino che predica l'eresia).
- **Armatura contro le frecce:** frecce e giavellotti fanno solo un quarto dei loro danni.
- **Incantesimi a vuoto:** gli incantesimi nemici falliscono se il bersaglio è un'unità entro 50 m da lei.

## Forte contro <!-- #strong-against -->

- **Unità singole potenti.** Trasformare in Orda farneticante uccide all'istante un cavaliere o un picchiere e in cambio ti dà delle orde: più robusta è la vittima, più orde ottieni.
- **Arcieri**: con l'armatura contro le frecce e l'armatura frontale 5, una freccia non le fa nulla di fronte.

## Debole contro <!-- #weak-against -->

- **Moschettieri e cavalleria.** Un proiettile le fa 15 danni, un cavaliere 24 a colpo: muore in fretta.
- **Religiosi nemici.** Un [sacerdote](priest.md), un [monaco](monk.md), un [vescovo](bishop.md), un [inquisitore](inquisitor.md), un [guerriero santo](monastic-knight.md), un [arcidruido](arch-druid.md), un'altra somma sacerdotessa, un pezzo del re, una chiesa, un monastero, una cattedrale o un tempio entro 50 m dal suo bersaglio fanno fallire i suoi incantesimi, e la carica va persa. Gli [inquisitori](inquisitor.md) la bruciano con danni doppi e possono esorcizzarla.

## Consigli <!-- #tips -->

- Sulla via pagana addestrane presto una: ti serve per il cerchio di pietre.
- Conserva la barra piena per la migliore unità del nemico, un cavaliere o un picchiere pesante.
- Tienila dietro la tua linea: è lenta (3,6) e facile da raggiungere.
