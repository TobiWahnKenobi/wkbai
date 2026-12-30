---
title: Salvare, provare e condividere
order: 90
translation-of: 04e6e4562abe
---

# Salvare, provare e condividere <!-- #saving-testing-and-sharing -->

I pulsanti in basso nella [finestra dell'editor di mappe](index.md#the-map-editor-window) conservano il tuo lavoro, lo mettono alla prova e creano nuove mappe. Funzionano allo stesso modo in ogni modalità.

## Salva mappa <!-- #save-map -->

Salva la mappa con il **Nome della mappa** come mappa tua, nel [formato di mappa](map-format.md) proprio di wkbai: un'unica cartella, `My map.wkbai`, che contiene la mappa e il suo livello. Lo conferma «Salvato: Maps\My map.wkbai (in Schermaglia)».

- La mappa che hai aperto resta com'era. Salvando di nuovo con lo stesso nome aggiorni il salvataggio precedente.
- La cartella tiene ciò che hai modificato a mano separato da ciò che la mappa era all'inizio: le pennellate sulle altezze, le caselle dipinte, gli oggetti posizionati, spostati o rimossi, e l'acqua. Gli strumenti di chi crea mappe, che rigenerano la mappa dalle sue regole, conservano le modifiche fatte a mano.
- Un nome non può contenere `\ / : * ? " < > |`; in quel caso l'editor dice «Nome non valido».
- Se il salvataggio non si può scrivere (disco pieno, un file che non si può sostituire), l'editor dice «Salvataggio non riuscito» e perché, e la mappa salvata prima resta com'era. Le parti che non è stato possibile scrivere accanto a essa (le regioni modificate a mano, la latitudine, il clima, le maree) sono elencate in arancione sotto i pulsanti.
- Da quel momento la mappa salvata compare nell'elenco dell'[editor di mappe](../frontend/map-editor.md) e in Schermaglia.
- Per lavorarci di nuovo più avanti: menu principale, **Editor**, **Editor di mappe**, la tua mappa, **Modifica**.
- Il gioco originale non può leggere questo formato. Per salvare invece i file dell'originale vedi [salvare nel formato originale](#saving-in-the-original-format); per giocare la tua mappa nell'originale vedi [Esporta per l'originale](#export-for-the-original).

## Salva e gioca <!-- #save-and-play -->

Salva, poi avvia la tua mappa come partita in giocatore singolo, così puoi provarla subito. In quella partita l'editor è disattivato. Per continuare a modificare, torna al menu principale e apri la tua mappa dall'elenco dell'editor di mappe.

Per giocarla contro i generali IA con le tue impostazioni, avviala invece da [Schermaglia](../frontend/skirmish/index.md).

## Controlla <!-- #check -->

Cerca gli errori che rovinano una partita e li elenca in arancione sotto i pulsanti:

- **«manca la telecamera iniziale»:** un giocatore la cui visuale comincerebbe nell'angolo della mappa;
- **«nessuna unità e nessun edificio»:** un giocatore che comincia senza nulla;
- **«non raggiungibile via terra»:** un giocatore la cui partenza non può essere raggiunta a piedi da un contadino che muove da quella del primo giocatore. In mezzo ci sono acqua, montagne o altro terreno che le unità di terra non possono attraversare. Su una mappa di isole è voluto; altrove, apri un passaggio.

Il Neutral Player (giocatore neutrale) e il giocatore dei barbari sono esclusi. «Nessun problema trovato» significa che è tutto a posto.

## Nuova mappa vuota <!-- #new-blank-map -->

Prima chiede conferma, poi trasforma la mappa aperta in una vuota delle stesse dimensioni:

- terreno piatto, tutto con una sola texture: quella scelta nella modalità [Texture](textures.md), o semplice erba se non ne è scelta nessuna;
- nessun lago;
- nessun oggetto tranne i giocatori. Le loro telecamere iniziali e le loro risorse restano.

La mappa mantiene dimensioni, cielo e texture. **Svuota la mappa** procede; **Annulla** rinuncia. Con Annulla (Ctrl+Z) non puoi recuperare la vecchia mappa, ma il file che hai aperto non è cambiato: salva la mappa vuota con un nuovo nome.

## Nuova mappa di altre dimensioni <!-- #new-map-of-another-size -->

Crea una nuova mappa vuota di qualsiasi dimensione e la apre nell'editor.

1. Per prima cosa scrivi il nome della mappa in **Nome della mappa**: la nuova mappa viene salvata con quello.
2. Fai clic su **Nuova mappa di altre dimensioni…**
3. Imposta **Larghezza (caselle da 5 m)** e **Altezza (caselle da 5 m)**: da 16 a 1024 caselle ciascuna (all'inizio le dimensioni della mappa aperta). 128 caselle sono 640 m.
4. Fai clic su **Crea**.

La nuova mappa è come una [mappa vuota](#new-blank-map): piatta, una sola texture, senza laghi, solo i giocatori. Le loro telecamere iniziali vengono portate dentro la nuova area se erano fuori. Il gioco torna un momento al menu e apre la nuova mappa con l'editor. La mappa che avevi aperto resta com'era quando l'hai salvata.

La nuova mappa viene scritta prima nel formato dell'originale (`<name>.lvl`). **Salva mappa** la salva poi come cartella di mappa con lo stesso nome, e da quel momento gli elenchi mostrano solo la cartella.

## Il nome giusto per Schermaglia <!-- #name-it-for-skirmish -->

La sala della schermaglia capisce dal nome quante posizioni di partenza ha una mappa. Un nome che comincia con il numero di giocatori e la parola «Player», come **«2 Player Green Vale»**, ne ottiene altrettante; qualsiasi altro nome, come «Green Vale», ne ottiene due.

Dove compare la mappa dipende da come è stata salvata:

- **Con il nome «2 Player Green Vale»** (una cartella di mappa o una mappa nel [formato originale](#saving-in-the-original-format)): compare tra le mappe per schermaglie come «Green Vale (2)», e il [filtro Giocatori](../frontend/skirmish/settings.md#players-filter) la trova.
- **Con qualsiasi altro nome:** in fondo all'elenco, con il proprio nome, solo con il filtro su Tutte.

Usa il numero di giocatori che la tua mappa ha davvero: quelli elencati nella modalità [Giocatori](players.md) come **Human Player** (giocatore umano). È il numero che aveva la mappa da cui sei partito.

## Dove finiscono i file <!-- #where-the-files-go -->

Tutto va nella tua cartella utente, `%APPDATA%\wkbai\saved`, mai nella cartella del gioco:

| File | Che cosa contiene |
|---|---|
| `Maps\<name>.wkbai\` | La cartella di mappa: la mappa, il suo livello e la sua acqua ([formato di mappa](map-format.md#whats-in-a-map-folder)) |
| `Regions\<name>.json` | Le regioni della cronologia (solo se le hai modificate) |

## Condividere una mappa <!-- #sharing-a-map -->

Per dare la tua mappa a un amico che gioca a wkbai, invia l'intera cartella `<name>.wkbai` (e il file delle regioni, se c'è). Va messa in `saved\Maps` nella sua cartella utente, oppure nella cartella `Maps` di una mod. La cartella `build` al suo interno si può tralasciare: wkbai la ricrea al primo caricamento della mappa.

In multigiocatore una cartella di mappa conta come logica di gioco, al pari di un livello: tutti i giocatori devono averne la stessa copia ([le mod in multigiocatore](../../mechanics/mods.md#mods-in-multiplayer)).

## Salvare nel formato originale <!-- #saving-in-the-original-format -->

Con `"editorSaveFormat": "original"` in `wkconfig.json` ([impostazioni senza menu](../../options/config-file.md#editorsaveformat)), **Salva mappa** e **Salva e gioca** salvano i file del gioco originale invece di una cartella di mappa, come facevano le versioni precedenti di wkbai:

| File | Che cosa contiene |
|---|---|
| `Save_Games\<name>.lvl` | Il livello: giocatori, oggetti, zone, alias |
| `Maps\<name>\<name>.bcm` | La mappa: altezze, caselle, laghi, cielo e minimappa |
| `Maps\<name>\<name>.wkbmap` | Le aggiunte di wkbai: altezze fini e laghi oltre il 63º (solo quando servono) |
| `Maps\<name>\<name>.water` | Il progetto dell'acqua (solo se ce n'è uno) |
| `Maps\Map_Textures\<name>.lttt` | La tabella di conversione delle texture della mappa, copiata dalla mappa da cui sei partito (se ne ha una) |

Lo conferma «Salvato: My map.lvl (in Schermaglia)». Per condividere una mappa del genere, invia questi file; vanno nelle stesse cartelle della cartella utente dell'altro giocatore.

## Esporta per l'originale <!-- #export-for-the-original -->

L'originale *Warrior Kings: Battles* può giocare le mappe create nell'editor di wkbai, ma legge solo mappe impacchettate in archivi nella propria cartella, e la sua schermata Schermaglia elenca solo le proprie mappe. **Esporta per l'originale…** impacchetta la tua mappa per lui:

1. Fai clic su **Esporta per l'originale…**
2. In **Sostituisci anche in Schermaglia** scegli:
   - **Nessuno (solo da Carica partita):** avvii la mappa dalla schermata Carica partita dell'originale;
   - **una delle mappe per schermaglie dell'originale:** la tua mappa prende allora il posto di quella nell'elenco Schermaglia dell'originale, con il nome di quella mappa. Scegline una con lo stesso numero di giocatori della tua.
3. Fai clic su **Esporta**. Prima salva la tua mappa, nel formato originale, poi scrive due file in `saved\Export` nella tua cartella utente: `<name>.bcp` (la mappa) e `<name>.sav` (il livello).
4. Copia `<name>.bcp` nella cartella del gioco originale, accanto al suo `data.bcp`, e `<name>.sav` nella sua cartella `saved\Save_Games`.

Per ripristinare una mappa per schermaglie sostituita, togli il file `.bcp` dalla cartella dell'originale.

**Che cosa vede l'originale:** le altezze a gradini interi (le tue colline leggermente arrotondate per difetto), i primi 63 laghi, e il tuo terreno, gli oggetti, i giocatori, le zone e gli alias. Non ha progetti dell'acqua, cascate, regioni marine né regioni della cronologia.
