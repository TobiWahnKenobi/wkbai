---
title: Piazzare gli edifici
order: 60
translation-of: dbfdfb4d87b3
---

# Piazzare gli edifici <!-- #placing-buildings -->

![Una caserma da piazzare: la pianta verde e il suo cerchio di portata](shot:controls-placement-valid)

## Per cominciare <!-- #starting -->

Seleziona uno o più contadini (o altri costruttori) e fai clic su un edificio nel [menu di costruzione](../ui/hud/command-panel.md#build-menu) in alto a sinistra.

## L'anteprima <!-- #the-preview -->

L'edificio segue il mouse sul terreno, agganciato alle caselle di 5 m della mappa, e appare **come sarà una volta finito**:

- **verde:** può stare lì;
- **rosso:** non può;
- **quadrati a terra:** uno per ogni casella che occupa, verde o rosso, così vedi quali caselle danno problemi;
- **cerchi di portata:** alcuni edifici mostrano fin dove arriva la loro azione.

## Ruotarlo <!-- #turning-it -->

- **[** lo ruota di un quarto di giro da una parte, **]** dall'altra.
- Sono i due tasti a destra della P, qualunque simbolo vi sia stampato sulla tua tastiera (Ü e + su una tastiera tedesca).
- Ogni nuova scelta parte senza rotazione. Azioni dei tasti: [Ruota l'edificio da piazzare](keys.md#selection-and-orders).

## Piazzarlo <!-- #placing-it -->

- **Clic destro:** le fondamenta vengono piazzate e i costruttori selezionati vanno a costruirlo.
- **Maiusc + clic destro:** i costruttori lo aggiungono alla loro coda e tu continui a piazzare: con un altro clic destro ne metti uno uguale.
- **Ctrl + clic destro:** lo costruiscono per primo, e anche così continui a piazzare.
- **Clic sinistro:** smetti di piazzare senza costruire.

## Perché lì non si può <!-- #why-it-cant-go-there -->

![Un'anteprima rossa con il riquadro «Impossibile costruire qui»](shot:controls-placement-refused)

Dove la posizione viene rifiutata, un riquadro rosso scuro sotto il cursore dice perché, con le parole del gioco:

- il terreno è occupato (un altro edificio, un albero, un'unità di mezzo);
- il terreno è del tipo sbagliato (acqua, per esempio) o troppo ripido;
- si sovrappone a un edificio vicino;
- dev'essere **collegato a una città**: gli edifici cittadini vanno dentro o proprio a ridosso delle mura di una città intorno al tuo maniero, mastio, castello o palazzo;
- dev'essere **lontano da ogni città** (il centro di un nuovo villaggio);
- un nuovo muro attraverserebbe una porta fortificata, oppure un edificio rurale finirebbe dentro le mura.

## Fattorie e terreno fertile <!-- #farms-and-fertile-soil -->

Mentre piazzi una fattoria, una descrizione comandi valuta il terreno sotto di essa: arido, normale o fertile, con la fertilità in percentuale (dal 50 al 150%). Vedi [Agricoltura](help:mechanic/farming).

## Tracciare un muro <!-- #laying-a-wall -->

Un muro (palizzata, mura fortificate, mura merlate, bastioni) si traccia trascinando:

- **Tieni premuto il pulsante destro** dove il muro comincia, trascina fino a dove deve finire e rilascia.
- **Dritto:** se trascini lungo una riga o una colonna di caselle, ottieni un unico tratto dritto.
- **Con un angolo:** se trascini fuori da quella linea, il muro svolta una volta, ad angolo retto. Il primo tratto segue il lato più lungo del trascinamento, dove svolta c'è un pezzo d'angolo e il secondo tratto arriva alla casella sotto il cursore.
- **L'anteprima** ne mostra ogni pezzo, angolo compreso, verde o rosso. Un pezzo rosso non viene piazzato; gli altri sì.
- **I costruttori** realizzano i pezzi in ordine, dall'inizio alla fine passando per l'angolo. Maiusc e Ctrl funzionano come per qualsiasi edificio.

## Le mura intorno a una città <!-- #walls-round-a-city -->

Quando un edificio cittadino ingrandisce una città, l'anteprima mostra i pali con gli stendardi del nuovo tratto di palizzata che la circonderà, su caselle verdi. Le vecchie mura che finirebbero dentro la città spariscono dall'anteprima: verranno abbattute.

## Una porta fortificata in un muro <!-- #a-gatehouse-in-a-wall -->

Una porta fortificata si costruisce dentro un muro, come nell'originale:

- **Punta il tuo muro.** Sposta la porta fortificata su un tratto dritto di un tuo muro. L'anteprima salta sul pezzo di muro sotto il cursore, anche quando il punto del terreno indicato dal cursore è una o due caselle più indietro, e orienta la porta lungo il muro.
- **Piazzala.** I pezzi di muro sotto di essa spariscono dall'anteprima; una volta piazzata non ci sono più, e le estremità del muro si congiungono alla porta.
- **Dove non può andare:** sull'angolo di un muro, su un'altra porta fortificata, di traverso a una fila di fondamenta di muro o sul muro di qualcun altro.

> wkbai: l'anteprima, i quadrati della pianta, il riquadro del rifiuto e i quarti di giro seguono l'originale. Il muro che, trascinando, svolta una volta ad angolo retto è un'aggiunta di wkbai. Le regole sulle città sono quelle dell'originale, lette dal suo codice.
