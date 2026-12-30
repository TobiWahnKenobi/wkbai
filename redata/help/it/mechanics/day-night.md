---
title: Giorno e notte
order: 130
translation-of: 9f27cdafb18e
---

# Giorno e notte <!-- #day-and-night -->

> **wkbai.** Il giorno e la notte sono un'aggiunta di wkbai. Nel gioco originale è sempre mezzogiorno. Sono disattivati finché non li attivi nella scheda *Stagioni e tempo* della sala ([la scheda del tempo](../ui/frontend/skirmish/weather.md)), e la campagna non li ha mai.

![Un giorno e una notte: il raggio visivo e la giornata dei contadini](../../img/mechanics/day-night.svg)

## L'orologio <!-- #the-clock -->

- **Durata del giorno:** un giorno intero con la sua notte dura da 2 a 240 minuti di tempo di gioco (20 per impostazione predefinita).
- **Ora di inizio:** da 0 a 23 (le 8 del mattino per impostazione predefinita). L'orologio resta fermo finché la mappa non è del tutto caricata sul tuo schermo, per quanto tempo ci voglia, quindi una nuova partita comincia all'ora di inizio del giorno 1; se durante il caricamento chiedi una pausa, resta in vigore. Un salvataggio caricato riprende dall'ora in cui è stato salvato.
- **Il sole** sorge a est e tramonta a ovest, all'altezza che corrisponde alla latitudine della mappa: quella della mappa stessa ([Sole e latitudine](../ui/editor/latitude.md)), per una mappa originale quella della tabella di wkbai ([le mappe originali](climate.md#the-original-maps)), altrimenti 47° nord; nella sala puoi impostarne un'altra ([Latitudine](../ui/frontend/skirmish/weather.md#latitude)). Senza stagioni il sole sta come all'equinozio (12 ore di luce). Con le stagioni, un giorno d'estate è più lungo (circa 16 ore su 24) e uno d'inverno più corto (circa 8): con un giorno di 20 minuti, circa 13 e 7 minuti di luce.
- **Le ombre** seguono il sole per tutto il giorno. Quando fa buio, nelle case vicine alla visuale si accendono le finestre.
- L'interfaccia mostra l'ora del giorno ([la barra superiore](../ui/hud/top-bar.md)).

## La visuale di notte <!-- #night-sight -->

Di notte le unità vedono meno lontano, a meno che il punto che guardano non sia illuminato. La regola è uguale per tutti i giocatori, IA compresa.

- **Lontano dalla luce** il raggio visivo si riduce al crepuscolo e torna a crescere all'alba. Di quanto dipende dalla [luna](#the-moon): fino a **0,40** della portata diurna in una notte senza chiaro di luna, e fino a **0,70** con la luna piena alta in un cielo sereno.
- **Le nuvole** nascondono la luna: con la luna piena il valore è circa 0,55 in una notte nuvolosa, e meno sotto un cielo coperto.
- **Nebbia, pioggia e neve** lo riducono ancora, di notte come di giorno ([la visuale con il maltempo](seasons-weather.md#sight-in-bad-weather)), e lo stesso fanno, dove si trovano, la nebbia mattutina, la nebbia marina e le nubi sulle colline, se nella sala sono attivati i [tipi di nebbia](seasons-weather.md#the-kinds-of-fog). Non scende mai sotto 0,3, o sotto 0,25 in una nebbia con i tipi di nebbia attivati. Se sono disattivati, una notte nebbiosa arriva a 0,3 senza luna e a circa 0,35 con la luna piena.
- **Luce:** un bersaglio entro 20 m da un qualsiasi edificio costruito, o entro 40 m da uno in fiamme, si vede alla portata piena.
- **La gittata** non si accorcia: di notte un arciere può tirare altrettanto lontano, ma solo a ciò che vede.
- La nebbia di guerra sul tuo schermo segue la stessa regola ([nebbia di guerra](fog-of-war.md)).

## La luna <!-- #the-moon -->

- **Naturale** (predefinita): la luna attraversa le sue fasi in un mese di 29,5 giorni di gioco, a partire dalla fase che aveva il primo giorno della stagione iniziale.
- **Una fase fissa:** una delle otto fasi per tutta la partita.
- **La sua luce** cade sul terreno e allunga la [visuale di notte](#night-sight): più il suo disco è illuminato e più è alta, più lontano vedono tutti. Una luna nuova, una luna non ancora sorta o già tramontata e una luna dietro nuvole spesse non danno quasi niente.

## Che cosa cambia di notte <!-- #what-night-does-to-play -->

- **I contadini dormono** al chiuso di notte, se l'opzione è attivata, e fino all'alba non portano niente: vedi [i contadini di notte e d'inverno](peasant-lodging.md).
- **Le incursioni** sono più facili: i nemici vedono meno di ciò che arriva, soprattutto in una notte senza luna o nebbiosa, e i campi di una città addormentata sono deserti.
- **L'IA** conosce la notte: l'IA di wkbai può trattenere le sue ondate fino al buio, o mandarle proprio allora.

![La stessa città a mezzogiorno e a mezzanotte con la luna piena](shot:mech-night-town)
