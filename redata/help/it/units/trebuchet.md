---
title: Trabucco
order: 10
translation-of: a4452e819bf2
---

# Trabucco

<!-- gen:icon -->
![Trabucco](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 500 legna |
| Tempo di costruzione | 40 s |
| Consumo di cibo | 2 |
| Punti vita | 300 |
| Armatura | 5 (fronte 5, fianchi 5, retro 5) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Attacco a distanza | 75 ogni 12 s, gittata 160 m |
| Danni agli edifici | 65 per proiettile |
| Velocità | 2 |
| Raggio visivo | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il trabucco è un'enorme catapulta d'assedio: pietre da 75 (65 contro gli edifici) ogni 12 secondi circa, da 20 m fino a 160 m di distanza. Lo costruisce uno [zappatore](sapper.md) per 200 cibo e 500 legna dopo la ricerca [Trabucco](../upgrades/trebuchet.md) all'[osservatorio](../buildings/observatory.md); la costruzione richiede 40 secondi. Un trabucco costruito così ha 400 punti vita (i 300 della tabella appartengono a un'altra versione presente nei dati del gioco), armatura 5 su ogni lato, e **non può muoversi**.

![Un trabucco tira contro una torre nemica](shot:gamedata-trebuchet)

## Abilità <!-- #abilities -->

- **[Fuoco (trabucco)](../commands/fire-trebuchet.md):** non si avvicina a un bersaglio fuori gittata e non tira a nulla che sia a meno di 20 m. Ogni pietra ferisce anche tutte le unità entro 8 m dal punto d'impatto, comprese le tue e quelle dei tuoi alleati, per un decimo del suo danno meno l'armatura di ciascuna.
- **Munizioni:** una barra di carica piena vale quattro pietre; la barra si ricarica di circa 1 al secondo, e molto più in fretta vicino a un [carro di rifornimenti](supply-wagon.md). Dopo le prime quattro, quindi, lancia circa una pietra ogni 33 secondi.
- **[Fuoco greco](../upgrades/greek-fire.md) e [Proiettili esplosivi](../upgrades/grapeshot.md):** dopo queste ricerche lancia invece vasi incendiari o mitraglia, un tiro per ogni barra piena. Il fuoco greco incendia gli edifici entro 10 m.
- Le frecce gli fanno solo un quarto del loro danno.
- Demolire un trabucco restituisce metà della legna e del cibo, meno se è danneggiato.

## Forte contro <!-- #strong-against -->

- **Torri, forti e mura**: con i suoi 160 m di gittata li colpisce da fuori della loro portata.
- **Altre macchine d'assedio**, per il gioco i bersagli preferiti delle armi d'assedio.
- **Truppe ammassate**: 67 a pietra sul fronte di un [lanciere](spearman.md), 60 su quello di un [picchiere imperiale](man-at-arms.md).

## Debole contro <!-- #weak-against -->

- **Cavalleria**: un [cavaliere](knight.md) infligge 24 a colpo, e il trabucco non può fuggire né tirare da vicino.
- **Moschettieri**: i proiettili fanno 15 a tiro.
- **Lanciarazzi** (200 m) e trabucchi nemici hanno una gittata maggiore o uguale alla sua.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Costruito da:** [Zappatore](sapper.md) (la macchina si monta sul posto come un edificio e poi si mette in moto)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Trabucco](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Fuoco (trabucco)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- La sua gittata gli permette di distruggere torri e forti senza entrare nella loro portata.
- Una volta costruito non può muoversi: fallo costruire dove vuoi usarlo, entro 160 m dal bersaglio.
- Lasciagli accanto dei lancieri; contro la cavalleria è indifeso.
