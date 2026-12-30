---
title: Statistiche e cronologia
order: 90
translation-of: 36dc19d6b508
---

# Statistiche e cronologia <!-- #statistics-and-timeline -->

Due finestre proprie di wkbai seguono la partita passo passo. Aprile e chiudile con **F6** e **F7**, o con i [pulsanti Statistiche e Cronologia](top-bar.md#statistics-and-timeline) nella barra superiore. Puoi spostarle e cambiarne le dimensioni.

## Statistiche <!-- #statistics -->

![La finestra delle statistiche con il grafico dell'oro](shot:hud-statistics)

**F6.** Una tabella con gli ultimi valori, una riga per giocatore:

| Colonna | Che cosa indica |
|---|---|
| Cibo, Legna, Oro | Le scorte |
| Contadini, Soldati, Edifici | Quanti ne ha |
| Unità perse, Edifici persi | Dall'inizio (uccise, distrutti o catturati) |

I valori vengono rilevati ogni 10 secondi di gioco.

### Il grafico <!-- #the-graph -->

Sotto la tabella, in **Grafico**, scegli un valore (Cibo, Legna, Oro, Contadini, Soldati o Edifici). La linea di ogni giocatore, nel suo colore, copre tutta la partita fino a quel momento. In alto a sinistra c'è il valore più alto, in basso a destra il tempo di gioco.

**Chi si vede:** tu e i tuoi alleati. Dopo che hai vinto o sei stato sconfitto (se resti a guardare), e in una registrazione, tutti i giocatori.

## Cronologia <!-- #timeline -->

![La cronologia narrata come una cronaca](shot:hud-timeline)

**F7.** Gli avvenimenti della partita: battaglie, assedi, scorrerie, villaggi fondati e distrutti. Ognuno prende il nome dalla regione in cui è avvenuto («Battaglia di Ergor», «Assedio di Karak Ungor», «Scorreria su Fenmoor»). wkbai dà nomi propri alle regioni di ogni mappa.

Durante una partita vedi solo gli avvenimenti a cui hai assistito (con la nebbia di guerra attiva): quelli nel tuo campo visivo o a cui hanno preso parte le tue unità. In una registrazione, e a partita finita, li vedi tutti.

**Nella tua lingua:** le due viste, l'esportazione e gli annunci sono nella [lingua](help:option/language) che hai scelto, e la cronologia aperta cambia subito insieme a essa. I nomi delle regioni restano come sono. Se la cronaca di una lingua non è completa, appare in inglese.

Ci sono due viste, da scegliere in cima alla finestra (la scelta viene ricordata, opzione [Cronologia (F7) narrata come una cronaca](help:option/timelineChronicle)):

### La vista Cronaca <!-- #chronicle-view -->

Il racconto di uno storico, dal fatto più antico, come in un diario. Ogni voce ha la data, il titolo e un paragrafo con i giocatori nei loro colori. Se stai leggendo in fondo, la finestra segue la voce più recente.

### La vista Statistiche <!-- #statistics-view -->

I numeri nudi e crudi, dai più recenti: il tempo, l'avvenimento e, per ogni parte, quanti hanno combattuto e che cosa ha perso, per tipo («Santa Jane: 23 in battaglia, perdite: 7 (4 Lanciere, 3 Arciere)»). Sotto, se ce ne sono: **Più nemici uccisi**, **Distrutto da**, **Presenti** (gli eroi sul posto) e **Caduti** (gli eroi morti lì).

### Fare clic <!-- #clicking -->

- **Sul titolo di una voce:** la visuale si sposta sul luogo.
- **Sul nome di un'unità** (un collegamento): se è tua e ancora viva, viene selezionata e inquadrata; se è di un altro, viene inquadrata quando puoi vederla; altrimenti la visuale va nel luogo dei fatti.

### Esportare <!-- #export -->

**Esporta…**, a destra del selettore della vista, salva la cronologia in un file, da conservare o condividere:

- **Markdown (.md):** testo semplice con pochi segni (nomi in grassetto, unità in corsivo), per forum, wiki e appunti;
- **Pagina web (.html):** si apre in qualsiasi browser, con i giocatori nei loro colori su una pagina scura.

Il file contiene ciò che mostra la finestra (gli avvenimenti a cui hai assistito, o tutti in una registrazione e a partita finita), con entrambe le viste insieme: di ogni avvenimento la data, il titolo e il paragrafo, poi i numeri. Finisce nella cartella **chronicles** dentro [la cartella di wkbai](../../files.md#your-own-folder) (`%APPDATA%\wkbai\chronicles`), con la data e l'ora nel nome («Chronicle 2026-11-24 21-05-12.html»). La riga sotto il selettore ne riporta il nome: **Apri** mostra il file, **Cartella** la cartella, **x** nasconde la riga.

## Annunci <!-- #announcements -->

Quando un eroe si afferma o cade dalla tua parte (o da quella di un alleato), in cima allo schermo scorre una riga con il suo nome, che svanisce dopo 6 secondi. In una registrazione viene annunciato così ogni avvenimento: vedi [Comandi della registrazione](replay-controls.md#events).
