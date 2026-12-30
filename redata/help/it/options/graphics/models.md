---
title: Modelli
order: 60
translation-of: 76b73a577845
---

# Modelli <!-- #models -->

Come sono illuminati edifici, unità, alberi e oggetti di scena.

![Grafica > Modelli](shot:options-models)

## Riflessi di luce sui modelli <!-- #model-highlights -->

Predefinito: disattivato. Attivato: i modelli sono illuminati punto per punto invece che vertice per vertice come nell'originale, e il sole brilla sulle parti lucide: metallo, pietra bagnata, vetro. I modelli e le texture che hanno mappe di superficie proprie (come le mod HD) mostrano tutti i loro dettagli solo con questa opzione attivata. **Costo:** qualche lettura di texture in più per ogni pixel di modello; basso.

## Riflessi su edifici e unità <!-- #reflections-on-buildings-and-units -->

Con Riflessi di luce sui modelli: che cosa riflettono le superfici lucide.

- **Basso** (predefinito): il cielo e il suolo.
- **Alto (screen space):** anche ciò che si vede sullo schermo intorno a loro.
- **Ultra (+ ray tracing):** screen space come Alto, più ciò che è fuori dallo schermo, tracciando raggi. Richiede una scheda grafica con ray tracing; senza, l'aspetto è quello di Alto.

**Costo:** basso su Basso; Alto e Ultra aggiungono una passata sullo schermo, Ultra anche i raggi.

## Dettaglio delle superfici dei modelli <!-- #model-surface-detail -->

Con Riflessi di luce sui modelli: per le texture senza una mappa di superficie propria, quanto le parti chiare e scure appaiono come piccoli rilievi: da 0 (piatte) a 8, predefinito 2.

## Parallax occlusion mapping (modelli) <!-- #parallax-occlusion-mapping-models -->

Con Riflessi di luce sui modelli: dà alle texture dei modelli HD un vero rilievo, per esempio alle fughe tra i mattoni e alle venature delle assi, con le loro piccole ombre. Servono texture con mappe di altezza, come quelle dei modelli HD ([mappe dei materiali](../../mechanics/mods.md)).

- **Disattivato**.
- **Basso:** meno passi per raggio.
- **Alto** (predefinito): l'aspetto che i modelli avevano prima che esistesse questa impostazione.

**Costo:** basso: circa 0,05 ms su Alto in una vista con diversi edifici HD.

## Profondità della parallasse (modelli) <!-- #parallax-depth-models -->

Con Parallax occlusion mapping (modelli) attivato: quanto è profondo il rilievo, da 0 a 4 volte la profondità reale (predefinito 1, fino a 6 cm; con 4 diventano 24 cm). Allo zoom abituale del gioco la profondità reale sposta la superficie di meno di un pixel, quindi si notano soprattutto le ombre del rilievo; alza il valore per vedere di più. **Costo:** nessuno.

## Luce ambientale sui modelli <!-- #model-ambient-light -->

La luce che raggiunge i modelli da ogni parte, da 0 a 1. Predefinito 0,38, quello dell'originale. Valori più alti schiariscono i lati in ombra.

## Luce del sole sui modelli <!-- #model-sunlight -->

Con quanta forza il sole illumina i modelli, da 0 a 1,5. Predefinito 0,78, quello dell'originale.

> wkbai: l'originale illumina i modelli vertice per vertice, con i due valori Luce ambientale sui modelli e Luce del sole sui modelli. I riflessi di luce, i riflessi dell'ambiente e il dettaglio delle superfici sono aggiunte di wkbai.
