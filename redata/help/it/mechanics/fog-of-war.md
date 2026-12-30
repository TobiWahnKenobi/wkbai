---
title: Nebbia di guerra e visuale
order: 120
translation-of: b353353108ee
---

# Nebbia di guerra e visuale <!-- #fog-of-war-and-sight -->

Vedi solo ciò che vedono le tue unità e i tuoi edifici. Tutto il resto della mappa è più scuro, e lì le unità nemiche sono nascoste, sulla mappa e sulla minimappa.

## Che cosa è nascosto <!-- #what-is-hidden -->

- **Le unità nemiche** (con le loro frecce e i loro tiri) fuori dalla tua visuale non vengono mostrate.
- **Gli edifici nemici** compaiono solo dopo che li hai visti, e poi **come li hai visti l'ultima volta**: un edificio distrutto fuori dalla tua visuale resta sulla tua mappa finché non torni a guardare. Gli edifici neutrali che fanno parte della mappa si vedono sempre.
- **Gli alberi** sono mostrati come li hai visti l'ultima volta (sotto).
- **Il terreno** è sempre disegnato, solo più scuro.
- **Le unità dei tuoi alleati** si vedono sempre, ma non rischiarano la mappa per te, a meno che gli alleati non condividano la loro visuale (sotto).

## Alberi <!-- #trees -->

All'inizio conosci tutti gli alberi della mappa così come sono. In seguito vedi cambiare un albero solo dove puoi vederlo tu, o un alleato che condivide la visuale con te:

- **Abbattuto, esaurito o rimosso fuori dalla tua visuale:** resta disegnato in piedi, sulla mappa e sulla minimappa, finché non rivedi il punto in cui stava.
- **Nuovo o ricresciuto fuori dalla tua visuale:** non compare finché non lo vedi.
- Un albero che cade nella nebbia non produce né suoni né effetti.

Così i taglialegna di un nemico possono disboscare un'intera zona dietro la nebbia senza che la tua mappa lo mostri. Il tuo ricordo degli alberi è conservato nei salvataggi. In multigiocatore il ricordo di un invitato resta sul suo computer e non viene salvato.

## Quanto vede lontano un'unità <!-- #how-far-a-unit-sees -->

- Ogni tipo ha un **raggio visivo** (un contadino 7, cioè 35 m; molti soldati di più). Si conta in caselle di 5 m, in tutte e tre le direzioni.
- **Altezza.** Ogni metro sopra il punto più basso della mappa aggiunge 0,6 m alla visuale di un'unità. Un esploratore su una collina di 50 m vede 30 m più lontano di uno nella valle. Lo stesso vale per gli edifici.
- **La gittata è il raggio visivo.** Un arciere tira fin dove vede, quindi un terreno alto allunga anche la sua gittata ([combattimento](combat.md#missiles)).
- **La notte e il tempo** (propri di wkbai, se attivati nella sala) lo accorciano lontano dalla luce: di notte a un valore tra 0,40 e 0,70, secondo la luna e le nuvole ([la visuale di notte](day-night.md#night-sight)), nella nebbia a 0,6, in una bufera di neve alla metà ([la visuale con il maltempo](seasons-weather.md#sight-in-bad-weather)). Con i [tipi di nebbia](seasons-weather.md#the-kinds-of-fog) attivati nella sala, la nebbia più fitta lascia solo 0,25, e una nebbia può anche coprire una sola parte della mappa e accorciare la visuale solo lì.
- Alcuni poteri ed edifici cambiano la visuale: la ricerca dell'osservatorio, gli Atti di Dio *Visioni* e *Infliggere cecità* e altri, indicati nelle rispettive pagine.

## Alleati <!-- #allies -->

- Con **Visuale di squadra** attivata nella sala, gli alleati vedono fin dall'inizio ciò che vedono gli altri.
- Altrimenti un giocatore condivide la sua visuale con gli alleati quando ha la ricerca [Visuale condivisa](../upgrades/reconnaissance.md) (alla stazione commerciale).

## Rivelazioni momentanee <!-- #brief-reveals -->

Alcuni eventi ti mostrano il nemico per un momento, anche nella nebbia:

- un'unità colpita da un proiettile vede chi le ha tirato per circa 3 secondi;
- l'artiglieria che ti bombarda, e l'Atto di Dio di un sacerdote contro di te, si vedono per 10 secondi attorno a chi li ha usati;
- [Spiare la fanteria](../commands/spy-on-infantry.md), l'ordine di una spia, rivela le truppe del nemico per 10 secondi.

## Impostazioni <!-- #settings -->

- **Senza nebbia di guerra** (sala) mostra a tutti l'intera mappa per tutta la partita. È disattivata per impostazione predefinita. La campagna ha sempre la nebbia.
- **Quando la partita finisce** per te (vinta o persa) mentre altri giocano ancora, la nebbia si dirada e puoi guardare tutto. Da quel momento puoi chattare solo con gli altri che guardano.
- **Registrazioni e spettatori** vedono l'intera mappa.

![La stessa valle vista da un esploratore su una collina e da uno più in basso](shot:mech-fog-hill-scout)

> **wkbai.** Le versioni precedenti di wkbai mostravano ogni albero nella nebbia com'era davvero. L'oscurità esatta della nebbia dell'originale non è stata letta dai suoi file; quella di wkbai è una stima ricavata da schermate.
