---
title: Anti-aliasing
order: 80
translation-of: 1a9266bccc36
---

# Anti-aliasing <!-- #anti-aliasing -->

Bordi più lisci, disegno a risoluzione ridotta e ingrandimento per guadagnare velocità, nitidezza dell'immagine e delle texture viste di sbieco.

![Grafica > Anti-aliasing](shot:options-quality)

## Anti-aliasing <!-- #anti-aliasing -->

Come vengono smussati i bordi scalettati:

- **Disattivato:** nessuna smussatura; bordi e linee sottili tremolano quando la visuale si muove.
- **FXAA** (predefinito): una passata veloce che ammorbidisce i bordi nell'immagine finita.
- **TAA:** a ogni fotogramma la telecamera si sposta di una frazione di pixel e i fotogrammi vengono fusi; bordi più lisci e senza tremolio, ma un po' più morbidi (Nitidezza compensa).
- **AMD FSR 3.1:** l'anti-aliasing temporale di AMD a piena risoluzione, che segue anche il movimento degli oggetti: i bordi più puliti e meno scie di tutti.

Non è disponibile quando Upscaling è attivato con l'upscaler FSR 3.1 o FSR 4, che smussa i bordi da sé. **Costo:** FXAA e TAA quasi nulla; FSR 3.1 a piena risoluzione circa 0,5 ms.

## Upscaling (AMD FSR) <!-- #upscaling-amd-fsr -->

Disegna la scena 3D a una risoluzione più bassa e la ingrandisce fino alle dimensioni della finestra, così ogni fotogramma richiede meno tempo. L'interfaccia resta nitida, alla risoluzione della finestra.

- **Disattivato** (predefinito): la risoluzione della finestra.
- **Qualità ultra:** 77% della larghezza e dell'altezza.
- **Qualità:** 67%.
- **Bilanciato:** 59%.
- **Prestazioni:** 50%.

**Costo:** al contrario, fa risparmiare tempo. In una misurazione, FSR 3.1 su Qualità ha richiesto 2,2 ms per fotogramma contro i 2,6 ms di TAA a piena risoluzione; su Prestazioni 2,1 ms. Il guadagno è maggiore con una scheda grafica lenta o una finestra grande.

## Upscaler <!-- #upscaler -->

Con Upscaling attivato: quale AMD FSR si occupa dell'ingrandimento.

- **FSR 1:** ingrandisce l'immagine finita, già passata dall'anti-aliasing; veloce, un po' più morbido.
- **FSR 3.1** (predefinito): smussa i bordi e ingrandisce in un colpo solo, sfruttando i fotogrammi precedenti; più nitido e più stabile. Prende il posto dell'impostazione Anti-aliasing.
- **FSR 4.1** (compare con la sua versione, per esempio *FSR 4.1.2*): l'upscaler di AMD che ha imparato dalle immagini; i dettagli più fini e i bordi più stabili, anche in movimento. È nell'elenco solo dopo che hai [aggiunto i file FSR 4 di AMD](#amd-fsr-4) e se la tua scheda grafica può usarlo. Come FSR 3.1, prende il posto dell'impostazione Anti-aliasing.

**Costo** del solo upscaler, misurato su una Radeon RX 6900 XT ingrandendo da 1280 × 720 a 1920 × 1080 (Qualità): FSR 3.1 circa 0,5 ms per fotogramma, FSR 4.1 circa 1,9 ms con Direct3D 12 e circa 5 ms con Vulkan.

## AMD FSR 4 <!-- #amd-fsr-4 -->

FSR 4 funziona solo con i file firmati da AMD, che hanno una licenza diversa da quella di wkbai: per questo wkbai non può includerli. Li aggiungi tu:

1. Scarica l'FSR SDK di AMD, versione 2.4.0 o successiva, dalla [pagina delle versioni](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases).
2. Dalla sua cartella `Kits\FidelityFX\signedbin` copia questi quattro file in `plugins\fsr4` nella cartella di wkbai, accanto a `wkbai_fsr4.dll`:
   - `amd_fidelityfx_loader_dx12.dll` e `amd_fidelityfx_upscaler_dx12.dll` (per Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` e `amd_fidelityfx_upscaler_vk.dll` (per [Vulkan](../system.md#renderer))
3. Avvia wkbai, imposta un livello di **Upscaling** e scegli **FSR 4.1** come **Upscaler**.

**Che cosa serve:**

- **Radeon RX 9000** (RDNA 4): usa il modello completo di AMD.
- **Radeon RX 7000** (RDNA 3): un modello più leggero dello stesso upscaler.
- **Radeon RX 6000** (RDNA 2): lo stesso modello leggero, ma solo con **AMD Software: Adrenalin Edition 26.10.1** (ottobre 2026) o successivo.
- Anche **Vulkan** e i processori Ryzen con grafica Radeon richiedono Adrenalin 26.10.1 o successivo.
- Windows 10 o 11.

Su qualsiasi altra scheda grafica i file di AMD offrono solo FSR 3.1: FSR 4.1 non compare e resta l'FSR 3.1 di wkbai.

**Se FSR 4.1 non compare:** manca un file o non è firmato da AMD, il driver è troppo vecchio oppure la scheda non può usarlo. In tal caso wkbai mantiene FSR 3.1, e se FSR 4 smette di funzionare durante una partita passa da solo a FSR 3.1. Per capire il motivo, avvia `wkbai.exe` da un prompt dei comandi: il testo che compare dice che cosa ha trovato il plugin FSR 4.

## Nitidezza <!-- #sharpening -->

Con Upscaling attivato, oppure con Anti-aliasing su TAA o FSR 3.1: quanto l'immagine viene resa nitida alla fine, da 0 (morbida) a 1 (nitidissima). Predefinito 0,8.

## Filtro anisotropico <!-- #anisotropic-filtering -->

Mantiene nitide le texture del terreno, dell'acqua e dei modelli quando le vedi di sbieco, per esempio sul terreno lontano: **Disattivato**, **2x**, **4x**, **8x** o **16x** (predefinito). Ha effetto dopo il riavvio (o dalla prossima mappa). **Costo:** molto basso sulle schede grafiche di oggi.

> wkbai: l'originale non ha né anti-aliasing né upscaling; sono aggiunte di wkbai. AMD FidelityFX Super Resolution (FSR) è una tecnica di AMD; FSR 1 e 3.1 sono usati secondo la loro licenza open source. Il plugin FSR 4 di wkbai è codice proprio di wkbai sotto licenza MIT; i file FSR 4 di AMD appartengono ad AMD e non fanno parte di wkbai.
