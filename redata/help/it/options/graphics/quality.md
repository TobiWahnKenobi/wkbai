---
title: Qualità
order: 5
translation-of: 0b266d7eb5c8
---

# Qualità <!-- #quality -->

La prima pagina della grafica. Una sola scelta imposta tutta la grafica, dall'aspetto del gioco originale a tutto ciò che wkbai sa disegnare; il test delle prestazioni trova il livello più alto a cui il tuo computer resta fluido.

![Grafica > Qualità](shot:options-preset)

## Qualità grafica <!-- #graphics-quality -->

Sei livelli. Ognuno regola in modo coerente le impostazioni delle altre pagine della grafica (distanza visiva e nebbia, acqua, nuvole, luce, ombre, erba, terreno, effetti e anti-aliasing):

| | Originale | Basso | Medio | Alto | Molto alto | Ultra |
|---|---|---|---|---|---|---|
| [Distanza visiva](view-fog.md#view-distance) | 350 (quella dell'originale) | 500 | 700 | 1000 | 5000 | Mappa intera |
| [Nebbia](view-fog.md) | Quella dell'originale | Da metà | Da metà | Dal 60% | Dal 70% | Nessuna sulla mappa |
| [Foschia del tempo](shadows-light.md#weather-haze-air-fog) | Disattivato | Attivato | Attivato | Attivato | Attivato | Attivato |
| [Banchi di nebbia](shadows-light.md#fog-banks-kinds-of-fog) | Disattivato | Disattivato | Disattivato | Attivato | Attivato | Attivato |
| [Acqua](water.md#water) | Originale | Basso | Medio | Alto | Molto alto | Ultra |
| [Cascate](water.md) | Disattivato | Basso | Medio | Alto | Alto | Ultra |
| [Nuvole](sky-weather.md) | Originale | Ombre in movimento | Volumetriche | Volumetriche | Volumetriche | Volumetriche |
| Qualità / dettaglio delle nuvole | - | - | Basso / Medio | Medio / Alto | Alto / Molto alto | Ultra / Ultra |
| [Nubi su due livelli](sky-weather.md#two-levels-of-cloud) | - | - | Disattivato | Disattivato | Attivo | Attivo |
| Fuoco | Originale | Basso | Basso | Alto | Alto | Alto |
| Effetti del tempo e delle stagioni | Basso | Basso | Medio | Alto | Alto | Ultra |
| Qualità della neve / del ghiaccio | Basso / Basso | Basso / Basso | Medio / Medio | Medio / Medio | Alto / Alto | Ultra / Alto |
| Superfici bagnate dalla pioggia | Disattivato | Disattivato | Basso | Alto | Alto | Alto |
| Illuminazione dei modelli | Per vertice (originale) | Per pixel, luce del cielo | Per pixel, luce del cielo | Per pixel, luce del cielo | Per pixel, luce del cielo | Per pixel, luce del cielo |
| Luce dal cielo / luce indiretta | Disattivato / Disattivato | Disattivato / Disattivato | Attivato / Disattivato | Attivato / Basso | Attivato / Alto | Attivato / Ultra |
| Riflessi su edifici e unità | Basso | Basso | Basso | Alto | Alto | Ultra (ray tracing) |
| Ombre e riflessi sull'acqua in ray tracing | Disattivato | Disattivato | Disattivato | Disattivato | Disattivato | Attivato |
| Dettaglio delle ombre degli edifici | Originale | Originale | Originale | Alto | Molto alto | Molto alto |
| Ombre delle mura, ombre reali dei personaggi | Disattivato | Mura | Entrambe | Entrambe | Entrambe | Entrambe |
| Ombre di contatto | Disattivato | Disattivato | Disattivato | Attivato | Attivato | Attivato |
| Ombre degli alberi al suolo | Disattivato | Attivato | Attivato | Attivato | Attivato | Attivato |
| Erba (densità, distanza) | Disattivato | Disattivato | 1,5, 60 | 3, 80 | 4, 120 | 6, 200 |
| Alberi al vento | Disattivato | Ondeggiano | Ondeggiano, con foglie | Ondeggiano, con foglie | Ondeggiano, con foglie | Ondeggiano, con foglie |
| Tassellazione del terreno | Disattivato | Disattivato | Basso | Medio | Medio | Alto |
| Parallasse (terreno / modelli) | Disattivato / Disattivato | Disattivato / Disattivato | Disattivato / Basso | Disattivato / Alto | Medio / Alto | Alto / Alto |
| [Estendi la mappa](terrain-grass.md) | Disattivato | Disattivato | Disattivato | Vicino | Lontano | Orizzonte, dettaglio Ultra |
| Texture, alberi e ombre degli alberi nelle terre lontane | - | - | - | - | Attivato | Attivato |
| Occlusione ambientale, bloom | Disattivato | Disattivato | Attivato | Attivato | Attivato | Attivato |
| [Anti-aliasing](anti-aliasing.md#anti-aliasing) | Disattivato | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Filtro anisotropico | Disattivato | 4x | 8x | 16x | 16x | 16x |
| Arcobaleni, luce dei fuochi, luce attraverso le foglie | Disattivato | Attivato | Attivato | Attivato | Attivato | Attivato |
| Distanza delle luci notturne | 240 | 240 | 240 | 240 | 300 | 400 |
| [Aspetto HDR](picture.md#hdr-look), Fresnel del terreno | Disattivato | Attivato | Attivato | Attivato | Attivato | Attivato |

La riga Nebbia indica dove comincia la nebbia in lontananza, come quota della distanza a cui finisce. In una partita con [giorno e notte o stagioni](../../ui/frontend/skirmish/weather.md) attivi nella sala, il suo posto lo prende la foschia del tempo, e la nebbia in lontananza è solo una fascia stretta prima della fine della vista.

**Originale** è l'aspetto del gioco originale: la sua distanza visiva e la sua nebbia, la sua acqua, il suo fuoco e le sue ombre delle nuvole, nessun Aspetto HDR, modelli illuminati ai vertici come nell'originale, niente erba e nessun effetto finale sull'immagine.

**Ultra** mostra che cosa sa fare wkbai: quasi ogni impostazione al massimo, l'intera mappa in vista e le terre fino all'orizzonte, senza la nebbia in lontananza. Resta solo la [foschia del tempo](shadows-light.md#weather-haze-air-fog): in una giornata limpida vedi fino all'orizzonte, mentre pioggia, neve e nebbia accorciano la vista. (Per vedere anche attraverso queste, attiva [Senza nebbia](view-fog.md#fog-off).) La prima volta che si carica una mappa, creare le sue terre lontane richiede fino a circa 12 secondi in più; poi vengono lette dal disco. Per le ombre e i riflessi in ray tracing, Ultra richiede una scheda grafica con [ray tracing](index.md#ray-tracing); senza, mantiene le ombre e i riflessi di Molto alto e tutto il resto di Ultra.

Se poi cambi una di queste impostazioni in un'altra pagina, la qualità mostra **Personalizzato**: la tua combinazione. Scegliendo di nuovo un livello le reimposti tutte.

Un livello imposta anche la distanza visiva, la nebbia, la foschia del tempo, Aspetto HDR e Fresnel del terreno, ma puoi cambiarli senza perderlo: la pagina dice allora, per esempio, che giochi su Alto **con la tua distanza visiva e la tua nebbia**. Anche i banchi di nebbia si possono cambiare senza perdere il livello; la pagina non lo segnala.

Un livello non tocca ciò che dipende dai tuoi gusti o dal tuo schermo: i cursori dell'[immagine](picture.md), il campo visivo, l'upscaling, la sfocatura di movimento e il tilt-shift, il V-sync e la modalità schermo.

**Quando ha effetto:** subito, tranne **Dettaglio delle ombre degli edifici** e **Filtro anisotropico**, che hanno effetto dalla prossima mappa, ed **Estendi la mappa**, le cui terre vengono create quando premi OK (ci vogliono alcuni secondi).

**Dopo un aggiornamento** un livello può corrispondere a impostazioni diverse da prima. Le impostazioni salvate su un livello vengono aggiornate all'avvio di wkbai e restano su quel livello; la tua distanza visiva, la tua nebbia e il tuo Aspetto HDR si conservano. La tua combinazione (Personalizzato) non viene mai modificata. Se un aggiornamento rende Ultra più pesante, questa pagina te lo dice una volta: se è troppo lento, Molto alto è la scelta più leggera.

## Al primo avvio <!-- #on-the-first-start -->

La prima volta che wkbai si avvia, con un file delle impostazioni nuovo, sceglie un livello adatto alla tua scheda grafica e lo scrive nel file (`graphicsPresetChosen` annota quale e perché). Non cambia mai le impostazioni che hai già scelto tu. Le regole:

- **Grafica integrata** (nel processore): Basso; quella potente (come Radeon 780M e 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max e Ultra): Medio.
- **Una scheda grafica** in base alla sua memoria: sotto 3 GB Basso, sotto 6 GB Medio, sotto 10 GB Alto, oltre Molto alto. Una scheda senza ray tracing (di una generazione precedente) riceve al massimo Alto.
- **Ultra** solo per la GeForce RTX 5090 (la scheda da desktop; la versione per portatili riceve Molto alto). Ogni altra scheda parte al massimo da Molto alto: Ultra puoi sceglierlo tu.
- Una scheda che wkbai non riconosce: Medio.

Le regole sono una prima stima; il test delle prestazioni qui sotto misura il tuo computer.

## Test delle prestazioni <!-- #benchmark -->

Trova il livello più alto a cui il tuo computer resta fluido. Avvialo dalle Opzioni del menu principale (durante una partita il pulsante non è disponibile): lascia la schermata Opzioni, annullando le modifiche che non hai salvato con OK, e mostra una breve scena, il livello originale *Quattro picchi* in pausa, con la visuale che compie un giro completo.

Prova i livelli uno dopo l'altro a partire da Basso, pochi secondi ciascuno, mentre una finestra mostra a quale è arrivato e a che punto è (**Annulla** lo interrompe). Prima di Molto alto e Ultra l'immagine può restare ferma per diversi secondi, mentre vengono create le terre lontane. Si ferma al primo livello che non raggiunge l'obiettivo: **60 fotogrammi al secondo per il 95% dei fotogrammi**, alla risoluzione della tua finestra e con il V-sync disattivato per la durata del test. Se non ce la fa nemmeno Basso, prova Originale. Poi mostra il tempo per fotogramma di ogni livello e suggerisce il più alto che ha retto:

- **Accetta** imposta la qualità grafica su quel livello e la salva.
- **Annulla** lascia le tue impostazioni esattamente com'erano. Durante il test non viene salvato nulla, quindi restano invariate anche se chiudi wkbai o lasci la scena.

Alla fine la schermata Opzioni si riapre su questa pagina.

Dettaglio delle ombre degli edifici e Filtro anisotropico cambiano solo dalla mappa successiva, perciò il test li misura come li hai impostati tu. Anche l'upscaling resta il tuo: se è attivato, ogni livello viene misurato con l'upscaling e può reggere un livello più alto.

Puoi impostare un obiettivo diverso nel [file delle impostazioni](../config-file.md): `"benchmarkTargetFps": 30` (da 20 a 360) per 30 fotogrammi al secondo, oppure 144 per uno schermo veloce.
