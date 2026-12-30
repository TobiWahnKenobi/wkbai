---
title: Scheda Vento e maree
order: 35
translation-of: ed839cf270c5
---

# Vento e maree <!-- #wind--tides -->

Propri di wkbai: un vento che soffia su tutta la mappa e l'alta e bassa marea, uguali per tutti i giocatori. La metà sinistra della scheda regola il vento e le maree; la metà destra elenca gli effetti del vento sulla partita.

![La scheda Vento e maree con il vento attivato](shot:frontend-skirmish-wind)

## Vento <!-- #wind -->

Attivato all'inizio. Il vento ha una direzione e un'intensità, che cambiano entrambe nel corso della partita. Le nuvole, la pioggia e la neve, il fumo e le fiamme, le onde del mare, l'erba, gli stendardi e gli alberi si muovono tutti con lui. Disattivato: tutto ha l'aspetto di prima, con una brezza leggera e costante, e il vento non cambia nulla nella partita.

Le impostazioni qui sotto compaiono quando è attivato.

## Da <!-- #from -->

Da dove viene il vento. Un clic passa alla scelta successiva, facendo il giro della bussola.

- **Casuale (per lo più da ovest)** (all'inizio): sorteggiato a ogni partita, da qualche punto del lato occidentale della bussola (da sud-sud-est fino a nord-nord-ovest), come i venti occidentali sull'Europa. Con le stagioni e un [clima](../../../mechanics/climate.md), invece, ogni fase del tempo porta il suo vento: di solito quello che prevale alla latitudine della mappa (gli alisei, i venti occidentali o i venti polari da est), ogni tanto da una direzione qualsiasi ([vento](../../../mechanics/seasons-weather.md#wind)).
- **Nord**, **Nord-nord-est**, **Nord-est**, **Est-nord-est**, **Est** e così via attorno alla bussola, le 16 direzioni fino a **Nord-nord-ovest**: da quel lato per tutta la partita. Il nord è la parte alta della minimappa.

## Intensità <!-- #strength -->

Quanto è forte il vento. Un clic passa alla scelta successiva.

- **In base al tempo** (all'inizio): lo decide il tempo. Calma con la nebbia, leggero con un'ondata di caldo, brezza con tempo sereno o nuvoloso, vivace con pioggia, acquaneve, rovesci e siccità, forte con la pioggia battente, burrasca con temporali, bufere di neve e burrasche. Un clima lo rende più ventoso o più calmo, e i fronti portano raffiche. Quando il tempo cambia, il vento sale o cala di conseguenza in circa 40 secondi, più in fretta se arriva una tempesta. Senza le stagioni lo decide il cielo scelto nella [scheda Stagioni e tempo](weather.md#clouds).
- **Calma**, **Leggero**, **Brezza**, **Forte**, **Burrasca**: più o meno quell'intensità per tutta la partita.

In ogni caso l'intensità sale e cala un po' con il passare del tempo, e ci sono raffiche.

## Cambia direzione <!-- #changes-direction -->

Attivato all'inizio. Il vento gira lentamente, fino a 35 gradi da una parte e dall'altra rispetto alla direzione da cui viene, e più in fretta nelle tempeste. Disattivato: mantiene la direzione per tutta la partita; solo con un clima il passaggio di un fronte lo fa comunque girare per qualche minuto.

## Effetti sulla partita <!-- #effects-on-the-game -->

Attivato all'inizio. Disattivato: il vento si vede soltanto. Attivato, ecco che cosa fa:

- **Incendi boschivi:** con le [stagioni](weather.md#seasons-and-weather), durante un'ondata di caldo o una siccità, con il vento nei prati e nei boschi scoppiano più spesso incendi. Si propagano più in fretta e più lontano, soprattutto sottovento, bruciano con più calore e si esauriscono prima, e danno fuoco più spesso agli edifici. Con un vento forte lanciano braci ben oltre le fiamme.
- **Raffreddamento da vento:** con le stagioni, il vento rende il freddo più pungente: circa 1,5 gradi in meno con una brezza tesa, 5 con una burrasca. Le unità all'aperto si congelano prima, soprattutto in una bufera di neve. Con il caldo le rinfresca un po'.
- **Barche:** navigano più veloci con il vento in poppa e più lente controvento ([navi](../../../mechanics/naval.md#sailing-and-the-wind)).

Il vento solleva anche le onde del mare: tanto più alte e lunghe quanto più è forte e quanta più acqua aperta c'è sopravento, basse su un lago, assenti con la calma, e dirette dove soffia il vento. I frangenti si rompono sulle rive verso cui corrono le onde; su una riva riparata dal vento l'acqua lambisce appena la sponda. Senza il vento le onde sono come nell'originale.

## Alta e bassa marea <!-- #ebb-and-tide -->

Attivato all'inizio. Il mare aperto cala e sale due volte per ogni giorno di gioco: di più con la luna nuova e piena (marea viva), di meno con la mezza luna (marea morta). Con la bassa marea le unità passano a guado sui bassifondi; l'acqua che risale taglia la strada a chi è ancora là, e le barche si arenano. Laghi e fiumi non hanno marea, e la linea dell'acqua della mappa è il punto più alto che la marea raggiunge. Funziona con o senza vento. Vedi [Alta e bassa marea](../../../mechanics/tides.md). Disattivato: il mare resta alla linea della mappa.

Il modo in cui gli alberi e l'erba si muovono al vento è una tua impostazione grafica: Opzioni, Terreno ed erba, [Alberi al vento](help:option/windTrees) ed [Erba al vento](help:option/grassWind). L'[anemometro](../../hud/top-bar.md#wind-gauge) mostra il vento durante la partita.

> wkbai: il gioco originale non ha né vento né maree. Con entrambi disattivati, il gioco è quello di prima. La campagna non ha né l'uno né le altre.
