---
title: Selezionare
order: 30
translation-of: f289b9a1ba96
---

# Selezionare <!-- #selecting -->

Ciò che selezioni riceve i tuoi ordini. Il suo [pannello di selezione](../ui/hud/selection-panel.md) e i [pulsanti degli ordini](../ui/hud/command-panel.md) compaiono in basso a sinistra.

## Con un clic <!-- #clicking -->

- **Clic** su una tua unità o un tuo edificio: resta selezionato solo quello.
- **Maiusc + clic:** lo aggiunge alla selezione. (Se era già selezionato, rimane tale.)
- **Clic sul terreno:** non c'è più nulla di selezionato.
- Se punti qualcosa che non puoi selezionare (un nemico, un albero), compare comunque nel pannello di selezione, purché non ci sia nulla di selezionato.

## Tutti quelli di un tipo <!-- #all-of-a-kind -->

Scegli tutte le unità di un tipo **entro 25 m** da quella su cui fai clic:

- **Doppio clic** su un'unità: tutte quelle del suo tipo nei dintorni.
- **Alcuni soldati** (quando lo stabiliscono i dati di gioco) funzionano al contrario: un clic **singolo** prende tutti quelli del loro tipo nei dintorni, un doppio clic solo quello.
- **Un solo clic seleziona tutte le unità** ([opzione](help:option/singleClickSelectsAll), all'inizio attivata): se la disattivi, un clic singolo vale sempre per una sola unità e un doppio clic per tutte quelle del suo tipo.

> wkbai: l'originale parla di «unità locali»; per wkbai sono quelle entro 25 m dall'unità su cui hai fatto clic, che siano sullo schermo o no.

## Con un riquadro <!-- #box-selection -->

![Un riquadro di selezione disegnato intorno a un gruppo di arcieri](shot:controls-box-select)

Premi il pulsante sinistro sul terreno e trascina: un riquadro bianco segue il mouse. Quando rilasci, tutto ciò che è tuo e ha il centro dentro il riquadro viene **aggiunto**. Senza Maiusc la pressione ha già svuotato la selezione, quindi ottieni solo il contenuto del riquadro; con Maiusc lo aggiungi a ciò che avevi.

## Che cosa si può selezionare insieme <!-- #what-can-be-selected-together -->

Il gioco riordina la selezione di continuo:

- restano solo le **tue** unità e i **tuoi** edifici; nemici e cose neutrali non si possono selezionare;
- se è selezionata almeno un'unità, **gli edifici vengono esclusi**: un riquadro intorno a una città e ai suoi contadini seleziona i contadini;
- un soldato in **formazione** rappresenta la sua formazione: viene selezionata quella;
- **non c'è limite** al numero.

## Gruppi <!-- #control-groups -->

| Tasti | Effetto |
|---|---|
| **Ctrl + 1 ... 9, 0** (o Ctrl + Tast. num. 1 ... 9) | Memorizza la selezione come quel gruppo, sostituendo ciò che conteneva |
| **1 ... 9, 0** (o Tast. num. 1 ... 9) | Seleziona di nuovo quel gruppo |
| Lo stesso numero **due volte** entro 0,4 secondi | Porta anche la visuale al centro del gruppo |

Le unità perse nel frattempo vengono escluse. Tast. num. 0 non è un gruppo: ruota la visuale.

## Tasti di selezione <!-- #selection-keys -->

Un tasto per ogni tipo di cosa; premilo di nuovo per passare alla successiva, a partire da quella più vicina alla visuale. La visuale ci va e un anello bianco la segnala sulla minimappa. Se nel frattempo premi un altro tasto, si ricomincia da capo.

| Tasto | Seleziona |
|---|---|
| **V** | Un villaggio |
| **I** | Un contadino inattivo |
| **X** | Un sacerdote, un vescovo, un inquisitore, un druido, una succube, una somma sacerdotessa o uno zappatore |
| **B** | Una caserma (o una sala dei guerrieri) |
| **L** | Una scuderia |
| **K** | Un edificio economico |
| **M** | Il tuo maniero, mastio, castello o palazzo |
| **Z** | Un edificio in fiamme |
| **N** | Un esploratore o una spia |
| **C** | Un carro di rifornimenti |
| **T** | Una stazione commerciale |
| **Y** | Una torre o un forte |
| **U** | Un porto |
| **J** | Un luogo d'interesse (solo mostrato, non selezionato) |

Gli elenchi vengono dai dati di gioco (i loro comandi di ricerca «Hot Key»), quindi una mod può cambiare ciò che sceglie ogni tasto.

## Per attività <!-- #by-activity -->

I tubi dell'[attività dei contadini](../ui/hud/peasant-activity.md) selezionano tutti i contadini che svolgono un certo lavoro: fai clic sull'icona della fattoria e selezioni tutti quelli che lavorano i campi.

> wkbai: nell'originale le unità rispondono a voce quando le selezioni; wkbai non lo fa ancora.
