---
title: Maree
order: 87
translation-of: 78214bfd01bc
---

# Maree <!-- #tides -->

La sezione **Maree** imposta di quanto scende il mare aperto con la bassa marea sulla tua mappa, nelle partite con [Alta e bassa marea](../frontend/skirmish/wind.md#ebb-and-tide) attivato nella sala. Compare in ogni modalità dell'[editor di mappe](index.md), sotto [Clima](climate.md); fai clic sul titolo per aprirla.

La linea dell'acqua della mappa è l'alta marea viva: da lì la marea fa solo scendere il mare, di tutta l'escursione con le maree vive e del 37% di essa con le maree morte ([Alta e bassa marea](../../mechanics/tides.md)). Laghi e fiumi non hanno maree.

## L'escursione <!-- #the-range -->

- **Escursione automatica** (all'inizio attivata): il gioco ricava l'escursione dalla mappa: 1,5 m su una costa aperta, meno in un mare quasi tutto chiuso dalla terra, di più su bassi fondali e nelle baie (al massimo 3 m).
- **Escursione di marea viva sulla costa aperta:** con l'escursione automatica disattivata, l'escursione di una costa aperta con le maree vive, da 0 a 3 m. Bassi fondali e baie ne hanno comunque una maggiore.

## Ora dell'alta marea <!-- #time-of-high-water -->

In quale momento del giorno arrivano le alte maree, come quota di mezza giornata (da 0 a 0,99). Le due alte maree del giorno si spostano di questo valore.

## L'escursione propria di ogni regione <!-- #each-regions-own-range -->

Quando la mappa ha più di una regione marina ([regioni marine](water.md#sea-regions-wind)), ognuna ha una riga con la sua lettera (da A a H) e il suo nome: spunta **escursione propria** per dare a quella regione un'escursione sua con il cursore accanto. Senza la spunta vale quella della mappa.

## Mostra l'alta e la bassa marea <!-- #preview-high-and-low-water -->

- **Mostra l'alta marea** e **Mostra la bassa marea** attivano le maree nell'editor, come maree vive, e impostano l'ora su quell'alta o bassa marea, così vedi dove si scoprono le secche e quali acque diventano impraticabili per le barche.
- **Senza maree** riporta il mare alla linea della mappa.

## Il resoconto <!-- #the-report -->

Sotto i pulsanti, per ogni regione marina: la sua escursione di marea viva e di marea morta (e «(chiusa)» per un mare chiuso dalla terra), e che cosa fa sulla mappa la bassa marea viva: quante caselle di secche scopre (troppo profonde da guadare con l'alta marea, guadabili con la bassa), quanto fondale lascia all'asciutto e dove le barche perdono l'acqua. Una mappa senza mare aperto dice di non avere maree.

## Salvataggio <!-- #saving -->

[Salva mappa](saving.md#save-map) scrive le maree nel file `map.json` della mappa, come `environment.tides` ([il formato di mappa di wkbai](map-format.md)), una volta che le hai modificate.

> wkbai: il gioco originale non ha maree.
