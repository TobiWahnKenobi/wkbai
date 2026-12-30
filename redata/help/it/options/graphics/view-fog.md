---
title: Vista e nebbia
order: 10
translation-of: be9c88d402b3
---

# Vista e nebbia <!-- #view-and-fog -->

Fin dove puoi vedere, la foschia in lontananza e quanto è ampia la visuale. Le distanze sono nelle unità del gioco (una casella della mappa è 5 unità).

La [qualità grafica](quality.md) imposta la distanza visiva e la nebbia; poi puoi cambiarle qui senza perdere il livello.

![Grafica > Vista e nebbia](shot:options-view)

## Distanza visiva: mappa intera <!-- #view-distance-whole-map -->

Attivato: viene disegnato tutto ciò che c'è sulla mappa, per quanto lontano. Disattivato (predefinito): vale la Distanza visiva qui sotto.

- **Costo:** con la visuale molto in alto su una mappa grande, c'è molto di più da disegnare. Sui computer di oggi di solito incide poco.

## Distanza visiva <!-- #view-distance -->

Fino a che distanza dalla telecamera vengono disegnati il paesaggio e tutto ciò che contiene: da 100 a 50.000, predefinito 350 (quella dell'originale). La nebbia in lontananza cresce di pari passo, così il limite sfuma invece di finire di netto. Non è disponibile quando è attivato Distanza visiva: mappa intera.

- **Costo:** più lontano arriva, più c'è da disegnare; si nota solo con la visuale molto in alto.

## Senza nebbia <!-- #fog-off -->

Attivato: nessuna nebbia in lontananza; il paesaggio resta limpido fino alla distanza visiva, e nemmeno pioggia, neve e nebbia accorciano la vista ([Foschia del tempo](shadows-light.md#weather-haze-air-fog)). Disattivato in modo predefinito e con ogni qualità; Ultra non ha nebbia in lontananza sulla mappa nemmeno senza questa opzione, solo la foschia del tempo.

## Distanze della nebbia a scelta <!-- #own-fog-distances -->

Attivato: la nebbia usa le due distanze qui sotto invece di seguire la distanza visiva. Predefinito: disattivato. Non è disponibile quando è attivato Senza nebbia.

## Nebbia: inizio <!-- #fog-near -->

Con Distanze della nebbia a scelta: dove comincia la nebbia, da 1 a 50.000. Predefinito 166.

## Nebbia: fine (opaca) <!-- #fog-far-opaque -->

Con Distanze della nebbia a scelta: dove la nebbia ha nascosto tutto, da 1 a 50.000. Predefinito 332. Tienila entro la distanza visiva, altrimenti il paesaggio finisce prima della nebbia.

## Inizio della nebbia (quota della fine) <!-- #fog-start-of-fog-end -->

Senza Distanze della nebbia a scelta: dove comincia la nebbia, come quota della distanza a cui finisce: da 0 a 0,99, predefinito 0,5 (a metà). Valori più piccoli danno una foschia lunga e morbida, valori più grandi una fascia stretta verso la fine. In una partita con [giorno e notte o stagioni](../../ui/frontend/skirmish/weather.md) attivi nella sala, il posto di questa nebbia lo prende la [Foschia del tempo](shadows-light.md#weather-haze-air-fog): la nebbia in lontananza è allora solo una fascia stretta prima della fine della vista, e questa impostazione non ha effetto e non è disponibile.

## Colore della nebbia a scelta <!-- #own-fog-colour -->

Attivato: la nebbia ha il colore impostato qui sotto invece di quello della mappa. Predefinito: disattivato.

## Colore della nebbia: rosso <!-- #fog-colour-red -->

Con Colore della nebbia a scelta: la componente rossa del colore, da 0 a 1. Predefinito 0,62.

## Colore della nebbia: verde <!-- #fog-colour-green -->

Con Colore della nebbia a scelta: la componente verde, da 0 a 1. Predefinito 0,77.

## Colore della nebbia: blu <!-- #fog-colour-blue -->

Con Colore della nebbia a scelta: la componente blu, da 0 a 1. Predefinito 0,90. Un campione dopo questo cursore mostra il colore che risulta dai tre.

## Nebbia ai bordi <!-- #map-edge-fog -->

Attivato (predefinito): il territorio fuori dall'area di gioco sfuma nella nebbia prima che finisca la mappa, così non ne vedi mai il bordo cadere nel vuoto. Con [Estendi la mappa](terrain-grass.md#extend-map) attivato, il territorio disegnato arriva più in là, oltre la mappa.

## Nebbia ai bordi: inizio <!-- #edge-fog-starts -->

Con Nebbia ai bordi: dove comincia la nebbia, misurato nella fascia tra il bordo dell'area di gioco (0) e la fine del terreno della mappa (1). Da -1 a 0,95, predefinito -0,25: un po' all'interno dell'area di gioco.

## Nebbia ai bordi: opaca a <!-- #edge-fog-opaque-at -->

Con Nebbia ai bordi: dove nasconde tutto, sulla stessa scala, da 0 a 0,95. Predefinito 0,5, a metà della fascia.

## Campo visivo <!-- #field-of-view -->

Quanto è ampia la visuale, dall'alto in basso, in gradi: da 20 a 100, predefinito 52. I valori stretti fanno pensare a un teleobiettivo, quelli ampi mostrano più cose intorno a te.

> wkbai: nell'originale la distanza visiva e la nebbia sono fisse. Tutte queste impostazioni sono aggiunte di wkbai; i valori predefiniti e la qualità Originale danno quelli dell'originale.
