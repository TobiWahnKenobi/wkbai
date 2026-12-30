---
title: Opzioni
order: 30
translation-of: 67ac7608e9a7
---

# Opzioni <!-- #options -->

Le impostazioni di wkbai: grafica, comandi e tasti, interfaccia, audio, schermo, gioco online e controllo da agente. Ogni impostazione ha una voce propria in queste pagine: che cosa fa, l'intervallo, il valore predefinito e, per la grafica, quanto pesa.

![La schermata Opzioni, Grafica > Vista e nebbia](shot:options-view)

> wkbai: le altre finestre di wkbai (Statistiche, Cronologia, i pannelli dell'editor di mappe, il pannello dell'ambiente e le finestre per sviluppatori) sono disegnate nei colori di Warrior Kings: finestre marrone scuro, barre del titolo, schede e pulsanti color bronzo, segni di spunta e cursori dorati, testo color pergamena.

## Aprire le opzioni <!-- #opening-the-options -->

- **Dal menu principale:** Opzioni.
- **Durante una partita:** Esc, poi Opzioni, oppure **F10** in qualsiasi momento (il tasto [`openOptions`](help:key/openOptions) si può cambiare). La partita resta aperta dietro, e quasi tutte le modifiche si vedono subito.

## Le schede <!-- #the-tabs -->

La fila di schede in alto contiene i gruppi; Grafica, Comandi e Audio hanno una seconda fila con le loro pagine.

| Scheda | Pagine |
|---|---|
| **Grafica** | [Qualità](graphics/quality.md), [Vista e nebbia](graphics/view-fog.md), [Cielo e tempo](graphics/sky-weather.md), [Ombre e luce](graphics/shadows-light.md), [Acqua](graphics/water.md), [Terreno ed erba](graphics/terrain-grass.md), [Modelli](graphics/models.md), [Immagine](graphics/picture.md), [Anti-aliasing](graphics/anti-aliasing.md), [Effetti](graphics/effects.md) |
| **Comandi** | [Tastiera](controls/keyboard.md), [Mouse](controls/mouse.md), [Visuale](controls/camera.md) |
| **Interfaccia** | [Interfaccia](interface.md) |
| **Audio** | [Generale](sound.md), [Ambiente](ambience.md) |
| **Sistema** | [Sistema](system.md) |
| **Online** | [Online](online.md) |
| **Controllo da agente** | [Controllo da agente](agent-control.md) |

Ogni gruppo ricorda la pagina che avevi aperto. Alcune impostazioni non compaiono affatto nei menu; sono elencate in [Impostazioni senza menu](config-file.md).

## I tipi di impostazione <!-- #the-kinds-of-setting -->

- **Attivato / Disattivato:** un pulsante che accende e spegne l'impostazione.
- **Scelta:** un pulsante che mostra la scelta attuale; ogni clic passa alla successiva, e dopo l'ultima ricomincia dalla prima.
- **Cursore:** trascina la manopola; il valore è scritto accanto.
- **Testo:** un campo in cui scrivere; quando è vuoto mostra un suggerimento in grigio e vale il valore predefinito.
- **In grigio:** un'impostazione che non ha effetto con le altre come sono ora (la sua voce dice che cosa richiede).
- **(dopo il riavvio):** l'impostazione viene salvata con OK, ma ha effetto al prossimo avvio di wkbai.
- **Pagine lunghe:** una barra di scorrimento lungo il bordo destro della pagina: trascinala, fai clic sulla guida per saltare in quel punto o usa la rotella del mouse.

## OK e Annulla <!-- #ok-and-cancel -->

- **OK** salva ogni modifica nel file delle impostazioni `wkconfig.json` e applica quelle che lo richiedono, come i volumi dell'audio, Estendi la mappa e le impostazioni online.
- **Annulla** (o Esc) riporta ogni impostazione a com'era quando hai aperto le Opzioni, tasti compresi.

## Predefinito <!-- #default -->

In ogni pagina della Grafica tranne Qualità, il pulsante **Predefinito** in basso a sinistra riporta le impostazioni di quella pagina ai valori predefiniti di wkbai. Non sono quelli della tua [qualità grafica](graphics/quality.md): per riavere questi ultimi, scegli di nuovo la qualità. Le altre pagine restano come sono. OK conferma la modifica; Annulla la toglie insieme al resto.

## Da dove cominciare con la grafica <!-- #where-to-start-with-graphics -->

Vedi [Grafica](graphics/index.md) per sapere che cosa fa ogni pagina, quali impostazioni pesano di più e che cosa ridurre su un computer più lento.

> wkbai: le Opzioni dell'originale hanno poche impostazioni su poche pagine. Quelle di wkbai sono sue, molte volte più numerose, disegnate con i cursori e i pulsanti dell'originale. Ci sono anche gli interruttori dell'originale che contano ancora (Aggancio della visuale, Un solo clic seleziona tutte le unità, Audio 3D).
