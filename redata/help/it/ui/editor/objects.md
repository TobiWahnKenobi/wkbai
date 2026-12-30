---
title: Oggetti
order: 40
translation-of: 731d3806e827
---

# Oggetti <!-- #objects -->

La modalità **Oggetti** mette cose sulla mappa: edifici, unità, alberi, affioramenti di pietra e d'oro, arredi e segnalini. Ha due strumenti, **Posiziona** e **Seleziona, sposta, ruota**.

![La modalità Oggetti mentre si posiziona un maniero](shot:editor-objects)

## Posiziona <!-- #place -->

Scegli che cosa posizionare e a chi appartiene, poi fai clic sul terreno. Ogni clic ne posiziona uno.

### Classe <!-- #class -->

Il genere di oggetto:

- **Edifici:** manieri, case, caserme, mura, torri... Vengono posizionati già finiti, non come cantieri.
- **Personaggi:** contadini, soldati, navi, animali.
- **Giacimenti (alberi…):** cose che contengono beni: alberi, affioramenti di pietra e d'oro.
- **Arredi:** elementi del paesaggio.
- **Segnalini:** segni sulla mappa usati dall'IA e dagli script del gioco.

### Giocatore <!-- #player -->

Il proprietario del nuovo oggetto. Sono elencati tutti i giocatori della mappa, anche il Neutral Player (giocatore neutrale).

- **Le unità e gli edifici iniziali** appartengono al giocatore che comincia con essi.
- **Gli animali** nelle mappe del gioco appartengono al Neutral Player.
- **Alberi e affioramenti:** per vedere a chi appartengono nella mappa da cui sei partito, selezionane uno con Modalità sviluppo attivata ([sotto](#select-move-turn)) e guarda il suo **Proprietario**.

### Orientamento <!-- #facing -->

La direzione in cui è rivolto il nuovo oggetto, da -180° a 180°. Dopo averlo posizionato puoi ruotarlo ancora con **R** e **Maiusc+R** ([Rotazione](#turning)).

### Filtro <!-- #filter -->

Scrivi una parte di un nome per accorciare l'elenco: «manor», «peasant», «tree», «gold», «stone». Maiuscole e minuscole non contano.

### L'elenco dei tipi <!-- #the-type-list -->

Tutti i tipi di oggetto della classe scelta presenti nei dati di gioco, con il nome che vi hanno. Fai clic su uno: resta scelto finché non ne scegli un altro.

## Seleziona, sposta, ruota <!-- #select-move-turn -->

Seleziona gli oggetti come nel gioco: fai clic su uno o trascina un riquadro. «Selezionati: 3» ti dice quanti sono. Poi usa i pulsanti o i tasti qui sotto.

**Che cosa puoi selezionare:** come nel gioco, solo le tue unità e i tuoi edifici, cioè quelli del giocatore che sei nell'editor. Per selezionare gli oggetti di chiunque, compresi alberi e affioramenti, apri il debugger (**F2**) e spunta **Modalità sviluppo** nella sua finestra *Debug dell'interfaccia client* ([strumenti per sviluppatori](../../controls/developer-tools.md#debugger-f2)).

### Sposta (G) <!-- #move-g -->

La selezione segue il mouse e ogni oggetto mantiene il suo posto nel gruppo. Un clic sinistro la posa lì; un clic destro la rimette dov'era.

### Rotazione <!-- #turning -->

- **Ruota di +15 (R)** e **Ruota di -15 (Maiusc+R)** ruotano di 15° ogni oggetto selezionato intorno al proprio centro.
- **Ruota di +90** e **Ruota di -90** lo ruotano di un quarto di giro.

Con un edificio ruota anche la sua pianta.

### Rimuovi (Canc) <!-- #remove-delete -->

Rimuove dalla mappa gli oggetti selezionati. **Canc** fa lo stesso in ogni modalità. Annulla li riporta con tipo, proprietario, posizione e orientamento; le loro proprietà e i loro ordini non si conservano.

## Caratteristiche <!-- #properties -->

Quando è selezionato un solo oggetto, sotto i pulsanti compaiono le sue caratteristiche: il numero e il tipo, poi:

### Nome <!-- #name -->

Il nome proprio dell'oggetto. La maggior parte degli oggetti non ne ha.

### Proprietario <!-- #owner -->

Il giocatore a cui appartiene. Scegline un altro per cederlo: un edificio passato a un altro giocatore è suo fin dall'inizio.

### Proprietà <!-- #items -->

I valori dell'oggetto, come la legna in un albero o l'oro in un affioramento. Ognuno ha una casella con il suo valore; **x** lo rimuove.

- **Filtro proprietà** accorcia l'elenco **Nuova proprietà**.
- **Nuova proprietà** e **Aggiungi** danno all'oggetto una proprietà dell'elenco dei dati di gioco, impostata a 1. Cambia poi il valore.

Ogni modifica vale subito. La modifica di un campo diventa un unico passo da annullare quando lasci il campo.

## Consigli <!-- #tips -->

- **Una posizione di partenza** è il maniero di un giocatore con qualche contadino. Vedi [le posizioni di partenza](make-a-map.md#7-set-up-the-start-positions).
- **Risorse:** metti alberi vicino a ogni partenza per la legna, e affioramenti di pietra e d'oro a portata di mano. Attenzione: l'impostazione [Risorse casuali](../frontend/skirmish/settings.md#randomise-resource) della sala (Medio in modo predefinito) toglie gli affioramenti di pietra e d'oro della mappa e ne sparge di nuovi. Solo Disattivato conserva i tuoi. Gli alberi non cambiano mai. Vedi [risorse](../../mechanics/resources.md).
- **Mappe eque:** dai a ogni partenza le stesse risorse alle stesse distanze.
