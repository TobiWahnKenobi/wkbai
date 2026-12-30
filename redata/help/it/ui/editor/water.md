---
title: Acqua
order: 30
translation-of: dc06514a59af
---

# Acqua <!-- #water -->

La modalità **Acqua** mette acqua sulla mappa e dice di che tipo è. I primi due strumenti creano l'acqua vera e propria: laghi e mari. Gli altri tre cambiano solo il suo aspetto e il suo movimento: fiumi che scorrono, onde dei mari e cascate.

![La modalità Acqua con un corso d'acqua e due regioni marine disegnati sulla mappa](shot:editor-water)

## Come funziona l'acqua <!-- #how-water-works -->

L'acqua di una mappa viene dai **punti lago**. Da ogni punto l'acqua si allarga su tutte le caselle intorno che sono più basse del suo livello, finché il terreno resta più basso. Quindi:

- **Prima crea la conca.** Abbassa il terreno in modalità [Terreno](terrain.md), poi aggiungi un lago nella conca. Sul terreno piatto anche 1 m d'acqua allaga lontano.
- **Un mare** è un punto lago al livello del mare, in un terreno basso aperto verso il bordo della mappa.
- **L'acqua segue il terreno.** Dopo ogni pennellata sulle altezze i laghi si riempiono di nuovo. Se scavi un canale da un lago, l'acqua vi entra, finché il canale resta sotto il livello dell'acqua.
- **L'acqua blocca le unità di terra.** Le unità le girano intorno; solo le navi la solcano ([navi](../../mechanics/naval.md)).

## Aggiungi un lago <!-- #add-a-lake -->

Fai clic sul terreno: lì nasce un punto lago, con il livello dell'acqua pari all'altezza del terreno nel punto del clic più la **Profondità**. L'acqua riempie tutto ciò che intorno è più basso.

## Profondità (m) <!-- #depth-m -->

Quanto sta l'acqua sopra il terreno su cui fai clic: da 0,5 a 30 metri (all'inizio 3). Sotto lo strumento l'editor conta i laghi della mappa.

## Togli un lago <!-- #remove-a-lake -->

Fai clic sull'acqua: il lago che l'ha creata sparisce e la sua acqua defluisce. Dove si incontrano due laghi dello stesso livello, un secondo clic toglie l'altro. Un clic sul terreno asciutto dice «Qui non c'è acqua».

## Superficie <!-- #surface -->

Un pennello che dice di che tipo è l'acqua sotto di esso. Tieni premuto il pulsante sinistro e dipingi; cambia solo le caselle d'acqua, mai la terra.

