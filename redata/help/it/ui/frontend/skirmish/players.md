---
title: Scheda Giocatori
order: 10
translation-of: 9d20ad93f9a0
---

# Scheda Giocatori <!-- #players-tab -->

Chi gioca in ogni posizione di partenza della mappa: tu, un generale IA o nessuno. Ogni posizione ha anche un colore e una squadra.

![La scheda Giocatori con tre generali IA](shot:frontend-skirmish-players)

## Posizioni di partenza <!-- #start-positions -->

L'elenco in alto a sinistra ha una riga per ogni posizione di partenza, numerata come sulla mappa:

- **La tua posizione** mostra in arancione il tuo nome (o «Giocatore umano»).
- **La posizione di un generale IA** mostra il nome del generale, oppure «Generale IA casuale» se lo sceglie il gioco all'inizio. Se hai scelto una [IA Lua o i ministeri](#ai), seguono fra parentesi.
- **Una posizione vuota** mostra in grigio «&lt;Posto per generale IA&gt;»: lì non gioca nessuno, e gli edifici e le unità di quella partenza vengono tolti all'inizio della partita.
- **In modalità Valhalla** la riga di ogni giocatore umano mostra anche i punti dell'esercito che ha arruolato.

Fai clic su una riga per selezionare quella posizione; i pulsanti sotto e l'elenco dei generali agiscono su di essa. Con una mappa nuova tu vai nella prima posizione e in tutte le altre ci sono generali IA casuali.

## Colore <!-- #colour -->

Il riquadro colorato di ogni riga è il colore di quel giocatore. Un clic passa al successivo degli otto colori. Ogni giocatore deve avere un colore tutto suo, altrimenti «Inizia» resta grigio.

## Squadra <!-- #team -->

Il numero in ogni riga è la squadra del giocatore: con i clic scorri 1, 2, 3, 4 e «-» (nessuna squadra). I giocatori di una squadra sono alleati fra loro e nemici di tutti gli altri. Se nessuno ha una squadra, valgono le alleanze previste dalla mappa. Un giocatore senza squadra combatte da solo.

## Giocatore umano <!-- #human-player -->

Rende tua la posizione selezionata. Puoi occuparne una sola: quella che avevi prima resta vuota.

## Espelli generale IA <!-- #kick-ai-general -->

Svuota la posizione del generale IA selezionato.

## Aggiungi generale IA <!-- #add-ai-general -->

Mette un generale IA casuale nella posizione selezionata, se è vuota o tua.

## Livelli <!-- #tiers -->

Le tre barre sopra l'elenco dei generali stabiliscono quale livello di generali IA mostra: **Recluta** (il più facile), **Veterano** o **Élite** (il più difficile).

## Generali IA <!-- #ai-generals -->

I generali del livello scelto, per nome, con **Generale IA casuale** al primo posto. Un clic mette quel generale nella posizione selezionata (che diventa una posizione IA, se non lo era). La riga del generale già scelto per quella posizione è evidenziata. Anche i generali che hai creato nell'[editor dei generali IA](../general-editor.md) compaiono sotto il loro livello.

## IA <!-- #ai -->

Quando è selezionata una posizione IA, il pulsante **IA** sotto l'elenco dei generali mostra quale IA la gioca. Un clic passa alla successiva:

- **Kingmaker (predefinito):** il generale gioca solo con gli script IA del gioco.
- **Ministeri:** l'[IA dei ministeri](../../../mechanics/ai-opponents.md#the-ministry-ai): al di sopra degli script, il generale agisce come un governo diviso in dicasteri.
- **Lua *nome*** (wkbai include **Advanced**; le mod possono aggiungerne altre): gli script Kingmaker continuano a sviluppare l'economia e a decidere quali soldati addestrare, ma è lo script a decidere dove e quando l'esercito attacca, si difende e si ritira.
- **Lua *nome* + Ministeri:** l'IA Lua con sotto di sé i ministeri, che consulta e dirige.

Ogni posizione IA ha la sua scelta, quindi un generale può giocare con i ministeri e un altro senza. L'elenco dei giocatori la mostra dopo il nome: «[Ministeri]», «[Advanced]» o «[Advanced+Min]». Una IA Lua richiede che [IA aggressiva](settings.md#aggressive-ai) sia attivato.

## Ritratto e storia <!-- #portrait-and-story -->

Il riquadro grande mostra il ritratto, il nome e la storia del generale sotto il mouse nell'elenco, o di quello nella posizione selezionata. Se è selezionata la tua posizione, mostra il tuo ritratto (vedi «Scegli ritratto»).

## La mappa <!-- #the-map -->

La mappa scelta, in basso a destra nel riquadro, con una bandiera in ogni posizione di partenza nel colore del suo giocatore, e sopra il numero. Le posizioni vuote hanno una bandiera sbiadita.

## Rinomina <!-- #rename -->

Dà un nome, per questa partita, alla posizione selezionata (la tua o quella di un generale IA). Si apre una casella: scrivi il nome, poi **OK** o Invio; **Annulla** o Esc mantiene quello di prima. Un nome vuoto ripristina il nome proprio della posizione.

## Scegli ritratto <!-- #select-portrait -->

Se è selezionata la tua posizione, scorre i ritratti disponibili per te. Il ritratto si vede solo in questa sala, non in partita.

> wkbai: la sala dell'originale ha le stesse posizioni, colori, squadre e livelli, e anche «Rinomina» e «Scegli ritratto». La mappa con le bandiere di partenza e le IA Lua sono proprie di wkbai.
