---
title: L'editor di mappe
order: 30
translation-of: fb45b8d2c5ac
---

# L'editor di mappe <!-- #the-map-editor -->

L'editor di mappe di wkbai modifica una mappa mentre è aperta nel gioco: le colline e le valli, il terreno, l'acqua, gli oggetti e i giocatori. Salvi il risultato come una nuova mappa tutta tua, che poi puoi giocare in Schermaglia.

![La finestra dell'editor di mappe accanto alla mappa, in modalità Terreno](shot:editor-terrain)

- **È la prima volta?** [Creare una mappa per schermaglie](make-a-map.md) ti guida dall'inizio alla fine.
- **Le modalità:** [Terreno](terrain.md), [Texture](textures.md), [Acqua](water.md), [Oggetti](objects.md), [Giocatori](players.md), [Zone](zones.md), [Script](scripts.md) e [Regioni](regions.md).
- **Per conservarla:** [salvare, provare e condividere](saving.md), e [il formato di mappa di wkbai](map-format.md) per chi crea mappe.

## Aprirlo e chiuderlo <!-- #opening-and-closing-it -->

1. Nel menu principale fai clic su **Editor**, poi su **Editor di mappe**.
2. Scegli una mappa dall'[elenco delle mappe](../frontend/map-editor.md) e fai clic su **Modifica** (o doppio clic sulla mappa).

La mappa si apre in pausa, con la finestra dell'editor a sinistra. Le modifiche cambiano la partita così com'è; sul disco non viene scritto nulla finché non [salvi](saving.md#save-map).

- **F8** ([`mapEditor`](help:key/mapEditor)) nasconde la finestra dell'editor e la mostra di nuovo. La nasconde anche la croce sulla barra del titolo.
- F8 funziona solo su una mappa aperta in questo modo, in giocatore singolo. In una partita normale, in una schermaglia, in multigiocatore o in una registrazione non fa nulla.
- Per uscire usa il menu di gioco (Esc), come in ogni partita. Ciò che non hai salvato va perso.

Mentre l'editor è attivo:

- **Niente nebbia di guerra:** vedi l'intera mappa.
- **Niente Estendi la mappa:** le terre oltre il bordo non vengono disegnate, così vedi dove la mappa finisce davvero.
- **Gli strumenti per sviluppatori funzionano:** la [finestra del server (Ctrl+F1), il debugger (F2) e il pannello dell'ambiente (F9)](../../controls/developer-tools.md), come con la modalità trucchi attivata.

## La finestra dell'editor di mappe <!-- #the-map-editor-window -->

La finestra si chiama **Editor di mappe (F8)**. Puoi spostarla e cambiarne le dimensioni. Dall'alto in basso:

1. **Le modalità:** una fila di pulsanti con cui scegli su che cosa lavorare (vedi sotto).
2. **Il pannello della modalità:** i suoi strumenti e le sue impostazioni. Ogni modalità ha una pagina propria.
3. **La parte comune:** [sole e latitudine](latitude.md), [il clima](climate.md), [le maree](tides.md), il nome della mappa, annulla e ripeti, il salvataggio e i pulsanti che riguardano l'intera mappa. Vedi [Nome della mappa](#map-name), [Annulla e ripeti](#undo-and-redo) e [il salvataggio](saving.md).
4. **I messaggi:** che cosa ha fatto l'ultima azione e i risultati di **Controlla** (vedi sotto).

## Le modalità <!-- #the-modes -->

| Modalità | Su che cosa lavori | Pagina |
|---|---|---|
| **Terreno** | Le altezze: alzare, abbassare, levigare e spianare il terreno | [Terreno](terrain.md) |
| **Texture** | Le immagini del terreno, casella per casella (erba, roccia, sabbia, neve...) | [Texture](textures.md) |
| **Acqua** | Laghi e mari, e l'aspetto e il movimento dell'acqua | [Acqua](water.md) |
| **Oggetti** | Edifici, unità, alberi, affioramenti, arredi e segnalini: posizionare, spostare, ruotare, rimuovere, modificare | [Oggetti](objects.md) |
| **Giocatori** | Le risorse iniziali e la diplomazia di ogni giocatore | [Giocatori](players.md) |
| **Zone** | Aree di caselle che gli script di una missione possono controllare | [Zone](zones.md) |
| **Script** | Il file dei dati di gioco del livello e i suoi alias | [Script](scripts.md) |
| **Regioni** | Le aree con nome usate dalla cronologia (F7) | [Regioni](regions.md) |

## Mouse e tasti <!-- #mouse-and-keys -->

La visuale si muove come nel gioco: vedi [la visuale](../../controls/camera.md).

| Che cosa | Come | Dove |
|---|---|---|
| Usare un pennello (dipingere altezze, texture, superficie dell'acqua, zone, regioni) | Tieni premuto il pulsante sinistro del mouse sul terreno e muovi il mouse | Terreno, Texture, Acqua (Superficie), Zone, Regioni |
| Posizionare un lago, un oggetto, un punto di un corso d'acqua, l'estremità di una cascata | Clic sinistro sul terreno | Acqua, Oggetti |
| Togliere l'ultimo punto di un corso d'acqua; rimuovere la cascata più vicina | Clic destro | Acqua |
| Selezionare | Fai clic o trascina un riquadro, come nel gioco | Oggetti (Seleziona, sposta, ruota), Script |
| Spostare la selezione | **G**, poi clic sinistro per posarla, clic destro per rimetterla dov'era | Oggetti |
| Ruotare la selezione di 15° | **R**; **Maiusc+R** la ruota al contrario | Oggetti |
| Rimuovere la selezione | **Canc** | Ogni modalità |
| Annullare | **Ctrl+Z** | Ogni modalità |
| Ripetere | **Ctrl+Y** o **Ctrl+Maiusc+Z** | Ogni modalità |
| Mostrare o nascondere l'editor | **F8** | Ogni modalità |

Quando il mouse è sopra la finestra dell'editor, clic e pennelli non raggiungono la mappa. Mentre scrivi in un campo di testo i tasti non agiscono. Questi tasti si possono cambiare: vedi [l'elenco dei tasti](../../controls/keys.md#map-editor-f8) e [cambiare i tasti](../../controls/keys.md#changing-the-keys).

## Nome della mappa <!-- #map-name -->

**Nome della mappa** è il nome con cui viene salvata la tua mappa (all'inizio «My map»). È anche il nome che ha nell'elenco dell'[editor di mappe](../frontend/map-editor.md) e in Schermaglia.

- Un nome non può contenere `\ / : * ? " < > |`.
- Un nome nella forma **«4 Player Green Vale»** dà alla tua mappa quattro posizioni di partenza nella sala. Vedi [Il nome giusto per Schermaglia](saving.md#name-it-for-skirmish).

## Annulla e ripeti <!-- #undo-and-redo -->

**Annulla (Ctrl+Z)** disfa l'ultima modifica, **Ripeti (Ctrl+Y)** la rifà. Lì accanto, «3 / 1 passi» conta i passi che puoi annullare e ripetere.

- **Si conservano:** gli ultimi 30 passi in ciascuna direzione. Una nuova modifica dopo un annullamento cancella i passi da ripetere.
- **Che cos'è un passo:** una pennellata (da quando premi il pulsante a quando lo rilasci), un lago aggiunto o tolto, oggetti posizionati, rimossi, spostati o ruotati, una modifica al nome, al proprietario o alle proprietà di un oggetto, una modifica a un alias, al progetto dell'acqua o alle regioni.
- **Non si annullano:** le risorse e la diplomazia della modalità Giocatori, né le modifiche alle zone. [Nuova mappa vuota](saving.md#new-blank-map) e [Nuova mappa di altre dimensioni](saving.md#new-map-of-another-size) cancellano tutti i passi.
- **Un oggetto rimosso e recuperato con Annulla** torna con tipo, proprietario, posizione e orientamento, ma senza le sue proprietà e i suoi ordini.

## Messaggi <!-- #messages -->

Sotto i pulsanti l'editor dice che cosa ha fatto l'ultima azione: «Lago aggiunto», «Posizionato: Manor», «Salvato: My map.lvl (in Schermaglia)», oppure che cosa è andato storto («Nome non valido», «Prima seleziona degli oggetti»). I risultati di **Controlla** sono elencati sopra, in arancione. Vedi [Controlla](saving.md#check).

## Limiti <!-- #limits -->

- **Solo in giocatore singolo,** su una mappa aperta dall'elenco dell'editor di mappe.
- **Giocatori:** non puoi aggiungere né togliere giocatori. Una mappa conserva quelli della mappa da cui sei partito. Scegli una mappa con il numero di giocatori che vuoi.
- **Telecamere iniziali:** non puoi spostare la telecamera iniziale di un giocatore (il punto da cui comincia la sua visuale). Vedi [le posizioni di partenza](make-a-map.md#7-set-up-the-start-positions).
- **Dimensioni:** da 16 a 1024 caselle per lato, ognuna di 5 m ([Nuova mappa di altre dimensioni](saving.md#new-map-of-another-size)).
- **Laghi:** fino a 1024; il gioco originale vede i primi 63.
- **Altezze:** 256 gradini interi; altezze più fini solo in wkbai ([Altezze fini](terrain.md#fine-heights)).
- **Fuori dall'editor:** gli ordini di un'unità e i trigger di una missione. I trigger si scrivono nel file dei dati di gioco del livello ([Script](scripts.md)).

> wkbai: il gioco originale non ha un editor di mappe al suo interno. Le mappe dell'editor di wkbai sono scritte nei formati di file dell'originale, ed [Esporta per l'originale](saving.md#export-for-the-original) le impacchetta in modo che l'originale possa caricarle.
