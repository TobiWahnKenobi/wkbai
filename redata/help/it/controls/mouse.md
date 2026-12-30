---
title: Mouse
order: 10
translation-of: 0a9c9f64a6fa
---

# Mouse <!-- #mouse -->

## Pulsante sinistro <!-- #left-button -->

| Su | Azione | Effetto |
|---|---|---|
| Una tua unità o un tuo edificio | Clic | Lo seleziona (la selezione viene sostituita) |
| | Maiusc + clic | Lo aggiunge alla selezione |
| | Doppio clic | Seleziona tutti quelli dello stesso tipo entro 25 m (per alcuni soldati è il contrario: vedi [Tutti quelli di un tipo](selection.md#all-of-a-kind)) |
| Terreno vuoto | Clic | Svuota la selezione |
| | Trascinamento | Disegna un riquadro; quando rilasci, viene selezionato ciò che contiene |
| Un pulsante, la minimappa, una finestra | Clic | Lo usa; sul campo di battaglia sottostante non cambia nulla |
| Mentre piazzi un edificio | Clic | Smette di piazzarlo |

I dettagli sono in [Selezionare](selection.md).

## Pulsante destro <!-- #right-button -->

| Su | Azione | Effetto |
|---|---|---|
| Qualsiasi cosa, con una selezione | Clic | Dà l'ordine mostrato dal [cursore](../ui/hud/cursors.md) |
| Il terreno | Clic e trascinamento | Uno spostamento, con l'orientamento verso cui hai trascinato |
| Il terreno, con un edificio selezionato | Clic | Stabilisce dove vanno le sue nuove unità |
| Mentre piazzi un edificio | Clic | Lo piazza |
| Un pulsante degli ordini | Clic | Annulla quell'ordine, o ne toglie uno dalla coda di addestramento |
| Una casella dei tributi | Clic | 10 in meno |

I dettagli sono in [Ordini](orders.md).

## Maiusc e Ctrl <!-- #shift-and-ctrl -->

Con gli ordini, i modificatori cambiano **quando** l'ordine viene eseguito:

- **nessun modificatore:** subito, lasciando perdere tutto il resto;
- **Maiusc:** dopo gli ordini in corso (una coda);
- **Ctrl:** per primo, poi si torna agli ordini in corso.

Con la selezione, **Maiusc** aggiunge. Con l'addestramento, **Maiusc** ne ordina dieci alla volta.

## Pulsante centrale e rotella <!-- #middle-button-and-wheel -->

- **Tieni premuto il pulsante centrale** e muovi il mouse: ruota la visuale (a sinistra e a destra; con la visuale libera anche in su e in giù).
- **Rotella:** alza o abbassa la visuale; con la visuale fissa, avvicina e allontana lo zoom. **Inverti la rotella del mouse** ([opzione](help:option/invertMouseWheel)) scambia le direzioni.

## Pulsante laterale <!-- #side-button -->

Tieni premuto il primo pulsante laterale del mouse (quello «indietro») e muovi il mouse in su o in giù: la visuale sale o scende.

## Ai bordi della finestra <!-- #at-the-windows-edge -->

Con **Scorri ai bordi della finestra** ([opzione](help:option/edgeScroll), all'inizio disattivata), se porti il mouse sul bordo della finestra la visuale scorre da quella parte.

Per i limiti e le velocità della visuale vedi [Visuale](camera.md).

> wkbai: un clic che si sposta leggermente mentre è premuto conta già come un piccolo riquadro. L'originale creava un riquadro solo oltre i 25 pixel; di solito, comunque, il piccolo riquadro contiene ciò su cui hai fatto clic.
