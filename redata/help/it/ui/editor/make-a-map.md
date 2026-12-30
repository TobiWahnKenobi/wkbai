---
title: Creare una mappa per schermaglie
order: 5
translation-of: 90d8be1924fd
---

# Creare una mappa per schermaglie <!-- #make-a-skirmish-map -->

Questa guida ti porta da una mappa vuota a una su cui puoi giocare contro i generali IA in Schermaglia. Salva spesso: **Salva mappa** non modifica mai la mappa da cui sei partito.

## 1. Scegli una mappa da cui partire <!-- #1-choose-a-map-to-start-from -->

L'editor non può aggiungere né togliere giocatori, quindi la tua mappa ha i giocatori di quella da cui parti. Scegline una con il numero di giocatori che vuoi.

1. Nel menu principale fai clic su **Editor**, poi su **Editor di mappe**.
2. Scegli una mappa. Il numero tra parentesi è quello dei giocatori: «Quattro picchi (2)» ne ha due.
3. Fai clic su **Modifica**. La mappa si apre in pausa, con la finestra **Editor di mappe (F8)** a sinistra.

## 2. Dai un nome alla mappa <!-- #2-name-your-map -->

In basso nella finestra, scrivi un nome in **Nome della mappa**. Comincia con il numero di giocatori e la parola «Player», per esempio **2 Player Green Vale**. In Schermaglia avrà allora due posizioni di partenza ([perché](saving.md#name-it-for-skirmish)).

## 3. Sgombera il terreno <!-- #3-clear-the-land -->

Puoi costruire sulla mappa così com'è, oppure partire da un terreno vuoto:

- **Stesse dimensioni:** fai clic su **Nuova mappa vuota…**, poi su **Svuota la mappa**. Il terreno diventa piatto e spoglio, e spariscono tutti gli oggetti tranne i giocatori.
- **Altre dimensioni:** fai clic su **Nuova mappa di altre dimensioni…**, imposta **Larghezza** e **Altezza** in caselle (128 caselle sono 640 m), poi fai clic su **Crea**. La nuova mappa si apre nell'editor.

Le telecamere iniziali dei giocatori, da cui comincia la loro visuale, restano dove sono. Prima di svuotare la mappa, annota dove si trova la città di ogni giocatore, così potrai costruire le nuove negli stessi punti (vedi [passo 7](#7-set-up-the-start-positions)).

## 4. Modella il terreno <!-- #4-shape-the-land -->

Fai clic su **Terreno**.

1. Scegli **Alza**, imposta **Raggio (m)** a circa 40 e **Intensità** a circa 20.
2. Tieni premuto il pulsante sinistro del mouse e muovi il mouse sul terreno per creare le colline. Rilascia e ricomincia: ogni pennellata è un passo che puoi annullare (**Ctrl+Z**).
3. Usa **Abbassa** per le valli e per le conche che saranno riempite dai laghi.
4. Usa **Leviga** per arrotondare le colline e **Spiana** per avere terreno piano dove sorgeranno le città. Spiana mantiene l'altezza del punto in cui hai iniziato la pennellata.

Lascia ogni zona di partenza ampia e piana: una città ha bisogno di spazio. Mantieni dolci i pendii dove devono passare gli eserciti. Vedi [Terreno](terrain.md).

## 5. Aggiungi l'acqua <!-- #5-add-water -->

Fai clic su **Acqua**, poi su **Aggiungi un lago**.

1. Imposta **Profondità (m)**: 2 o 3 m fanno uno stagno, di più un lago profondo.
2. Fai clic sul fondo di una conca. L'acqua la riempie fino a quell'altezza sopra il terreno in quel punto.
3. Troppa acqua? **Ctrl+Z**, poi fai clic più in alto o con meno profondità. Sul terreno piatto anche 1 m d'acqua si allarga molto.
4. **Togli un lago** e un clic sull'acqua eliminano un lago.

Per fiumi che scorrono, onde del mare e cascate vedi [Acqua](water.md).

## 6. Dipingi il terreno <!-- #6-paint-the-ground -->

Fai clic su **Texture**.

1. Scegli un **Gruppo** (per esempio uno d'erba) e una texture nell'elenco.
2. Spunta **Rotazione casuale**, così le caselle non formano un motivo che si ripete.
3. Tieni premuto il pulsante sinistro del mouse e dipingi. **Raggio (m)** imposta la dimensione del pennello.
4. Dipingi roccia o montagna sui pendii ripidi, sabbia sulle rive e un gruppo di transizione (due nomi uniti da «-») lungo ogni confine.

Il terreno di montagna e d'acqua blocca le unità di terra: usalo per barriere e passi. Vedi [Texture](textures.md).

## 7. Prepara le posizioni di partenza <!-- #7-set-up-the-start-positions -->

Una posizione di partenza è un giocatore del tipo **Human Player** (giocatore umano) con una città da cui cominciare. A ciascuno servono almeno un maniero e qualche contadino.

1. Fai clic su **Oggetti**, poi su **Posiziona**.
2. **Classe:** Edifici. **Giocatore:** il primo giocatore («1027 Human Player», i numeri possono variare). **Filtro:** scrivi «manor». Fai clic su **Manor** (maniero) nell'elenco.
3. Fai clic sul terreno dove deve sorgere la città di questo giocatore.
4. **Classe:** Personaggi, **Filtro:** «peasant», fai clic su **Peasant** (contadino), poi qualche volta accanto al maniero: un contadino a ogni clic.
5. Ripeti per ogni Human Player, con gli stessi edifici e le stesse unità, perché la partenza sia equa.

**Le telecamere iniziali:** l'editor non può spostare la telecamera iniziale di un giocatore, cioè il punto da cui comincia la sua visuale. Resta dov'era nella mappa da cui sei partito (in una nuova mappa di altre dimensioni viene portata all'interno, se era fuori). Costruisci quindi la città di ogni giocatore dove sorgeva la sua città nella mappa di partenza. Per controllare usa **Salva e gioca**: la tua visuale comincia dalla telecamera del primo giocatore.

Per spostare un edificio o un'unità che hai posizionato, scegli **Seleziona, sposta, ruota**, fai clic sull'oggetto, premi **G**, muovi il mouse e fai clic. Puoi selezionare solo ciò che appartiene al tuo giocatore, a meno che non attivi **Modalità sviluppo** ([Oggetti](objects.md#select-move-turn)).

## 8. Aggiungi alberi, pietra e oro <!-- #8-add-trees-stone-and-gold -->

Sempre in **Oggetti** e **Posiziona**:

1. **Classe:** Giacimenti (alberi…).
2. **Filtro:** «tree» per gli alberi, «stone» per gli affioramenti di pietra, «gold» per l'oro.
3. Fai clic sul terreno per ciascuno. Un bosco è fatto di molti alberi vicini.
4. Dai lo stesso a ogni partenza: un bosco nelle vicinanze, e pietra e oro a pochi passi.

Come proprietario (**Giocatore**) usa quello che la mappa da cui sei partito usava per i suoi alberi ([Oggetti](objects.md#player)).

Attenzione: in Schermaglia l'impostazione **Risorse casuali** (Medio, se non la cambi) sostituisce gli affioramenti di pietra e d'oro della mappa con altri nuovi. Mettila su Disattivato per giocare con i tuoi ([scheda Impostazioni](../frontend/skirmish/settings.md#randomise-resource)).

## 9. Imposta i giocatori <!-- #9-set-the-players -->

Fai clic su **Giocatori**. Per ogni giocatore imposta le quantità iniziali di **Cibo**, **Legna**, **Oro** e **Pietra**, e se verso ciascun altro è **Alleato**, **Neutrale** o **Nemico**. In una schermaglia valgono invece le impostazioni e le squadre della sala, quindi per quasi tutte le mappe i valori predefiniti vanno bene. Vedi [Giocatori](players.md).

## 10. Controlla e salva <!-- #10-check-and-save -->

1. Fai clic su **Controlla**. Correggi ciò che elenca in arancione: un giocatore senza unità né edifici, o una partenza che non si può raggiungere via terra. «Nessun problema trovato» significa che è tutto a posto.
2. Fai clic su **Salva mappa**. Il messaggio dice «Salvato: Maps\2 Player Green Vale.wkbai (in Schermaglia)».
3. Fai clic su **Salva e gioca** per provarla subito.

## 11. Giocala in Schermaglia <!-- #11-play-it-in-skirmish -->

1. Lascia la partita e torna al menu principale.
2. Fai clic su **Schermaglia**. Con il filtro Giocatori su **Tutte**, la tua mappa è in fondo all'elenco delle mappe come «2 Player Green Vale».
3. Sceglila, prepara giocatori e impostazioni e fai clic su **Inizia**.

Per modificarla di nuovo: menu principale, **Editor**, **Editor di mappe**, la tua mappa, **Modifica**. Salva con lo stesso nome per aggiornarla.

## 12. Condividila <!-- #12-share-it -->

- **Con chi gioca a wkbai:** invia la cartella della tua mappa, `2 Player Green Vale.wkbai` ([condividere una mappa](saving.md#sharing-a-map)).
- **Con chi ha il gioco originale:** usa [Esporta per l'originale](saving.md#export-for-the-original).
