---
title: Minimappa
order: 50
translation-of: a2500c757276
---

# Minimappa <!-- #minimap -->

![Il pannello della minimappa, con i quattro pulsanti ad arco e un punto d'allarme rosso](shot:hud-minimap)

Il pannello rotondo nell'angolo in basso a destra contiene una mappa di tutta l'area di gioco, con il nord in alto.

## Che cosa mostra <!-- #what-it-shows -->

- **Il territorio:** l'immagine propria della mappa. Con il tempo attivato, ci si vedono anche la neve e il ghiaccio.
- **La nebbia di guerra:** dove nessuna delle tue unità vede, la mappa è più scura (con la nebbia di guerra attiva; vedi [Nebbia di guerra](help:mechanic/fog-of-war)).
- **Unità ed edifici** come quadratini nel colore del loro giocatore; quelli degli edifici sono più grandi. Gli alberi e le altre risorse neutrali sono verde scuro; un bosco appare come una macchia verde scuro, con un punto per ogni punto della minimappa, bianca quando gli alberi sono sotto la neve.
- **I nemici nella nebbia:** le unità nemiche che non puoi vedere non compaiono; gli edifici nemici compaiono dove li hai visti l'ultima volta.
- **Un nemico travestito** appare nel tuo colore, così come lo vedi tu.

Una mappa non quadrata sta al centro del quadrato, con fasce scure ai lati, come nell'originale.

## Il segno della telecamera <!-- #the-camera-marker -->

Una freccia bianca indica dove si trova la telecamera e in che direzione guarda.

## Spostare la visuale <!-- #moving-the-camera -->

- **Fai clic** sulla minimappa: la visuale va a inquadrare quel punto. Ci scivola in circa un terzo di secondo; con **Aggancio della visuale** attivato ([opzione](help:option/cameraSnapping)) ci salta subito.
- **Tieni premuto e trascina** sulla minimappa: la visuale segue il mouse.
- Un clic sulle fasce scure di una mappa non quadrata porta al bordo più vicino.

Un clic sulla minimappa non seleziona nulla e non dà mai ordini.

## I quattro pulsanti <!-- #the-four-buttons -->

I quattro archi attorno alla mappa sono pulsanti. Un arco con il **bordo verde** è attivato.

| Arco | Pulsante | Che cosa fa |
|---|---|---|
| Sinistro | **Unità militari** | Mostra o nasconde i soldati sulla mappa. |
| Inferiore | **Unità civili** | Mostra o nasconde i contadini e gli altri civili. |
| Destro | **Risorse** | Mostra o nasconde alberi, miniere e altre risorse. |
| Superiore | **Attività dei contadini** | Apre i tubi delle [attività dei contadini](peasant-activity.md) sopra la minimappa. Ogni clic passa allo stato successivo: chiuso, il tubo dei contadini inattivi, tutti e cinque i tubi, chiuso. |

A quale gruppo appartiene un oggetto lo stabiliscono i dati di gioco. Nascondere un gruppo serve solo a mettere ordine sulla mappa; nella partita non cambia nulla.

## Segnali <!-- #pings -->

Un **anello bianco che si stringe** su un luogo per un secondo e mezzo mostra dove ti ha appena portato un tasto: un [tasto di selezione](../../controls/selection.md#selection-keys) (V, I, B …) o **Home** (l'ultimo avviso).

## Allarmi <!-- #alerts -->

I dati di gioco ti avvisano sulla minimappa:

- **un quadrato lampeggiante:** in quel punto sta succedendo qualcosa, per qualche secondo, per esempio una tua unità è sotto attacco (rosso);
- **cerchi che si chiudono:** anelli che si stringono su un luogo uno dopo l'altro, per esempio un edificio in fiamme (arancione) o un avvistamento di un esploratore o di una torre (verde).

Il colore lo sceglie lo script: rosso, arancione, verde, giallo, bianco, blu, o il colore di un giocatore. **Home** porta la visuale, uno dopo l'altro, ai luoghi degli ultimi quattro avvisi, dal più recente.

> wkbai: i due allarmi per script dell'originale ci sono ancora; le loro dimensioni e la loro velocità esatte sulla minimappa dell'originale non sono state misurate.

## Segni degli obiettivi <!-- #objective-markers -->

Nei tutorial e in alcuni livelli della campagna, un **anello dorato che pulsa**, allargandosi e stringendosi, segna il luogo a cui si riferisce un obiettivo, o segue l'unità a cui si riferisce.

## In una registrazione <!-- #in-a-replay -->

Una registrazione segna per un po' i suoi avvenimenti sulla minimappa con le icone del gioco: spade incrociate per una battaglia, una macchina d'assedio, una spada per una scorreria, un edificio per un nuovo insediamento, un fuoco guizzante per un edificio distrutto, una croce rossa lampeggiante per un giocatore sconfitto. L'icona di un combattimento pulsa finché questo dura. Vedi [Comandi della registrazione](replay-controls.md).
