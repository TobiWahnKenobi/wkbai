---
title: Immagine
order: 70
translation-of: e0ecfa935d24
---

# Immagine <!-- #picture -->

I colori della scena 3D, come su un televisore. L'interfaccia (menu, pannelli, testi) non cambia. **Costo:** nessuno, a parte quello minimo di Aspetto HDR.

![Grafica > Immagine](shot:options-picture)

## Esposizione <!-- #exposure -->

Quanta luce raccoglie l'immagine, come con una macchina fotografica: da 0,25 a 4, predefinito 1. I valori sotto 1 scuriscono la scena, quelli sopra 1 la schiariscono.

## Luminosità <!-- #brightness -->

Alza o abbassa tutti i colori della stessa quantità: da -0,5 a 0,5, predefinito 0.

## Contrasto <!-- #contrast -->

Allontana i colori dal grigio medio o li avvicina a esso: da 0,25 a 2, predefinito 1.

## Saturazione <!-- #saturation -->

Quanto sono intensi i colori: da 0 (bianco e nero) a 2 (il doppio), predefinito 1.

## Aspetto HDR <!-- #hdr-look -->

Attivato (predefinito): di giorno l'immagine riceve un po' più di contrasto (Contrasto cinematografico) e di colore (Vividezza), e la sua luminosità segue ciò che guardi (Adattamento dell'occhio). Di notte non cambia nulla. Disattivato: nessuno dei tre, qualunque sia la loro impostazione. **Costo:** molto basso.

In entrambi i casi i colori luminosi conservano la loro tinta anche vicino al bianco, invece di slavarsi, e le alte luci sfumano dolcemente nel bianco.

## Vividezza <!-- #vibrance -->

Con Aspetto HDR attivato: rinforza i colori deboli più di quelli forti, da 0 a 1, predefinito 0,35.

## Contrasto cinematografico <!-- #filmic-contrast -->

Con Aspetto HDR attivato: il contrasto dell'immagine in piena luce del giorno, da 0 (nessuno) a 2, predefinito 1. Con le nuvole e sotto la pioggia è minore, di notte è assente, così le scene buie non affogano nel nero; si attenua anche quando gran parte della vista è quasi bianca (un cielo nuvoloso, il sole).

## Adattamento dell'occhio <!-- #eye-adaptation -->

Con Aspetto HDR attivato (all'inizio è attivato): come fa l'occhio, l'immagine si schiarisce un poco quando guardi qualcosa di scuro (una foresta) e si scurisce quando guardi qualcosa di luminoso, nel giro di un secondo o due, solo di giorno. Si trattiene quando gran parte della vista è quasi bianca, così il cielo non si brucia.

## Temperatura del colore e tinta <!-- #colour-temperature-and-tint -->

Il bilanciamento del bianco, come su una macchina fotografica, a parità di luminosità dell'immagine. **Temperatura del colore (fredda – calda):** da -1, più blu, a 1, più calda (più rosso e giallo), predefinito 0. **Tinta (verde – magenta):** da -1, più verde, a 1, più magenta, predefinito 0.

## Ombre, mezzitoni e luci <!-- #shadows-midtones-and-highlights -->

Ciascuno da -1 a 1, predefinito 0. **Ombre:** sopra 0 le parti più scure si schiariscono, sotto 0 si fanno più profonde. **Mezzitoni:** i toni medi dell'immagine più chiari o più scuri, con il nero e il bianco invariati. **Luci:** le parti più luminose più o meno brillanti.

## Vignettatura <!-- #vignette -->

Gli angoli dell'immagine più scuri, come attraverso un vecchio obiettivo: da 0 (nessuna, predefinito) a 1.

## Grana della pellicola <!-- #film-grain -->

Una grana fine che si muove sull'immagine, soprattutto nei toni medi, come al cinema: da 0 (nessuna, predefinito) a 1.

## Raggi di luce <!-- #light-shafts -->

Quanto sono luminosi i raggi di sole tra le ombre delle nuvole, con [Nuvole](sky-weather.md#clouds) su Raggi di luce o Volumetriche: da 0 (nessuno) a 4, predefinito 1.

## Ripristina l'immagine <!-- #reset-picture -->

Riporta ai valori predefiniti le regolazioni dell'immagine: Esposizione, Luminosità, Contrasto, Saturazione, Vividezza, Contrasto cinematografico, Temperatura del colore e Tinta, Ombre, Mezzitoni e Luci, Vignettatura, Grana della pellicola e Raggi di luce, oltre a [Soglia e Intensità del bloom](effects.md#bloom-threshold). Gli interruttori (Aspetto HDR, Adattamento dell'occhio, Uscita HDR) restano come sono; il pulsante [Predefinito](../index.md#default) della pagina ripristina anche quelli. Come per ogni modifica, Annulla riporta tutto com'era.

## Uscita HDR (HDR10) <!-- #hdr-output-hdr10 -->

Predefinito: disattivato. Attivato: l'immagine arriva allo schermo in HDR10, e il sole sull'acqua, i fuochi e le parti più luminose del cielo brillano più del bianco dell'interfaccia, fino al picco dello schermo. Servono il [renderer Direct3D 12](../system.md#renderer) e uno schermo che Windows usa in HDR (impostazioni dello schermo di Windows: **Usa HDR**); altrimenti resta disattivato e il [file di log](../../troubleshooting.md#the-log) spiega perché. Ha effetto dopo il riavvio.

## Bianco carta HDR e Picco HDR <!-- #hdr-paper-white-and-hdr-peak -->

Con Uscita HDR attivato. **Bianco carta HDR (nit):** quanto è luminoso il bianco, cioè quello dell'interfaccia e il bianco normale della scena: da 80 a 500, predefinito 200. Alzalo in una stanza luminosa. **Picco HDR (nit, 0: quello dello schermo):** la luminosità massima delle alte luci, fino a 4000; 0 (predefinito) usa il picco dichiarato dallo schermo, 1000 se non ne dichiara nessuno.

> wkbai: l'originale non ha regolazioni dell'immagine; queste sono aggiunte di wkbai. Anche con Aspetto HDR disattivato, i punti molto luminosi sono più morbidi che nell'originale, che li taglia di netto al bianco.
