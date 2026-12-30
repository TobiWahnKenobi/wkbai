---
title: Terreno ed erba
order: 50
translation-of: 55d007fd5509
---

# Terreno ed erba <!-- #terrain-and-grass -->

Il terreno: la sua forma e la sua lucentezza, le terre disegnate oltre il bordo della mappa, l'erba che vi cresce e il modo in cui alberi ed erba si muovono al vento.

![Grafica > Terreno ed erba](shot:options-terrain)

## Fresnel del terreno (riflesso del cielo) <!-- #ground-fresnel-sky-sheen -->

Quanto il terreno riflette il cielo quando lo guardi di sbieco, come fa il suolo vero: da 0 (disattivato) a 1, predefinito 0,35. **Costo:** circa 0,1 ms quando si vede molto terreno lontano.

## Tassellazione del terreno <!-- #terrain-tessellation -->

Vicino alla telecamera il terreno viene diviso in pezzi più fini, arrotondati tra i punti di altezza della mappa, così le colline sono tonde invece che sfaccettate. Edifici e unità poggiano sul terreno arrotondato; le altezze usate dal gioco non cambiano. Sulle mappe di wkbai, le scarpate che attraversano la griglia in diagonale restano pareti dritte invece di essere arrotondate a gradini ([scarpate in diagonale](../../ui/editor/map-format.md#cliffs-across-the-diagonal)).

- **Disattivato:** il terreno dell'originale.
- **Basso:** fino a 4 pezzi per lato di casella.
- **Medio** (predefinito): fino a 8.
- **Alto:** fino a 16.

Richiede una scheda grafica capace di tassellare. **Costo:** basso su Medio, maggiore su Alto con la visuale bassa.

## Parallax occlusion mapping (terreno) <!-- #parallax-occlusion-mapping-terrain -->

Dà alle texture del terreno un vero rilievo: sassi, solchi e zolle sporgono, nascondono ciò che hanno dietro e proiettano le loro piccole ombre. Servono texture del terreno con mappe di altezza, da una mod o da un pacchetto di texture ([mappe dei materiali](../../mechanics/mods.md#material-maps-for-the-ground)); quelle del gioco non ne hanno, quindi senza un pacchetto del genere questa impostazione non cambia nulla.

- **Disattivato** (predefinito).
- **Basso**, **Medio**, **Alto:** più passi lungo ogni raggio di vista e di sole, quindi un rilievo più fine e dai bordi più puliti.

Il terreno così lontano che il suo rilievo sarebbe profondo meno di un terzo di pixel viene disegnato senza. **Costo:** fino a circa 0,5 ms su Alto con il terreno vicino che riempie lo schermo, circa 0,2 ms nelle viste abituali (Radeon RX 6900 XT, 1920 x 1080).

## Profondità della parallasse (terreno) <!-- #parallax-depth-terrain -->

Con Parallax occlusion mapping (terreno) attivato: quanto è profondo il rilievo del terreno, da 0 a 4 volte la profondità reale (predefinito 1, fino a 12 cm; con 4 diventano 48 cm). Allo zoom abituale del gioco la profondità reale si nota poco: alza il valore per vedere meglio il rilievo. **Costo:** nessuno.

## Estendi la mappa <!-- #extend-map -->

Il territorio continua oltre il bordo della mappa, con colline, coste e mari creati in armonia con essa, così il mondo non finisce al confine. È solo disegnato: le unità non possono andarci e il gioco in sé non cambia. Una mappa che porta con sé le proprie terre lontane (per esempio quella di un luogo reale) mostra quelle ([terre lontane allegate](../../ui/editor/map-format.md#stored-far-land)); una mappa può anche suggerire che cosa c'è oltre ogni lato, come un mare, delle montagne o il corso dei suoi fiumi ([indicazioni per le terre lontane](../../ui/editor/map-format.md#hints-for-the-far-land)). Le terre lontane prendono l'aspetto della mappa: il suo terreno e la sua erba proseguono oltre il bordo, gli alberi sono delle stesse specie, intorno a una mappa desertica (con più del 30% di sabbia) si stende altra sabbia con pochi alberi, le montagne sono bianche sopra il limite delle nevi della mappa e il sole luccica sul mare come sull'acqua della mappa.

- **Disattivato** (predefinito).
- **Vicino:** una fascia di terra intorno alla mappa, larga 64 caselle.
- **Lontano:** terre meno dettagliate più in là, fino a circa 3,6 km oltre la mappa.
- **Orizzonte:** fino a circa 30 km, fin dove arriva lo sguardo.

Per vedere Lontano e Orizzonte ti serve una [distanza visiva](view-fog.md#view-distance) lunga; le qualità Molto alto e Ultra ne impostano una.

Una modifica viene applicata quando premi OK (e quando si carica una mappa), perché creare le terre lontane richiede alcuni secondi. Nell'editor di mappe non si vedono. **Costo:** quasi nulla per fotogramma (0,1–0,2 ms); per il tempo di creazione vedi Dettaglio dell'estensione.

## Dettaglio dell'estensione <!-- #extend-map-detail -->

Con Estendi la mappa su Lontano o Orizzonte: quanto sono fini le terre lontane: **Basso**, **Medio** (predefinito), **Alto** o **Ultra**. Ogni livello è due volte più fine del precedente. **Costo:** il tempo per crearle quando si carica una mappa: pochi secondi su Medio e Alto, fino a circa 12 secondi su Ultra. Se le conservi sul disco (più sotto), la volta dopo risparmi questo tempo.

## Texture delle terre lontane <!-- #far-land-textures -->

Con Estendi la mappa su Lontano o Orizzonte; attivato con le qualità Molto alto e Ultra, disattivato con quelle inferiori. Le terre lontane mostrano le immagini del terreno della mappa (erba, foresta, sabbia, roccia e neve) sopra i loro colori: a grandezza di casella vicino alla mappa, poi sempre più grandi verso l'orizzonte, finché restano solo i colori. Disattivato: si vedono solo i colori. **Costo:** qualche lettura di texture per ogni pixel di terre lontane.

## Alberi nelle terre lontane <!-- #far-land-trees -->

Con Estendi la mappa su Lontano o Orizzonte; attivato con le qualità Molto alto e Ultra, disattivato con quelle inferiori. I boschi e i boschetti delle terre lontane ricevono alberi, fino a circa 4 km oltre la mappa: immagini delle specie presenti sulla mappa, nelle stesse proporzioni, viste dal lato da cui guardi e illuminate come le terre lontane intorno (sole, ombre delle colline, cielo, neve e foschia). Oltre circa 1,2 km si diradano, e quelli che restano sono un po' più grandi. Di per sé non proiettano ombre; vedi Ombre degli alberi nelle terre lontane. **Costo:** circa 0,5 ms per fotogramma su una mappa grande con circa 20.000 alberi lontani, e meno di un secondo una volta sola, quando vengono create le terre lontane.

## Ombre degli alberi nelle terre lontane <!-- #far-land-tree-shadows -->

Con Alberi nelle terre lontane; attivato con Molto alto e Ultra, disattivato con le qualità inferiori. Un'ombra morbida sotto ogni albero lontano: una macchia scura al piede con qualsiasi luce e l'ombra della chioma dalla parte opposta al sole, più lunga quando il sole è basso, che svanisce di notte, sotto le nuvole e nella foschia. **Costo:** troppo basso per essere misurato.

## Ombre nelle terre lontane <!-- #far-land-shadows -->

Con Estendi la mappa su Lontano o Orizzonte; attivato in modo predefinito. Con il sole basso, le colline delle terre lontane si fanno ombra a vicenda. La creazione richiede un po' più di tempo.

## Conserva le terre lontane sul disco <!-- #keep-the-far-land-on-disk -->

Con Estendi la mappa su Lontano o Orizzonte; attivato in modo predefinito. Le terre lontane, una volta create, vengono conservate nella tua cartella utente e create di nuovo solo quando cambia la mappa o un'impostazione che le modifica. La partita successiva sulla stessa mappa comincia prima.

## Spazio per le terre lontane (MB) <!-- #far-land-cache-size-mb -->

Con Conserva le terre lontane sul disco: lo spazio massimo che possono occupare, da 256 a 32.768 MB, a passi di 256; predefinito 4.096. Quando è pieno, si eliminano per prime le terre lontane che non usi da più tempo.

## Alberi al vento <!-- #trees-in-the-wind -->

Come si muovono alberi e cespugli con il [vento](../../ui/frontend/skirmish/wind.md) della partita. Il tronco resta ben piantato, mentre la chioma e i rami si piegano sottovento, di più con un vento più forte e con le raffiche. Gli alberi ondeggiano in qualche decina di gruppi, così i vicini non si muovono all'unisono. Le ombre si piegano con loro, anche quelle [in ray tracing](shadows-light.md#ray-traced-shadows).

- **Disattivato:** gli alberi stanno fermi.
- **Ondeggiano:** gli alberi si piegano e ondeggiano.
- **Ondeggiano, con foglie** (predefinito): si agitano anche i rametti e le foglie.

Con Vento disattivato nella sala, alberi ed erba si muovono comunque come in una brezza lieve e costante. **Costo:** praticamente nullo (al massimo circa 0,04 ms con centinaia di alberi in vista).

Le grandi foreste vengono disegnate direttamente dalla scheda grafica: gli alberi immobili restano nella sua memoria, ed è lei a scegliere e disegnare quelli in vista, con le loro ombre. Una mappa con 30.000 alberi viene disegnata diverse volte più in fretta di prima. Un albero che viene abbattuto, è selezionato o si trova sotto il mouse viene disegnato nel vecchio modo finché dura. Se sulla tua scheda grafica le foreste hanno un aspetto sbagliato, [`forest`](../config-file.md#forest) disattiva questa funzione.

## Luce attraverso foglie e pelle <!-- #light-through-leaves-and-skin -->

Attivato (predefinito): il sole traspare attraverso le foglie, così una chioma illuminata da dietro brilla di giallo-verde, soprattutto quando guardi verso il sole attraverso di essa. Sulla pelle la luce avvolge le forme in modo morbido e caldo. **Costo:** molto basso.

## Erba <!-- #grass -->

Attivato (predefinito): sul terreno verde vicino alla telecamera crescono fili d'erba. Prendono il colore e la luce del suolo su cui crescono, così un prato e il terreno tra i fili e al di là di essi sembrano un'unica superficie. Vicino alla telecamera ogni filo ha una sfumatura propria, un po' più chiara o più scura, più gialla o più azzurra, a chiazze larghe qualche metro; tra circa 15 m e 70 m di distanza questa sfuma nel colore del suolo. Una chiazza di terra, roccia o sabbia tra caselle erbose non ha fili d'erba.

## Erba al vento <!-- #grass-in-the-wind -->

Con Erba: come si muovono i fili con il [vento](../../ui/frontend/skirmish/wind.md) della partita.

- **Disattivato:** i fili stanno fermi.
- **Onde:** i fili si piegano sottovento, con onde di raffiche che corrono sull'erba.
- **Campo** (predefinito): il vento vicino al suolo. È più calmo al riparo di colline, boschi, edifici e mura, e più forte sulle creste. Le raffiche passano a chiazze, la direzione del vento fa piccoli vortici e le punte tremolano.

**Costo:** Onde quasi nulla; Campo circa 0,14 ms in più.

## Densità dell'erba <!-- #grass-density -->

Con Erba: quanti fili crescono su ogni unità quadrata di terreno, da 0 a 24, predefinito 3. **Costo:** basso; più fili significa più da disegnare con la visuale bassa.

## Altezza dell'erba <!-- #grass-height -->

Con Erba: quanto sono alti i fili, da 0,2 a 3 volte l'altezza abituale, predefinito 1.

## Distanza dell'erba <!-- #grass-distance -->

Con Erba: fino a che distanza dalla telecamera viene disegnata l'erba, da 10 a 250 unità, predefinito 80. **Costo:** più lontano arriva, più fili ci sono da disegnare.

## Bump mapping del terreno <!-- #terrain-bump-mapping -->

Attivato (predefinito): la texture del terreno mostra piccoli rilievi alla luce, come nell'originale.

> wkbai: di tutta questa pagina, il terreno dell'originale ha solo il bump mapping. L'originale non ha il vento.
