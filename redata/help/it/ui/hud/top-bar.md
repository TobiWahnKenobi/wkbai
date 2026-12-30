---
title: Barra superiore
order: 20
translation-of: 3c82bc8ee07b
---

# Barra superiore <!-- #top-bar -->

![La barra superiore: sette pulsanti a sinistra, le risorse a destra](shot:hud-top-bar)

La barra lungo il lato superiore ha due metà. I **pulsanti** stanno all'estremità sinistra, le **risorse** a quella destra; su uno schermo largo, una fascia di intrecci celtici riempie lo spazio in mezzo.

## Statistiche e Cronologia <!-- #statistics-and-timeline -->

Due pulsanti propri di wkbai si trovano a sinistra dei cinque, dove c'erano gli intrecci: la barra dei cinque comincia più a sinistra e contiene anche loro.

- **Statistiche** (un grafico a barre) apre la [finestra delle statistiche](chronicle.md#statistics), come **F6**;
- **Cronologia** (una clessidra) apre la [cronologia](chronicle.md#timeline), come **F7**.

Un pulsante si illumina sotto il mouse e resta **acceso** finché la sua finestra è aperta. Fai di nuovo clic (o premi il tasto) per chiuderla. La descrizione comandi indica il tasto, così com'è impostato nell'[assegnazione dei tasti](help:controls/keys/rebind).

> wkbai: durante una partita l'originale non aveva né statistiche né cronologia; in quello spazio c'erano solo gli intrecci.

## I cinque pulsanti <!-- #the-five-buttons -->

I cinque piccoli pulsanti dell'originale, da sinistra a destra. Un pulsante è **grigio** quando non si può usare; un clic su un pulsante grigio non fa nulla (e non arriva nemmeno al campo di battaglia dietro). Un pulsante **lampeggia** quando nella sua finestra c'è qualcosa di nuovo, finché non la apri. Ogni descrizione comandi dice che cosa fa il pulsante o perché è grigio.

### Impostazioni <!-- #settings -->

Apre il menu di gioco, come **Esc**: tornare alla partita, salvare, caricare, ricominciare, opzioni, uscire. Se giochi da solo, la partita è in pausa finché il menu è aperto. Vedi [il menu di gioco](help:ui/frontend/ingame).

### Obiettivi della missione <!-- #mission-objectives -->

Apre la [finestra degli obiettivi](text-windows.md#mission-objectives). È acceso solo nei livelli che hanno obiettivi (i tutorial); altrove è grigio. Lampeggia quando si è aggiunto un obiettivo che non hai ancora guardato. Tasto: **O**.

### Diplomazia globale <!-- #global-diplomacy -->

Apre il resoconto dei rapporti fra tutti i giocatori ([Diplomazia globale](diplomacy-window.md#global-diplomacy)). Si accende quando possiedi una **taverna**.

### Diplomazia <!-- #diplomacy -->

Apre la [finestra Diplomazia](diplomacy-window.md#diplomacy), dove offri alleanze o dichiari guerra. È acceso se nella sala era attivato **Consenti la diplomazia** e se c'è almeno un altro giocatore. Lampeggia quando qualcuno ti fa un'offerta.

### Tributi <!-- #tributes -->

Apre la [finestra Tributi](diplomacy-window.md#tributes), per regalare cibo, legna e oro. Richiede una **stazione commerciale** e che la diplomazia sia consentita o che la partita abbia delle squadre.

## Le risorse <!-- #the-resources -->

### Il tuo colore <!-- #your-colour -->

Un piccolo stendardo nel tuo colore, a sinistra dei numeri.

### Popolazione <!-- #population -->

Due numeri, uno sopra l'altro:

- **in alto:** quante persone hai ora;
- **in basso:** il tuo limite di popolazione (il «Limite di popolazione» della sala, o quello del livello).

Quando il numero in alto raggiunge quello in basso, non puoi addestrare altre unità finché qualcuno non muore o il limite non sale.

### Cibo, legna e oro <!-- #food-wood-and-gold -->

Le tue scorte, arrotondate a numeri interi. I contadini le aumentano quando consegnano il carico in un edificio che lo accetta.

### La barra del cibo <!-- #the-food-bar -->

Sotto il numero del cibo, una piccola barra confronta quanto mangia la tua gente con quanto possono sfamare i tuoi contadini nei campi:

- **due colori, marrone e verde:** la parte marrone è ciò che mangia la tua gente, quella verde ciò che le tue fattorie potrebbero sfamare in più;
- **rosso lampeggiante:** la tua gente mangia quanto producono i campi, o di più. Costruisci fattorie o mandaci più contadini.

Il testo sulla barra va letto come *consumato / sostentamento*, per esempio «38/60». Senza fattorie la barra non c'è.

## Riga della velocità di gioco <!-- #game-speed-line -->

Sotto l'estremità sinistra della barra, una riga mostra la velocità:

- **«Velocità 1x»**, «Velocità 2x», «Velocità 0,5x»: la velocità impostata con **+** e **−** del tastierino numerico;
- **«(raggiunta 1,6x)»** subito dopo, quando su una mappa affollata il computer non riesce a tenere quella velocità;
- **«In pausa»** mentre la partita è ferma (**P**).

In una registrazione al posto di questa riga ci sono i [comandi della registrazione](replay-controls.md).

> wkbai: l'originale conosceva tre velocità. In wkbai ogni pressione dimezza o raddoppia la velocità, senza limiti, e viene mostrata quella realmente raggiunta.

## Riga del tempo <!-- #weather-line -->

Sotto l'estremità destra della barra, quando nella partita sono attivati giorno e notte, stagioni, tempo o maree (propri di wkbai), una sola riga li riassume, per esempio:

«14:20  Inverno (inclemente)  Neve  −4 °C  Ghiacciato  Campi a maggese»

- **l'ora del giorno**, con giorno e notte;
- **la stagione** («Stagione secca» e «Stagione delle piogge» in un [clima](../../mechanics/climate.md) monsonico o di foresta pluviale), con «(mite)» o «(inclemente)» se non è una stagione normale; **il tempo**, e se nella sala sono attivati i [tipi di nebbia](../../mechanics/seasons-weather.md#the-kinds-of-fog) anche una nebbia presente solo in certi luoghi («Sereno, nebbia mattutina», «nebbia marina», «nuvole sulle colline»); **la temperatura**;
- **«Piena +1,2 m»** o **«Acqua bassa −0,8 m»** quando i fiumi sono saliti o scesi;
- **«Ghiacciato»** quando l'acqua è gelata tanto da poterci camminare;
- **«Campi a maggese»** in inverno;
- **la marea**, su una mappa con mare aperto, per esempio «Marea crescente, alta fra 1,5 h (marea viva)»: se sale o scende, le ore di gioco fino alla prossima alta o bassa marea, e «(marea viva)» o «(marea morta)» in prossimità delle maree più grandi e più piccole ([Alta e bassa marea](../../mechanics/tides.md)).

La riga può contenere qualche altra nota dello stesso genere (per esempio i contadini che svernano al chiuso). Per i loro effetti vedi [Stagioni e tempo](help:mechanic/seasons-weather).

## Anemometro <!-- #wind-gauge -->

In alto a destra, sotto le risorse, quando nella sala è attivato il [vento](../frontend/skirmish/wind.md) (proprio di wkbai):

- **il quadrante** ruota con la visuale: la sua cima è la direzione in cui guardi, e N, E, S e O segnano i lati della mappa (N è la parte alta della minimappa);
- **la freccia** indica dove soffia il vento, da dove viene a dove va. È tanto più lunga quanto più forte è il vento: verde con un vento leggero (fino a circa 5 m/s), gialla fino a circa 11 m/s e rossa con un vento più forte;
- **sotto il quadrante**, da dove viene e la sua velocità, per esempio «OSO 7 m/s», e il nome del vento nella scala Beaufort, da «calma» a «tempesta»;
- **la sua descrizione comandi** indica anche la velocità della raffica del momento e gli effetti del vento sulla partita.

L'opzione [Anemometro (direzione e forza)](help:option/windGauge) lo nasconde.
