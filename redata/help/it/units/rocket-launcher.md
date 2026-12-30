---
title: Lanciarazzi
order: 10
translation-of: a64f5d62baec
---

# Lanciarazzi

<!-- gen:icon -->
![Lanciarazzi](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 500 legna, 500 oro |
| Tempo di costruzione | 80 s |
| Consumo di cibo | 2 |
| Punti vita | 400 |
| Armatura | 5 (fronte 5, fianchi 5, retro 5) |
| Attacco corpo a corpo | 20 ogni 6 s |
| Raggio visivo | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il lanciarazzi spara razzi che ignorano l'armatura. Lo costruisce uno [zappatore](sapper.md) per 500 legna e 500 oro in 80 secondi, dopo la ricerca [Razzi da guerra](../upgrades/rocketry.md). Ha 400 punti vita e armatura 5, e appena costruito è agganciato: per tirare va piazzato, e finché è piazzato non può muoversi.

## Abilità <!-- #abilities -->

- **[Lanciare un razzo](../commands/fire-rocket.md):** da 25 m fino a 200 m di distanza. Un razzo toglie 150 punti vita e 250 di solidità a tutto ciò che si trova entro 10 m dal punto d'impatto, e 60 punti vita e 80 di solidità a tutto ciò che si trova entro 30 m. L'unità o l'edificio colpito in pieno perde altri 150 e 250. Armatura, ricerche e resistenza alle frecce non contano, e colpisce anche le unità tue e alleate.
- **Munizioni:** un razzo per ogni barra di carica piena; la barra si ricarica in circa 38 secondi, più in fretta vicino a un [carro di rifornimenti](supply-wagon.md).
- **[Agganciare](../commands/limber.md)** (5 secondi) lo prepara a muoversi a velocità 3; **[Piazzare](../commands/unlimber.md)** lo rimette in posizione. Finché è agganciato non può tirare.
- Quando è piazzato, le frecce gli fanno solo un quarto del loro danno.

## Forte contro <!-- #strong-against -->

- **Formazioni compatte**: un solo razzo può devastare un intero blocco di uomini.
- **Bersagli molto corazzati**: l'[Arcangelo](michael.md), i giganti, gli elefanti e la [legione di non morti](undead-legion.md) subiscono il danno pieno.
- **Edifici**: toglie 580 di solidità all'edificio colpito in pieno.

## Debole contro <!-- #weak-against -->

- **Cavalleria**: un [cavaliere](knight.md) infligge 24 a colpo, e il lanciarazzi non può tirare a meno di 25 m né fuggire quando è piazzato.
- **Tiro lento**: un razzo ogni 38 secondi.
- **Le tue stesse truppe** vicino al bersaglio.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Costruito da:** [Zappatore](sapper.md) (la macchina si monta sul posto come un edificio e poi si mette in moto)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Razzi da guerra](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Interrogare](../commands/interrogate.md)
- [Agganciare](../commands/limber.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Lanciare un razzo](../commands/fire-rocket.md)
- [Alt](../commands/halt.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Piazzare](../commands/unlimber.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Usa [Agganciare](../commands/limber.md) per spostarlo e [Piazzare](../commands/unlimber.md) per tirare; decidi prima dove metterlo.
- Tira sulle formazioni nemiche prima che le tue truppe arrivino al contatto, mai in una mischia.
- Sorveglialo da vicino: una volta piazzato non può fuggire.