- **Automatico:** decide wkbai in base alla forma dell'acqua, come fa sulle mappe senza un progetto.
- **Fiume:** acqua che scorre, con l'aspetto di un fiume.
- **Lago:** acqua calma con piccole onde.
- **Mare:** le onde di una regione marina. Scegli la regione in **Regione marina** (vedi [Regioni marine](#sea-regions-wind)).
- **Raggio (m):** la dimensione del pennello, da 2,5 a 100 metri.

Le caselle dipinte appaiono colorate sulla mappa: i fiumi in azzurro, i laghi in verde, i mari nel colore della loro regione.

## Corsi d'acqua <!-- #waterways -->

Un corso d'acqua è il tracciato di un fiume, dalla sorgente alla foce. L'acqua entro la sua larghezza scorre lungo il tracciato.

1. Fai clic su **Nuovo corso d'acqua**.
2. Fai clic sul terreno alla sorgente del fiume, poi in vari punti lungo il suo corso, fino alla foce. Ogni clic aggiunge un punto.
3. Un clic destro toglie l'ultimo punto.
4. Imposta la sua **Larghezza (m)** (da 2,5 a 100).

L'elenco mostra i corsi d'acqua della mappa e i loro punti. Fai clic su uno per aggiungergli punti, cambiarne la larghezza o rimuoverlo con **Elimina corso d'acqua**. Sulla mappa i corsi d'acqua sono disegnati come linee con frecce che indicano la corrente; quello scelto è bianco.

Un corso d'acqua guida soltanto l'acqua che c'è già. Per creare il fiume vero e proprio, scava il suo letto sotto il livello di un lago, oppure dipingi texture di fiume.

## Velocità dei corsi d'acqua <!-- #waterway-speeds -->

Con le [correnti dei fiumi](../../mechanics/water-and-currents.md) attivate, la corrente di un fiume spinge e ferisce le unità che vi si trovano. Senza una velocità propria, l'acqua di un corso scorre alla velocità che wkbai ricava dal terreno. Chi crea la mappa può dare a un corso d'acqua una velocità in metri al secondo: sotto 0,5 m/s vale come lento, sotto 1,2 m/s come normale, sopra come veloce. Un corso d'acqua può anche avere una velocità per ciascuno dei suoi punti (`speeds`), per un fiume pigro in pianura che corre veloce in una gola; uno 0 in quel punto prende la velocità del corso d'acqua. Pioggia e piene lo accelerano, come accade a ogni fiume.

La velocità si vede anche: le increspature e la schiuma si muovono alla velocità del fiume, e da 2 m/s in su l'acqua è disegnata tesa e spezzata, come nelle rapide. Un corso d'acqua senza velocità ha l'aspetto di prima.

L'editor non ha ancora un campo per questo valore. Impostalo nel file `water.json` della cartella di mappa ([il formato di mappa di wkbai](map-format.md#whats-in-a-map-folder)): `"speed": 1.5` accanto a `"points"` e `"width"` del corso d'acqua, oppure `"speeds": [0.5, 0.5, 3.5, 1.8]`, una per ogni punto. **Salva mappa** dell'editor lo conserva.

## Cascate <!-- #waterfalls -->

1. Fai clic su un'estremità del ciglio da cui l'acqua precipita, poi sull'altra. Il ciglio segue i bordi delle caselle lungo quella linea.
2. L'acqua cade verso il lato più basso: da quella che sta sopra, o da una sorgente se non ce n'è, in quella sottostante o sul terreno ai piedi del pendio.
3. Un clic destro vicino a una cascata la rimuove.

Le cascate posizionate sono disegnate sulla mappa come linee arancioni.

**Anche le cascate trovate nella mappa:** all'inizio attivato. wkbai trova da solo le cascate, dove uno specchio d'acqua sta dietro un basso rialzo sull'orlo di una scarpata e il terreno scende ripido verso l'acqua sottostante. Disattivalo per tenere solo quelle che hai posizionato tu.

Le cascate si vedono solo se l'impostazione grafica [Cascate](help:option/waterfalls) non è su Disattivato.

## Regioni marine (vento) <!-- #sea-regions-wind -->

Ogni regione marina ha il proprio vento, e quindi le proprie onde. Una mappa può averne fino a 8. Ogni riga mostra:

- **il colore,** usato sulla mappa per il mare dipinto;
- **il nome;**
- **il vento:** la direzione in cui corrono le onde, in gradi (0 verso est, 90 verso sud). Una freccia sul suo mare la indica;
- **le onde:** la loro altezza, da x0 (calma) a x3;
- **x:** rimuove la regione. Il suo mare torna alla prima regione. La prima non si può rimuovere.

**Aggiungi una regione** ne aggiunge una e la seleziona per il pennello **Superficie**. Dipingi il mare di una regione con **Superficie** e **Mare**. Dove due regioni si incontrano, le loro onde si fondono. La prima regione dà il vento anche ai mari lasciati su Automatico e ai laghi.

In una partita con il [vento](../frontend/skirmish/wind.md) attivato nella sala, le onde seguono invece il vento della partita, e la loro altezza e lunghezza dipendono dalla sua forza e dall'acqua aperta sopravvento; le regioni continuano a distinguere quanta acqua aperta percorre il vento, e ognuna ha la propria [marea](tides.md).

## Salva progetto dell'acqua <!-- #save-water-design -->

Scrive il progetto (superficie, corsi d'acqua, cascate e regioni marine) per la mappa aperta in quel momento, come `Maps\<map>\<map>.water` nella tua cartella utente (indicata sotto il pulsante). Funziona anche per le mappe del gioco, senza modificarle. Anche **Salva mappa** scrive il progetto, sotto il nuovo nome della tua mappa ([salvataggio](saving.md#save-map)).

## Cancella il progetto <!-- #clear-design -->

Rimuove l'intero progetto: superficie, corsi d'acqua, cascate e regioni. I laghi restano. Poi salva, per eliminare anche il file. Annulla riporta il progetto.

## Le stagioni cambiano l'acqua <!-- #seasons-change-the-water -->

Con le stagioni attive, l'acqua che progetti vive lungo l'anno: le piene ingrossano fiumi e cascate, le siccità li prosciugano e l'inverno li gela, tanto che le unità possono camminare sul ghiaccio. In una siccità un fiume si riduce a un rivolo largo uno o due metri al centro del suo letto, un fiume largo a circa un terzo della sua larghezza; il rivolo di un corso in pendenza prosegue senza interruzioni fino al ciglio della sua cascata o al lago in cui si getta. In un periodo secco la cascata si assottiglia in pochi filamenti tenui; in una dura siccità sulla roccia scende solo il rivolo. Le foci vicino al mare restano piene. Vedi [stagioni e tempo](../../mechanics/seasons-weather.md).

> wkbai: il gioco originale non ha progetti dell'acqua, cascate né regioni marine. Legge i laghi di una mappa, ma solo i primi 63.
