---
title: Comandi della registrazione
order: 100
translation-of: 457ac40b6cd2
---

# Comandi della registrazione <!-- #replay-controls -->

![I comandi della registrazione sotto la barra superiore](shot:hud-replay-controls)

Una partita registrata si rivede nella normale schermata di gioco, con una barra di comandi al centro, sotto la barra superiore. Puoi spostare la visuale, selezionare le unità per osservarle e aprire [statistiche e cronologia](chronicle.md), che mostrano tutti i giocatori. Non puoi dare ordini: i pulsanti degli ordini non ci sono. Carica una registrazione da **Carica partita > Registrazioni** (vedi [Carica partita](help:ui/frontend/load)).

## I comandi <!-- #the-controls -->

Da sinistra a destra:

- **Riproduci / pausa** (**P**). Avvia anche una registrazione [iniziata in pausa](../frontend/load.md#start-paused).
- **Le velocità** 0,5x, 1x, 2x, 4x, 8x e 16x; quella in uso è illuminata. **+** e **−** del tastierino numerico le scorrono.
- **«>> 1:00»** salta avanti di un minuto.
- **Registro** apre il [registro degli eventi](#the-event-log) (**L**).
- **Il tempo trascorso / la durata totale**, per esempio «12:40 / 25:03».

Sotto, una riga dice che cosa sta succedendo: «In pausa», «Salto in avanti a 15:00…», «Fine della registrazione», oppure «Velocità 16x (raggiunta 6,2x)» se il computer non riesce ad andare così veloce.

## La barra <!-- #the-bar -->

Sotto i pulsanti, una barra si riempie man mano che la registrazione procede. Le tacche segnano gli eventi: **rosse** per i combattimenti, **bianche** per insediamenti e giocatori. Punta una tacca per leggere l'evento; fai clic per inquadrarne il luogo.

## Saltare in avanti <!-- #jumping-ahead -->

Fai clic sulla barra **oltre** la parte già riprodotta per saltare a quel punto, o premi «>> 1:00». Il gioco corre fin lì più in fretta che può sotto i tuoi occhi, con la meta più chiara sulla barra. Una registrazione non può tornare indietro.

## Il registro degli eventi <!-- #the-event-log -->

![Il registro degli eventi della registrazione con tutti i filtri attivi](shot:hud-replay-log)

**L** o **Registro** apre una finestra che elenca tutti gli eventi annunciati finora, dal più recente, con il tempo e l'icona. Gli interruttori in cima lo filtrano: **Combattimenti**, **Insediamenti**, **Edifici**, **Unità**. Fai clic su una riga per inquadrare il luogo.

Le righe sono nella [lingua](help:option/language) che hai scelto. Se cambi lingua, quelle già nel registro restano com'erano; le nuove la seguono.

## Eventi <!-- #events -->

Mentre la registrazione procede, ogni evento viene annunciato con una riga in cima allo schermo (che svanisce dopo 6 secondi) e segnato per un po' sulla minimappa:

- battaglie (spade incrociate; una barca per una battaglia navale), assedi, scorrerie e, alla fine di una battaglia, chi ha perso quante unità;
- insediamenti fondati, edifici terminati, distrutti o catturati;
- unità addestrate (sommate per giocatore ogni 15 secondi di gioco);
- giocatori sconfitti (una croce rossa);
- eroi affermati e caduti.

> wkbai: le registrazioni e la loro riproduzione sono proprie di wkbai. La registrazione si attiva con «Registra partita» nelle impostazioni della sala.
