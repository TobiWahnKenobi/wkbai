---
title: Estadísticas y cronología
order: 90
translation-of: 36dc19d6b508
---

# Estadísticas y cronología <!-- #statistics-and-timeline -->

Dos ventanas propias de wkbai siguen la marcha de la partida. Ábrelas y ciérralas con **F6** y **F7**, o con los [botones Estadísticas y Cronología](top-bar.md#statistics-and-timeline) de la barra superior. Puedes moverlas y cambiar su tamaño.

## Estadísticas <!-- #statistics -->

![La ventana de estadísticas con el gráfico del oro](shot:hud-statistics)

**F6.** Una tabla con las últimas cifras, una fila por jugador:

| Columna | Qué indica |
|---|---|
| Comida, Materiales, Oro | Las reservas |
| Campesinos, Soldados, Edificios | Cuántos tiene |
| Unid. perdidas, Edif. perdidos | Desde el principio (muertas, destruidos o capturados) |

Las cifras se toman cada 10 segundos de juego.

### El gráfico <!-- #the-graph -->

Bajo la tabla, elige un valor en **Gráfico** (Comida, Materiales, Oro, Campesinos, Soldados o Edificios). La línea de cada jugador se dibuja en su color a lo largo de la partida hasta ahora. El valor más alto está arriba a la izquierda; el tiempo de partida, abajo a la derecha.

**A quién se muestra:** a ti y a tus aliados. Cuando has ganado o te han derrotado (y sigues mirando), y en una grabación, a todos los jugadores.

## Cronología <!-- #timeline -->

![La cronología contada como una crónica](shot:hud-timeline)

**F7.** Los sucesos de la partida: batallas, asedios, incursiones, aldeas fundadas y destruidas. Cada uno lleva el nombre de la región en la que ocurrió («Batalla de Ergor», «Asedio de Karak Ungor», «Incursión en Fenmoor»). wkbai da nombres propios a las regiones de cada mapa.

Durante la partida ves solo los sucesos que presenciaste (con la niebla de guerra activada): los que estaban a la vista o en los que participaron tus unidades. En una grabación, y al terminar la partida, todos.

**En tu idioma:** las dos vistas, la exportación y los anuncios se cuentan en el [idioma](help:option/language) que elegiste, y la cronología abierta cambia con él al instante. Los nombres de las regiones no cambian. Si la crónica de un idioma no está completa, aparece en inglés.

Hay dos vistas, que se cambian en la parte superior de la ventana (la elección se conserva; opción [Cronología (F7) contada como una crónica](help:option/timelineChronicle)):

### Vista Crónica <!-- #chronicle-view -->

El relato de un historiador, de lo más antiguo a lo más reciente, como un diario. Cada entrada tiene su fecha, su título y un párrafo con los jugadores en sus colores. La ventana sigue a la entrada más reciente mientras lees al final.

### Vista Estadísticas <!-- #statistics-view -->

Las cifras escuetas, de lo más reciente a lo más antiguo: la hora, el suceso y, de cada bando, cuántos lucharon y qué perdió por tipos («Santa Jane: 23 en combate, bajas: 7 (4 lanceros, 3 arqueros)»). Debajo, cuando procede: **Más enemigos abatidos**, **Destruido por**, **Presentes** (los héroes que estaban allí) y **Caídos** (los héroes que murieron allí).

### Hacer clic <!-- #clicking -->

- **En el título de una entrada:** la cámara muestra el lugar.
- **En el nombre de una unidad** (un enlace): si es tuya y sigue viva, queda seleccionada y la cámara la enfoca; si es de otro, la enfoca cuando puedes verla; si no, la cámara va adonde ocurrió.

### Exportar <!-- #export -->

**Exportar…**, a la derecha del selector de vista, guarda la cronología en un archivo, para conservarla o compartirla:

- **Markdown (.md):** texto sencillo con marcas ligeras (nombres en negrita, unidades en cursiva), para foros, wikis y notas;
- **Página web (.html):** se abre en cualquier navegador, con los jugadores en sus colores sobre una página oscura.

El archivo contiene lo que muestra la ventana (los sucesos que viste, o todos en una grabación y después de la partida) y reúne las dos vistas: la fecha, el título y el párrafo de cada suceso, y después sus cifras. Va a la carpeta **chronicles** de [la carpeta propia de wkbai](../../files.md#your-own-folder) (`%APPDATA%\wkbai\chronicles`), con la fecha y la hora por nombre («Chronicle 2026-11-24 21-05-12.html»). La línea bajo el selector indica entonces su nombre: **Abrir** muestra el archivo; **Carpeta**, la carpeta; **x** oculta la línea.

## Anuncios <!-- #announcements -->

Cuando surge o cae un héroe de tu bando (o del de un aliado), una línea con su nombre entra por la parte superior de la pantalla y se desvanece a los 6 segundos. En una grabación, todos los sucesos se anuncian así: consulta [Controles de la grabación](replay-controls.md#events).
