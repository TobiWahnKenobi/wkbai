---
title: Sala della schermaglia
order: 50
translation-of: e59c020da9d3
---

# Sala della schermaglia <!-- #skirmish-lobby -->

Prepara una partita contro generali IA su qualsiasi mappa: chi gioca in ogni posizione di partenza, la mappa e le regole, e (solo in wkbai) giorno e notte, stagioni, tempo e vento. Poi premi «Inizia».

La stessa sala, con in più un elenco di invitati e una chat, è quella dell'ospitante di una [partita multigiocatore](../multiplayer/host.md).

![La sala della schermaglia, scheda Giocatori](shot:frontend-skirmish-players)

## Le schede <!-- #the-tabs -->

- **[Giocatori](players.md):** le posizioni di partenza: tu, generali IA o nessuno, con colori e squadre.
- **[Impostazioni](settings.md):** la mappa, le risorse iniziali, la modalità di gioco e gli interruttori delle regole.
- **[Stagioni e tempo](weather.md):** giorno e notte, le stagioni, il tempo, il cielo e le correnti dei fiumi.
- **[Vento e maree](wind.md):** la direzione e l'intensità del vento, se influisce sulla partita, e l'alta e bassa marea.
- **[Arruolamento](army.md):** solo in modalità Valhalla: le compagnie con cui comincia il tuo esercito.

## Inizia <!-- #start -->

Fa cominciare la partita con queste impostazioni. È grigio finché qualcosa lo impedisce; accanto, in rosso, leggi il motivo.

## Perché «Inizia» è grigio <!-- #why-start-is-grey -->

- **Nessuna mappa scelta:** scegline una nella [scheda Impostazioni](settings.md#the-map-list).
- **Generali IA su una mappa di isole:** l'IA non sa giocare su «Tre isole» e «Quattro isole»; rendi umane o vuote le sue posizioni, oppure scegli un'altra mappa.
- **Due giocatori dello stesso colore:** ogni giocatore deve avere un colore tutto suo; per cambiarlo fai clic su un colore nella [scheda Giocatori](players.md#colour).
- **Valhalla senza esercito:** in modalità Valhalla ogni giocatore umano deve arruolare un esercito nella [scheda Arruolamento](army.md).
- **Nessuna posizione umana:** una posizione deve essere tua.
- Nel multigiocatore anche: un invitato non ancora pronto, o una posizione occupata da un invitato che è uscito.

## Domande prima dell'inizio <!-- #questions-at-the-start -->

Alcune impostazioni sono permesse, ma prima il gioco ti chiede conferma:

- **Un solo giocatore:** cominciare senza alcun avversario.
- **Tutti nella stessa squadra:** non c'è nessuno da combattere.
- **Troppi invitati** (multigiocatore): gli invitati senza posizione che superano il numero di spettatori ammessi vengono allontanati all'inizio della partita.

## Indietro <!-- #back -->

Torna al [menu principale](../main.md). Esc fa lo stesso. La sala conserva le impostazioni per la prossima volta che la apri, finché non chiudi wkbai.

## Consigli <!-- #tips -->

- La sala ricorda l'ultima mappa che hai scelto; con una mappa nuova le posizioni vengono riassegnate (tu nella prima, generali IA casuali nelle altre).
- Passa il mouse su un generale IA dell'elenco per leggerne la storia prima di sceglierlo.

> wkbai: i controlli prima dell'inizio sono quelli dell'originale, nello stesso ordine. «Stagioni e tempo», l'IA Lua, l'IA dei ministeri, «IA aggressiva» e «Registra partita» sono propri di wkbai.
