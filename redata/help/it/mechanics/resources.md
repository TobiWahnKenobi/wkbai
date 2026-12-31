---
title: Risorse
order: 10
translation-of: 218611af4635
---

# Risorse <!-- #resources -->

La barra superiore mostra tre scorte: **cibo**, **materiali** e **oro**. Tutto ciò che addestri, costruisci o ricerchi si paga con queste. I contadini raccolgono le materie prime nei campi e nei boschi e le portano a casa; conta solo ciò che arriva a un edificio di deposito.

![Come le risorse arrivano nelle tue scorte](../../img/mechanics/resource-flow.svg)

## I quattro beni <!-- #the-four-goods -->

| Bene | Da dove viene | Note |
|---|---|---|
| **Cibo** | [Fattorie](../buildings/standard-farm.md), con un coltivatore ciascuna | La resa di una fattoria dipende dal terreno su cui si trova (vedi sotto). Nei dati di gioco né la pesca né la caccia riempiono le scorte. |
| **Materiali** (legna) | Alberi: da 95 a 300 di legna ciascuno | Un contadino taglia 1 di legna a colpo. Un albero abbattuto è perso. |
| **Pietra** | Affioramenti di pietra: da 10 a 200 di pietra ciascuno | La pietra non ha una scorta propria: ogni pietra consegnata aggiunge **2 materiali**. |
| **Oro** | Giacimenti d'oro (da 10 a 200 oro), [botteghe](../buildings/shop-stone.md), [mercanti](../units/merchant.md), tributi | Un giacimento si riduce via via che lo si sfrutta e sparisce quando è vuoto. |

**Scorta iniziale.** La stabilisce la sala: per impostazione predefinita 500 cibo, 500 materiali e 200 oro. *Risorse casuali* (Disattivato, Basso, Medio, Alto; Medio per impostazione predefinita) toglie all'inizio gli affioramenti di pietra e i giacimenti d'oro propri della mappa e ne sparge di nuovi: alcuni vicino al maniero di ogni giocatore e altri su tutta la mappa, tanti di più quanto più alta è l'impostazione. Disattivato mantiene quelli della mappa. Gli alberi non cambiano mai. (Per metterli nelle tue mappe: [la modalità Oggetti dell'editor di mappe](../ui/editor/objects.md#tips).) Nella campagna cominci con ciò che il tuo profilo ti porta dietro ([campagna](campaign.md)).

## Fattorie e terreno <!-- #farms-and-the-ground -->

Una fattoria prende la sua fertilità dal terreno su cui sorge, una volta sola, quando la piazzi:

| Terreno | Fattoria | Cibo per colpo di zappa |
|---|---|---|
| fertile | Fattoria fertile | 1,5 |
| comune | Fattoria normale | 1 |
| arido | Fattoria arida | 0,5 |

In una fattoria lavora un solo contadino alla volta. Mentre lavora, un coltivatore aumenta anche il tuo **sostentamento**, che conta più del cibo stesso: vedi [cibo, popolazione e consumo](population-and-food.md).

## Trasporto e consegna <!-- #carrying-and-delivering -->

- **Carico.** Un contadino porta al massimo **10** di un solo bene, poi va al punto di consegna più vicino. Un contadino che ha pregato in chiesa ne porta **12** o più, almeno fino al suo prossimo giorno di riposo ([i contadini e il loro lavoro](peasants-and-work.md#church-and-maypole)).
- **Dove.**
  - Il **maniero** (poi mastio, castello o palazzo) e un **[magazzino](../buildings/warehouse-stone.md)** mettono i beni direttamente nelle tue scorte.
  - Un **[villaggio](../buildings/village-wood.md)** li tiene nel proprio deposito. Poi un [carretto](../units/cart.md) (fino a 500) li porta al maniero. Un nuovo villaggio, appena finito, chiede un carretto al maniero più vicino.
- **Mulini lungo la strada.** Un coltivatore che passa entro 40 m da un [mulino a vento](../buildings/windmill.md) mentre va a consegnare raddoppia il suo carico; un taglialegna fa lo stesso con una [segheria](../buildings/sawmill.md). Le ricerche *Mulino a vento avanzato* e *Segheria avanzata* portano il bonus a ×2,5.
- **Dal cibo si toglie il consumo.** Alla consegna il cibo è ridotto della quota che il tuo esercito mangia. Vedi [la penalità per il consumo](population-and-food.md#the-upkeep-penalty).

## Oro <!-- #gold -->

- **L'estrazione** dà 1 oro a colpo da un giacimento d'oro.
- **Botteghe.** Un contadino che tiene una bottega trasforma i materiali in oro: ogni ciclo prende 1 unità di materiali dalle tue scorte e produce 0,28 oro. Con una [banca](../buildings/bank.md) entro 60 m dalla sua strada, l'oro vale 1,5 volte tanto. Una bottega si ferma quando finiscono i materiali.
- **Commercio.** I [mercanti](../units/merchant.md) portano merci tra una [stazione commerciale](../buildings/trading-post.md) e la tua città. Più la stazione è lontana dal punto di consegna, più oro frutta ogni viaggio.
- **Un tributo** da un altro giocatore arriva subito ([diplomazia](diplomacy.md#tributes)).

## Sacchi e perdite <!-- #sacks-and-losses -->

- **Sacchi.** Un villaggio o un carretto distrutto con dei beni dentro li lascia a terra in sacchi. Qualsiasi contadino (o un carro di rifornimenti) può raccogliere un sacco e consegnarlo, tuo o nemico che sia.
- **Residenza distrutta.** Le tue scorte sono ripartite tra le tue residenze. Quando un nemico ne distrugge una, perdi le scorte divise per (il numero di queste residenze + 1), e il nemico le guadagna.

## Dove si vede <!-- #where-to-see-it -->

La barra superiore mostra le tre scorte e la barra del cibo; il pannello delle attività sopra la minimappa mostra quanti contadini svolgono ogni lavoro. Vedi [la barra superiore](../ui/hud/top-bar.md) e [attività dei contadini](../ui/hud/peasant-activity.md).

![La barra superiore con cibo, materiali e oro, e un contadino che porta legna](shot:mech-resources-topbar)

> **wkbai.** Con le stagioni di wkbai attive, d'inverno i campi non danno nulla, e i coltivatori che svernano al chiuso aggiungono un piccolo bonus a legna e oro ([stagioni e tempo](seasons-weather.md), [i contadini di notte e d'inverno](peasant-lodging.md)).
