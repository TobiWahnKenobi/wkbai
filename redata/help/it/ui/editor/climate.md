---
title: Clima
order: 86
translation-of: 1c3dbbbc16d1
---

# Clima <!-- #climate -->

La sezione **Clima** imposta il [clima](../../mechanics/climate.md) della mappa: la durata, le temperature e il tempo delle stagioni, e le piene dei suoi fiumi, nelle partite con le stagioni attive. Compare in ogni modalità dell'[editor di mappe](index.md), sotto [Sole e latitudine](latitude.md); fai clic sul titolo per aprirla. Nella sala si può scegliere un altro clima per una partita ([Clima](../frontend/skirmish/weather.md#climate)).

## Classe <!-- #class -->

- **In base a latitudine e mappa:** il gioco ricava il clima dalla latitudine e dalle caselle della mappa ogni volta che si gioca, quindi segue le tue modifiche.
- **Classico (le stagioni del gioco):** quattro stagioni uguali a circa 12, 24, 11 e −3 °C e il tempo proprio del gioco, come nel gioco originale. Nella mappa salvata resta Classico.
- **Uno dei dieci climi** (da Temperato oceanico a Subartico, e Subartico marittimo): quel clima, qualunque cosa dica la mappa.

**Secondo la mappa** indica il clima che risulta dalla latitudine e dalle caselle, e perché: per esempio «Secondo la mappa: Mediterraneo (38,0 N: 31% mare, 4% foresta, 6% deserto, 0% neve, dislivello 45 m)», con «, montagna» dopo il clima su una mappa dai forti dislivelli e «un fiume che viene da fuori» dove un fiume entra dal bordo.

## Misura di nuovo <!-- #measure-again -->

Misura di nuovo le caselle della mappa (mare, acqua, foresta, sabbia e neve, altezze e pendenze, un fiume che entra dal bordo) dopo che le hai modificate, e aggiorna ciò che dice la mappa.

## L'anno <!-- #the-year -->

Una barra dell'anno: la quota di ogni stagione e la sua temperatura media. Il clima monsonico e quello della foresta pluviale mostrano una stagione secca e una delle piogge.

## Il grafico <!-- #the-chart -->

L'anno in un grafico: in **arancione** la temperatura media, in **blu** quanto è piovosa ogni stagione e in **ciano** la [piena annuale](../../mechanics/climate.md#the-annual-flood), dove il clima ne ha una. Le linee segnano il solstizio d'estate e quello d'inverno.

## Piene, disgelo e foresta <!-- #floods-snowmelt-and-forest -->

Sotto il grafico, gli effetti del clima sull'acqua:

- **La piena annuale** (in un'oasi fluviale): di quanto il fiume sale da monte ogni anno, e che i campi che ha coperto rendono il 25% in più per un anno.
- **Disgelo:** quanta piena porta in primavera un inverno nevoso.
- **La foresta** trattiene la pioggia: di quanto le piene sono più basse e più lente.

## Salvataggio <!-- #saving -->

[Salva mappa](saving.md#save-map) scrive il clima nel file `map.json` della mappa, come `environment.climate` ([il formato di mappa di wkbai](map-format.md)): Classico come `classic`, **In base a latitudine e mappa** come `auto`. Anche una cartella di mappa senza questa chiave si gioca come `auto`.

Su una mappa originale, l'editor prende la latitudine dalla tabella di wkbai per le mappe originali ([le mappe originali](../../mechanics/climate.md#the-original-maps)).

> wkbai: il gioco originale non ha un clima.
