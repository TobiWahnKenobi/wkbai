---
title: Suavizado de bordes
order: 80
translation-of: 1a9266bccc36
---

# Suavizado de bordes <!-- #anti-aliasing -->

Bordes suaves, dibujo a menor resolución ampliado después para ganar velocidad, nitidez, y la claridad de las texturas que se ven en ángulo rasante.

![Gráficos > Suavizado de bordes](shot:options-quality)

## Suavizado de bordes <!-- #anti-aliasing -->

Cómo se suavizan los bordes dentados:

- **Desactivado:** sin suavizado; los bordes y las líneas finas parpadean al mover la cámara.
- **FXAA** (predeterminado): una pasada rápida que ablanda los bordes de la imagen terminada.
- **TAA:** la cámara se desplaza una fracción de píxel en cada fotograma y los fotogramas se mezclan; bordes más suaves y sin parpadeo, con una imagen algo más blanda (la opción Nitidez lo compensa).
- **AMD FSR 3.1:** el suavizado temporal de AMD a resolución completa, que además sigue el movimiento de las cosas: los bordes más limpios y las estelas más leves.

Aparece en gris mientras el escalado está activado con el escalador FSR 3.1 o FSR 4, que ya suaviza los bordes por su cuenta. **Coste:** FXAA y TAA, casi nada; FSR 3.1 a resolución completa, unos 0,5 ms.

## Escalado (AMD FSR) <!-- #upscaling-amd-fsr -->

Dibuja la escena 3D a menor resolución y la amplía hasta el tamaño de la ventana, con lo que cada fotograma tarda menos. La interfaz conserva su nitidez, a la resolución propia de la ventana.

- **Desactivado** (predeterminado): la resolución de la ventana.
- **Calidad ultra:** 77 % del ancho y del alto.
- **Calidad:** 67 %.
- **Equilibrado:** 59 %.
- **Rendimiento:** 50 %.

**Coste:** al contrario, ahorra tiempo. En una medición, FSR 3.1 en Calidad tardó 2,2 ms por fotograma, frente a los 2,6 ms de TAA a resolución completa; en Rendimiento, 2,1 ms. Donde más se gana es con una tarjeta gráfica lenta o una ventana grande.

## Escalador <!-- #upscaler -->

Con el escalado activado: qué versión de AMD FSR amplía la imagen.

- **FSR 1:** amplía la imagen ya terminada y suavizada; rápido, algo más blando.
- **FSR 3.1** (predeterminado): suaviza los bordes y amplía a la vez, con ayuda de los fotogramas anteriores; más nítido y más estable. Sustituye al ajuste Suavizado de bordes.
- **FSR 4.1** (aparece con su versión, por ejemplo *FSR 4.1.2*): el escalador de AMD que ha aprendido a partir de imágenes; el detalle más fino y los bordes más estables, también en movimiento. Solo está en la lista cuando has [añadido los archivos de FSR 4 de AMD](#amd-fsr-4) y tu tarjeta gráfica puede ejecutarlo. Como FSR 3.1, sustituye al ajuste Suavizado de bordes.

**Coste** del escalador en sí, medido en una Radeon RX 6900 XT al pasar de 1280 × 720 a 1920 × 1080 (Calidad): FSR 3.1, unos 0,5 ms por fotograma; FSR 4.1, unos 1,9 ms con Direct3D 12 y unos 5 ms con Vulkan.

## AMD FSR 4 <!-- #amd-fsr-4 -->

FSR 4 solo funciona con los archivos firmados de la propia AMD, que los distribuye con una licencia distinta de la de wkbai, así que wkbai no puede incluirlos. Los añades tú:

1. Descarga el FSR SDK de AMD, versión 2.4.0 o posterior, de [su página de versiones](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases).
2. De su carpeta `Kits\FidelityFX\signedbin`, copia estos cuatro archivos en `plugins\fsr4`, dentro de la carpeta de wkbai, junto a `wkbai_fsr4.dll`:
   - `amd_fidelityfx_loader_dx12.dll` y `amd_fidelityfx_upscaler_dx12.dll` (para Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` y `amd_fidelityfx_upscaler_vk.dll` (para [Vulkan](../system.md#renderer))
3. Inicia wkbai, elige un nivel de **Escalado** y pon **FSR 4.1** como **Escalador**.

**Qué necesita:**

- **Radeon RX 9000** (RDNA 4): usa el modelo completo de AMD.
- **Radeon RX 7000** (RDNA 3): un modelo más ligero del mismo escalador.
- **Radeon RX 6000** (RDNA 2): el mismo modelo ligero, pero solo con **AMD Software: Adrenalin Edition 26.10.1** (octubre de 2026) o posterior.
- **Vulkan** y los procesadores Ryzen con gráficos Radeon también necesitan Adrenalin 26.10.1 o posterior.
- Windows 10 u 11.

En cualquier otra tarjeta gráfica, los archivos de AMD solo ofrecen FSR 3.1, así que FSR 4.1 no aparece y se mantiene el FSR 3.1 propio de wkbai.

**Si FSR 4.1 no aparece:** falta un archivo o no está firmado por AMD, el controlador es demasiado antiguo o la tarjeta no puede ejecutarlo. En ese caso wkbai sigue con FSR 3.1, y si FSR 4 deja de funcionar durante una partida, pasa por sí solo a FSR 3.1. Para saber el motivo, inicia `wkbai.exe` desde el símbolo del sistema: allí se lee lo que ha encontrado el complemento de FSR 4.

## Nitidez <!-- #sharpening -->

Con el escalado activado, o con Suavizado de bordes en TAA o FSR 3.1: cuánta nitidez se da después a la imagen, de 0 (blanda) a 1 (la máxima). Predeterminado: 0,8.

## Filtrado anisotrópico <!-- #anisotropic-filtering -->

Mantiene nítidas las texturas del suelo, del agua y de los modelos cuando las ves en ángulo rasante, como en el terreno lejano: **Desactivado**, **2x**, **4x**, **8x** o **16x** (predeterminado). Se aplica tras reiniciar (o con el próximo mapa). **Coste:** muy pequeño en las tarjetas gráficas actuales.

> wkbai: el original no tiene suavizado de bordes ni escalado; son propios de wkbai. AMD FidelityFX Super Resolution (FSR) es una técnica de AMD; FSR 1 y 3.1 se usan con su licencia de código abierto. El complemento de FSR 4 de wkbai es código propio de wkbai con licencia MIT; los archivos de FSR 4 de AMD son de AMD y no forman parte de wkbai.
