---
title: Controllo da agente
order: 70
translation-of: cfb1105b2d2f
---

# Controllo da agente <!-- #agent-control -->

Permette a un programma su questo computer, per esempio un assistente IA o uno script di prova, di giocare a wkbai come fai tu: muove il cursore, fa clic e preme tasti, e il gioco ne ricava ordini esattamente come fa con i tuoi. Non dà mai ordini al gioco in nessun altro modo. Disattivato per impostazione predefinita.

Quando il controllo da agente è attivo, tutti possono vederlo: «[AGENT]» dopo il nome del giocatore nella sala, una riga sotto la sala e sotto la barra superiore del gioco che dice chi lo ha attivo, una riga di chat quando viene attivato o disattivato e, sul tuo schermo, uno striscione e il cursore disegnato con l'etichetta «AGENT». Chi ospita può rifiutare questi giocatori (vedi [Giocatori agenti](../ui/frontend/multiplayer/host.md#agent-players)).

![La pagina Controllo da agente](shot:options-agent)

## Controllo da agente <!-- #agent-control -->

L'etichetta è «Controllo da agente (un programma su questo computer gioca al posto tuo)». Attivato: wkbai aspetta un programma di questo computer alla porta indicata sotto. Disattivato (predefinito): nulla può collegarsi. Si applica quando premi OK.

Finché i comandi sono del programma, il tuo mouse e la tua tastiera vengono ignorati nella finestra di gioco, tranne **Ctrl+Alt+F12** ([`agentTakeOver`](help:key/agentTakeOver)), che ti ridà i comandi; premilo di nuovo per restituirli al programma.

## La sua porta <!-- #its-port -->

L'etichetta è «La sua porta (solo 127.0.0.1)»: la porta di rete a cui si collega il programma, da 1024 a 65535. Vuoto: 7790. Possono collegarsi solo programmi su questo stesso computer.

## Limite umano: azioni al minuto <!-- #human-limit-actions-per-minute -->

L'etichetta è «Limite umano: azioni al minuto (vuoto: nessuno)»: al massimo questo numero di azioni al minuto (fino a 2.000), così il programma non può giocare più in fretta di una persona. Un'azione è la pressione di un pulsante del mouse o di un tasto (esclusi Ctrl, Maiusc e Alt). Vuoto: nessun limite.

## Modificare una mappa <!-- #changing-a-map -->

Dove funzionano i trucchi (editor di mappe, giocatore singolo in modalità trucchi, esecuzioni di prova), un programma può anche modificare la mappa tramite il controllo da agente: alzare, abbassare, spianare e levigare il terreno o creare una rampa, dipingere il suolo, aggiungere e togliere laghi, piazzare, rimuovere e spostare oggetti, controllare la mappa, muovere la visuale, annullare, ripetere e salvare. Ogni modifica è un singolo passo da annullare dell'[editor di mappe](../ui/editor/index.md#undo-and-redo), quindi anche Ctrl+Z la annulla. In una partita normale nulla di tutto questo funziona.

## Limite umano: tempo di reazione <!-- #human-limit-reaction-delay -->

L'etichetta è «Limite umano: tempo di reazione in ms (vuoto: nessuno)»: ogni cosa che il programma chiede comincia solo dopo questo numero di millisecondi (fino a 5.000), perché anche una persona ha bisogno di tempo per reagire. Vuoto: nessun ritardo.

> wkbai: il controllo da agente è una funzione propria di wkbai, per provare il gioco e per giocatori IA che giocano lealmente.
