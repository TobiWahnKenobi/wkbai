---
title: Sole e latitudine
order: 85
translation-of: a8c1599f2a59
---

# Sole e latitudine <!-- #sun-and-latitude -->

La sezione **Sole e latitudine** stabilisce quanto a nord o a sud dell'equatore si trova la tua mappa. Compare in ogni modalità dell'[editor di mappe](index.md), sopra il nome della mappa.

La latitudine determina il percorso del sole e la durata del giorno secondo la stagione, nelle partite con [giorno e notte](../../mechanics/day-night.md) o con [le stagioni](../../mechanics/seasons-weather.md). Più ci si allontana dall'equatore, più il sole è basso e più sono lunghi i giorni d'estate e le notti d'inverno. Stabilisce anche quanto è alto il polo del cielo notturno, e il [clima](climate.md) calcolato per la mappa.

## La latitudine <!-- #the-latitude -->

- **Latitudine:** il cursore, da 75° S a 75° N.
- **Britannia:** imposta 53° N. Una mappa senza una latitudine propria si apre con quella della Britannia; una mappa originale si apre con la latitudine che ha nella tabella di wkbai ([le mappe originali](../../mechanics/climate.md#the-original-maps)).
- **Come…:** un elenco di luoghi da cui partire: Equatore, Sahara, Roma, Europa centrale, Londra, Edimburgo, Oslo e Circolo polare artico.

A sud dell'equatore l'estate del gioco è comunque la stagione dei giorni lunghi; a mezzogiorno il sole sta allora a nord.

## I tre giorni <!-- #the-three-days -->

Un'immagine mostra l'altezza del sole rispetto all'orizzonte nell'arco di 24 ore al solstizio d'estate, all'equinozio e al solstizio d'inverno. Sotto, per ognuno di quei giorni:

- **la durata del giorno,** oppure **sole di mezzanotte** quando il sole non tramonta, o **notte polare** quando non sorge;
- **l'altezza del sole a mezzogiorno.**

L'ultima riga traduce le ore nell'orologio del gioco: quanti minuti di luce ha un giorno di gioco al solstizio d'estate e a quello d'inverno.

| Latitudine | Giorno al solstizio d'estate | Giorno al solstizio d'inverno | Sole di mezzogiorno al solstizio d'estate |
|---|---|---|---|
| 0° (l'equatore) | 12 h | 12 h | 67° |
| 47° N (Europa centrale) | 15,7 h | 8,3 h | 66° |
| 53° N (Britannia) | 16,7 h | 7,3 h | 60° |
| 70° N | sole di mezzanotte | notte polare | 43° |

Con un giorno di gioco di 20 minuti a 53° N, sono circa 14 minuti di luce al solstizio d'estate e 6 a quello d'inverno.

## Mostra il giorno qui <!-- #preview-the-day-here -->

**Mostra il giorno qui** attiva il giorno e la notte e le stagioni, con tempo sereno, così puoi vedere il sole sulla tua mappa. Compaiono due comandi:

- **Stagione:** primavera, estate (solstizio), autunno o inverno (solstizio).
- **Ora:** l'ora del giorno, da 0 a 24 h.

L'orologio riparte dall'ora che hai impostato. Se togli la spunta, tornano le impostazioni di prima; la mappa viene salvata senza l'anteprima.

## Salvataggio <!-- #saving -->

[Salva mappa](saving.md#save-map) scrive la latitudine nel file `map.json` della mappa, come `environment.latitude` ([il formato di mappa di wkbai](map-format.md)). Vale per ogni partita iniziata su quella mappa.

> wkbai: nel gioco originale il sole si muove sempre come a 47° N. wkbai dà alle mappe originali una latitudine propria (da 35° a 62° N); le tue mappe senza latitudine restano a 47° N. Per una partita se ne può impostare un'altra con [Latitudine](../frontend/skirmish/weather.md#latitude) nella sala.
