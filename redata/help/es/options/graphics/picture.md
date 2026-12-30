---
title: Imagen
order: 70
translation-of: e0ecfa935d24
---

# Imagen <!-- #picture -->

Los colores de la escena 3D, como en un televisor. No cambian la interfaz (menús, paneles, textos). **Coste:** ninguno, salvo el pequeño del aspecto HDR.

![Gráficos > Imagen](shot:options-picture)

## Exposición <!-- #exposure -->

Cuánta luz recoge la imagen, como en una cámara: de 0,25 a 4; predeterminado, 1. Los valores inferiores a 1 oscurecen la escena y los superiores a 1 la aclaran.

## Brillo <!-- #brightness -->

Sube o baja todos los colores en la misma medida: de -0,5 a 0,5; predeterminado, 0.

## Contraste <!-- #contrast -->

Aleja los colores del gris medio o los acerca a él: de 0,25 a 2; predeterminado, 1.

## Saturación <!-- #saturation -->

La intensidad de los colores: de 0 (blanco y negro) a 2 (el doble de intensos); predeterminado, 1.

## Aspecto HDR <!-- #hdr-look -->

Activado (predeterminado): de día, la imagen gana un poco de contraste (Contraste de cine) y de color (Viveza), y su luminosidad se adapta a lo que miras (Adaptación del ojo). De noche no cambia nada. Desactivado: ninguna de las tres cosas, digan lo que digan sus propios ajustes. **Coste:** muy pequeño.

Activado o no, los colores luminosos conservan su tono al acercarse al blanco en vez de desteñirse, y las zonas más claras pasan al blanco con suavidad.

## Viveza <!-- #vibrance -->

Con el aspecto HDR activado: realza los colores apagados más que los intensos, de 0 a 1; predeterminado, 0,35.

## Contraste de cine <!-- #filmic-contrast -->

Con el aspecto HDR activado: el contraste de la imagen a plena luz del día, de 0 (nada) a 2; predeterminado, 1. Bajo las nubes y con lluvia es menor, y de noche nulo, para que las escenas oscuras no se pierdan en el negro; también se suaviza cuando gran parte de la vista es casi blanca (un cielo nublado, el sol).

## Adaptación del ojo <!-- #eye-adaptation -->

Con el aspecto HDR activado (de entrada está activada): como hace el ojo, la imagen se aclara un poco cuando miras algo oscuro (un bosque) y se oscurece cuando miras algo luminoso, a lo largo de uno o dos segundos y solo de día. Se contiene cuando gran parte de la vista es casi blanca, para que el cielo no se queme.

## Temperatura de color y tinte <!-- #colour-temperature-and-tint -->

El balance de blancos, como en una cámara, sin cambiar la luminosidad de la imagen. **Temperatura de color (fría – cálida):** de -1, más azul, a 1, más cálida (más rojo y amarillo); predeterminado, 0. **Tinte (verde – magenta):** de -1, más verde, a 1, más magenta; predeterminado, 0.

## Sombras, tonos medios y luces altas <!-- #shadows-midtones-and-highlights -->

Cada uno de -1 a 1; predeterminado, 0. **Sombras:** por encima de 0 las partes más oscuras se aclaran, por debajo de 0 se vuelven más profundas. **Tonos medios:** la zona intermedia de la imagen, más clara o más oscura, sin tocar el negro ni el blanco. **Luces altas:** las partes más luminosas, más brillantes o más tenues.

## Viñeteado <!-- #vignette -->

Oscurece las esquinas de la imagen, como a través de un objetivo antiguo: de 0 (nada, el valor predeterminado) a 1.

## Grano de película <!-- #film-grain -->

Un grano fino que se mueve sobre la imagen, sobre todo en los tonos medios, como en el cine: de 0 (nada, el valor predeterminado) a 1.

## Rayos de luz <!-- #light-shafts -->

La intensidad de los rayos de sol entre las sombras de las nubes, con [Nubes](sky-weather.md#clouds) en Rayos de luz o Volumétricas: de 0 (nada) a 4; predeterminado, 1.

## Restablecer la imagen <!-- #reset-picture -->

Devuelve los ajustes de la imagen a sus valores predeterminados: Exposición, Brillo, Contraste, Saturación, Viveza, Contraste de cine, Temperatura de color y Tinte, Sombras, Tonos medios y Luces altas, Viñeteado, Grano de película y Rayos de luz, además del [umbral y la intensidad del resplandor](effects.md#bloom-threshold). Los interruptores (Aspecto HDR, Adaptación del ojo, Salida HDR) se quedan como están; el botón [Predeterminado](../index.md#default) de la página también los restablece. Cancelar lo deshace, como cualquier cambio.

## Salida HDR (HDR10) <!-- #hdr-output-hdr10 -->

Desactivado (predeterminado). Activado: la imagen llega a la pantalla en HDR10, y el sol en el agua, los fuegos y las partes más luminosas del cielo brillan más que el blanco de la interfaz, hasta el pico de la pantalla. Necesita el [motor gráfico Direct3D 12](../system.md#renderer) y una pantalla que Windows use en HDR (configuración de pantalla de Windows: **Usar HDR**); si no, sigue desactivada, y el [archivo de registro](../../troubleshooting.md#the-log) dice por qué. Se aplica tras reiniciar.

## Blanco de papel HDR y pico HDR <!-- #hdr-paper-white-and-hdr-peak -->

Con la salida HDR activada. **Blanco de papel HDR (nits):** la luminosidad del blanco, el de la interfaz y el blanco normal de la escena: de 80 a 500; predeterminado, 200. Súbelo en una habitación muy iluminada. **Pico HDR (nits, 0: el de la pantalla):** la luminosidad máxima que pueden alcanzar las zonas más claras, hasta 4000; 0 (predeterminado) toma el pico que indica la pantalla, o 1000 si no indica ninguno.

> wkbai: el original no tiene controles de imagen; son propios de wkbai. Incluso con el aspecto HDR desactivado, las zonas muy luminosas son más suaves que en el original, que las corta en el blanco.
