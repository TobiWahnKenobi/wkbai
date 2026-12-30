---
title: Editor de generales IA
order: 100
parent: ui/frontend/editors
translation-of: f876286db083
---

# Editor de generales IA <!-- #ai-general-editor -->

Crea tus propios generales IA. Un general que guardes aquí se suma a los del juego en la lista de la sala de escaramuza (en su nivel) y puede tocarte como rival en la campaña. La IA Kingmaker lee sus catorce valores de personalidad para decidir cómo construye, lucha y trata con los demás jugadores.

![El Editor de generales IA](shot:frontend-generaleditor)

## Retrato <!-- #portrait -->

La imagen del general en la sala y en sus mensajes durante la partida. **<** y **>** recorren los retratos; el contador entre ambos indica cuál estás viendo y cuántos hay.

## Nombre <!-- #name -->

El nombre del general, de hasta 32 caracteres: haz clic en la casilla y escríbelo (está vacía para un general nuevo). También es el nombre del archivo, así que se ignoran los caracteres que un nombre de archivo no admite. Guardar general IA necesita un nombre. Se muestra tal como lo escribiste en todos los [idiomas](help:option/language); solo se traducen los nombres de los generales del propio juego.

## Nivel <!-- #tier -->

El botón bajo las flechas del retrato, **Nivel: ...**: el nivel del general, **Recluta**, **Veterano** o **Élite**. Un clic pasa al siguiente. La sala de escaramuza muestra al general en este nivel, y la campaña reparte los generales por niveles.

## Senda <!-- #path -->

El botón bajo el nivel, **Senda: ...**: el bando del general entre las tres sendas del juego, **Pagano**, **Renacentista** o **Imperial**. Un clic pasa al siguiente.

## Todo al azar <!-- #randomise-all -->

Da un valor al azar a todos los controles y elige un retrato al azar. El nombre, el nivel, la senda y el trasfondo no cambian.

## Conducta militar <!-- #military-behaviour -->

Siete controles deslizantes de 0 a 100, cada uno con su valor a la vista. Los que tienen dos extremos se inclinan hacia uno u otro; 50 es el centro.

- **Economía - Militar:** desarrollar la ciudad o reforzar el ejército.
- **Saqueo - Asedio:** incursiones pequeñas y rápidas o ataques en toda regla contra las ciudades.
- **Pagano - Renacentista - Imperial:** cuál de las tres sendas de investigación prefiere.
- **Infantería - Caballería:** soldados a pie o a caballo.
- **Pesada - Ligera:** tropas muy acorazadas o tropas ligeras y rápidas.
- **Liderazgo:** lo bien que dirige sus ejércitos.
- **Fervor:** las ganas con que se lanza al combate.

## Conducta diplomática <!-- #diplomatic-behaviour -->

Otros siete controles para el trato del general con los demás jugadores cuando la diplomacia está permitida.

- **Adulador - Neutral - Arrogante:** humilde y complaciente, ecuánime o altivo.
- **Frecuencia diplomática:** cada cuánto hace ofertas y cambia sus relaciones.
- **Codicia:** cuánto quiere a cambio, por ejemplo en tributos.
- **Traición:** con qué facilidad rompe una alianza.
- **Orgullo:** cuánto le pesa un desaire.
- **Cordialidad:** la simpatía que siente por los demás.
- **Locuacidad:** cada cuánto envía mensajes.

## Tus generales <!-- #your-generals -->

El botón a la izquierda de Eliminar recorre los generales que has creado y carga los valores de cada uno para que los cambies. Muestra el nombre del general que estás editando o, mientras editas uno nuevo, **Tus generales (n)**, con el número de los que has creado. Pone **Tus generales: aún ninguno** y está en gris hasta que guardas uno.

## Eliminar <!-- #delete -->

Elimina el general que estás editando, después de preguntarte. Solo puedes eliminar tus propios generales.

## Nuevo general IA <!-- #new-ai-general -->

Empieza un general nuevo: todos los controles vuelven a 50, el primer retrato, Veterano, Renacentista, y sin nombre ni trasfondo.

## Trasfondo <!-- #background -->

La casilla alargada sobre Guardar general IA: la historia del general, de hasta 200 caracteres, opcional. La sala de escaramuza la muestra junto al retrato cuando el general está elegido o bajo el ratón.

## Guardar general IA <!-- #save-ai-general -->

Guarda el general (un mensaje lo confirma). Si guardas con el nombre de un general que ya habías creado, lo sustituye. El archivo va a tu carpeta de usuario (`%APPDATA%\wkbai\saved\Warrior Kings Game Set\AI Generals`), nunca a la carpeta del juego.

## Atrás <!-- #back -->

Vuelve a la pantalla [Editores](editors/index.md). Se pierden los cambios que no hayas guardado.

## Consejos <!-- #tips -->

- En multijugador, los generales propios del anfitrión se envían a todos los invitados, de modo que todos juegan con la misma lista.
- Para probar un general, empieza una escaramuza, selecciona una posición de la IA en la [pestaña Jugadores](skirmish/players.md) y elígelo en su nivel.

> wkbai: la ventana del original tiene además una casilla «al azar» por control y una lista de personalidades para los mensajes de chat; wkbai aún no tiene ninguna de las dos cosas.
