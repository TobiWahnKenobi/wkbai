---
title: Grafica
order: 10
translation-of: 878012fd0942
---

# Grafica <!-- #graphics -->

La scheda Grafica ha dieci pagine. Insieme decidono fin dove vedi, che aspetto hanno il cielo, la luce, l'acqua e il terreno, e come viene rifinita l'immagine. La prima, Qualità, imposta quasi tutte le altre in una volta sola.

| Pagina | Che cosa imposta |
|---|---|
| [Qualità](quality.md) | La qualità grafica nel suo insieme (Originale, Basso, Medio, Alto, Molto alto, Ultra) e il test delle prestazioni che trova il livello più alto a cui il tuo computer resta fluido |
| [Vista e nebbia](view-fog.md) | Fin dove vedi, la nebbia in lontananza, la nebbia ai bordi della mappa, il campo visivo |
| [Cielo e tempo](sky-weather.md) | Il cielo, le nuvole, quanta pioggia e neve viene disegnata, neve e ghiaccio, arcobaleni |
| [Ombre e luce](shadows-light.md) | Le ombre di edifici e unità, le ombre in ray tracing, la luce dei fuochi e del cielo, la luce indiretta, l'occlusione ambientale |
| [Acqua](water.md) | L'aspetto dell'acqua, i fiumi che scorrono, le cascate, i riflessi |
| [Terreno ed erba](terrain-grass.md) | La forma e la lucentezza del terreno, le terre oltre il bordo della mappa, l'erba |
| [Modelli](models.md) | Come sono illuminati edifici e unità |
| [Immagine](picture.md) | Esposizione, luminosità, contrasto, saturazione |
| [Anti-aliasing](anti-aliasing.md) | Bordi lisci, upscaling, nitidezza, filtro delle texture |
| [Effetti](effects.md) | Bloom, sfocatura di movimento, tilt-shift |

## Il renderer migliorato <!-- #the-enhanced-renderer -->

La maggior parte degli effetti propri di wkbai (nuvole volumetriche, nuova acqua, erba, tassellazione, luce del cielo e dei fuochi, ray tracing, post-elaborazione) richiede il renderer migliorato, attivato in modo predefinito (`enhancedGraphics` nel [file delle impostazioni](../config-file.md#enhancedgraphics)). Senza, il gioco viene disegnato come nell'originale e quelle impostazioni non hanno effetto.

## Che cosa pesa di più <!-- #what-costs-the-most -->

I tempi per fotogramma qui sotto sono stati misurati a 1920 x 1080 su una Radeon RX 6900 XT; una scheda grafica più lenta impiega di più, ma nelle stesse proporzioni.

- **Qualità delle nuvole** su Alto o Ultra: con molte nuvole in vista, il cielo e le sue nuvole richiedono circa 3 ms per fotogramma su Alto e 4 ms su Ultra, contro 1 ms su Basso (misurati a 1280 x 720; un'immagine più grande costa di più). È una delle voci che pesano di più.
- **Acqua** e **Cascate:** circa 0,6 ms per fotogramma su Alto e 0,9 ms su Ultra in più rispetto a Originale, in una vista con un grande fiume e una cascata.
- **Anti-aliasing** con AMD FSR 3.1 a piena risoluzione: circa 0,5 ms; con l'upscaling di FSR 3.1, invece, il fotogramma diventa più veloce.
- **Riflessi in ray tracing:** circa 0,3–0,4 ms. Le ombre in ray tracing costano circa 5–6 ms in più della mappa delle ombre che sostituiscono, ma danno meno lavoro al processore ([Ombre in ray tracing](shadows-light.md#ray-traced-shadows)).
- **Luce indiretta** (GI dinamica) su Basso o Alto: da 0,1 a 0,3 ms.
- **Estendi la mappa:** quasi nulla per fotogramma, ma la creazione delle terre lontane richiede alcuni secondi al caricamento di una mappa: pochi secondi su Medio e Alto, fino a circa 12 secondi su Ultra (meno, una volta conservate sul disco).
- Quasi tutte le altre impostazioni (erba, nebbia, arcobaleni, regolazioni dell'immagine, illuminazione dei modelli) costano troppo poco per essere misurate.

## Su un computer più lento <!-- #on-a-slower-computer -->

Il modo più rapido: scegli una [qualità grafica](quality.md#graphics-quality) più bassa, oppure lascia scegliere il [test delle prestazioni](quality.md#benchmark). Se vuoi mantenere la tua combinazione, abbassa prima queste voci, in quest'ordine:

1. **Upscaling** su Qualità o Bilanciato ([Anti-aliasing](anti-aliasing.md#upscaling-amd-fsr)): il guadagno più grande con la perdita più piccola.
2. **Qualità delle nuvole** su Basso, oppure **Nuvole** su Raggi di luce ([Cielo e tempo](sky-weather.md)).
3. **Acqua** su Medio o Basso ([Acqua](water.md#water)).
4. **Luce indiretta** disattivata, **Effetti del tempo e delle stagioni** su Basso.
5. **Distanza dell'erba** e **Densità dell'erba** più basse ([Terreno ed erba](terrain-grass.md)).

Se sei partito da Molto alto o Ultra, prova anche a ridurre la [distanza visiva](view-fog.md#view-distance) e a mettere [Estendi la mappa](terrain-grass.md#extend-map) su Vicino o Disattivato: quei due livelli mostrano le terre ben oltre la mappa.

## Ray tracing <!-- #ray-tracing -->

**Ombre in ray tracing**, **Riflessi sull'acqua in ray tracing** e il livello Ultra di **Riflessi su edifici e unità** richiedono una scheda grafica capace di tracciare raggi dai suoi shader (ray tracing 1.1 di DirectX 12, o l'equivalente in Vulkan). Senza, tornano al metodo normale e non costano nulla.
