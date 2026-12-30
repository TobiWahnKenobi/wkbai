---
title: Terreno
order: 10
translation-of: 0eb738fafb71
---

# Terreno <!-- #terrain -->

La modalità **Terreno** dà forma al suolo: colline, valli, rampe, altopiani e le conche che i laghi riempiono.

Scegli uno strumento, poi tieni premuto il pulsante sinistro del mouse sul terreno e muovi il mouse. Il pennello è rotondo. Agisce di più al centro e sempre meno verso il bordo, quindi le colline vengono arrotondate.

## Alza <!-- #raise -->

Solleva il terreno sotto il pennello, un po' di più per ogni istante in cui tieni premuto il pulsante.

## Abbassa <!-- #lower -->

Fa scendere il terreno sotto il pennello. Abbassa il terreno per creare la conca di un lago ([Acqua](water.md)).

## Leviga <!-- #smooth -->

Avvicina ogni punto del terreno all'altezza dei punti vicini. Usalo per arrotondare gli spigoli, addolcire un pendio che le unità devono salire o raccordare un'area rialzata con il terreno intorno.

## Spiana <!-- #flatten -->

Porta il terreno sotto il pennello all'altezza del punto in cui hai iniziato la pennellata. Comincia in cima a una collina e dipingi verso l'esterno per creare un altopiano, oppure comincia in una valle per scavare un passaggio in piano. Edifici e fattorie vogliono terreno piano.

## Raggio (m) <!-- #radius-m -->

La dimensione del pennello: da 5 a 100 metri (all'inizio 20). Una casella è larga 5 m, quindi un raggio di 20 m copre circa 8 caselle in larghezza.

## Intensità <!-- #strength -->

Quanto è veloce il pennello: da 1 a 100 (all'inizio 20). Per **Alza** e **Abbassa** è il numero di gradini d'altezza al secondo al centro del pennello. Per **Leviga** e **Spiana** è la velocità con cui il terreno si avvicina al risultato.

## Altezze fini <!-- #fine-heights -->

All'inizio è attivato. Il terreno può allora assumere qualsiasi altezza tra un gradino e l'altro della mappa, e i pendii sono lisci.

- **Disattivato:** il pennello lavora a gradini interi, come nelle mappe del gioco originale.
- **Dove si conservano:** la parte fine di ogni altezza va in un file proprio di wkbai accanto alla mappa (`.wkbmap`). Il gioco originale legge solo i gradini interi della mappa, quindi vede le tue colline leggermente arrotondate per difetto.

## Che cosa succede dopo una pennellata <!-- #what-happens-after-a-stroke -->

- **L'acqua si ridistribuisce:** i laghi inondano il nuovo terreno. Una conca scavata accanto a un lago si riempie se è più bassa dell'acqua.
- **Gli oggetti poggiano sul nuovo terreno:** edifici, unità e alberi nell'area modificata salgono o scendono con esso.
- **Annulla** disfa l'intera pennellata ([Annulla e ripeti](index.md#undo-and-redo)).

## Consigli <!-- #tips -->

- **Le altezze sono gradini:** la mappa ha 256 gradini interi. La scala della mappa stabilisce quanto è alto un gradino, quindi la stessa intensità crea colline più alte su alcune mappe che su altre.
- **I pendii ripidi fermano le unità:** sul terreno molto ripido le unità restano bloccate. Lascia delle rampe verso ogni altopiano che gli eserciti devono poter raggiungere, e usa [Controlla](saving.md#check) per assicurarti che ogni partenza possa raggiungere le altre via terra.
- **L'altezza conta in battaglia:** le unità più in alto vedono più lontano, e questo dà agli arcieri una gittata maggiore. Vale la pena di combattere per una collina vicino al centro.
- **La fascia esterna:** i pennelli raggiungono anche la striscia di terra intorno all'area di gioco. Lì non gioca nessuno: fa da sfondo. Con [Estendi la mappa](help:option/extendMap) attivato, wkbai prosegue il territorio a partire da questa striscia.
