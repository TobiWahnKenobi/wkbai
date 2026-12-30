---
title: wkbai y el juego original
order: 5
translation-of: bca05b8546e3
---

# wkbai y el juego original <!-- #wkbai-and-the-original-game -->

wkbai ejecuta *Warrior Kings: Battles* con un motor nuevo. El juego en sí, con sus mapas, unidades, edificios y reglas, sale de tu copia. Esta página resume lo que sigue igual, lo que wkbai añade y en qué se diferencia todavía. Cada punto enlaza con su página; en las páginas, lo que es propio de wkbai va marcado con una nota «wkbai».

## Lo que sigue igual <!-- #what-stays-the-same -->

- **Las reglas.** wkbai ejecuta los scripts del propio juego (los datos del juego): costes, puntos de vida, daño, investigaciones, alineamiento, los scripts Kingmaker de los generales IA y las condiciones de victoria. Algunas correcciones se guardan como parches junto a los datos del juego ([mods](mechanics/mods.md#what-a-mod-can-change)).
- **Los modos de juego:** la escaramuza en modo estándar y modo Valhalla, la Pieza del rey, la [campaña](mechanics/campaign.md) Kingmaker, los [tutoriales](ui/frontend/tutorial.md) y el multijugador.
- **La interfaz:** la disposición, los menús, los botones, los cursores y las ventanas del original ([la pantalla de juego](ui/hud/index.md)).
- **Las teclas del original,** como valores predeterminados ([teclas](controls/keys.md)).
- **Las partidas guardadas** se escriben en el formato del original, y se pueden cargar las del original ([partidas guardadas y grabaciones](mechanics/saves-and-replays.md)).
- **Los mods** hechos para el original, como WKB Plus, se cargan igual que en él ([la pantalla Mods](ui/frontend/mods.md)).
- **Con los añadidos de wkbai desactivados** (sin estaciones, sin día y noche, con los ajustes gráficos del original), una partida se juega como en el original.

## Lo que añade wkbai <!-- #what-wkbai-adds -->

**Gráficos**

- Direct3D 12 o Vulkan, cualquier tamaño de ventana, pantallas de alta resolución ([Sistema](options/system.md)).
- Una vista que abarca hasta el mapa entero, tierras más allá del borde del mapa, agua nueva, ríos que fluyen y cascadas, acantilados rectos en la diagonal de la cuadrícula en los mapas propios de wkbai ([acantilados en diagonal](ui/editor/map-format.md#cliffs-across-the-diagonal)), nubes, hierba, sombras, luz de los fuegos y del cielo, trazado de rayos, suavizado de bordes y escalado ([gráficos](options/graphics/index.md)).

**El mundo**

- [Día y noche](mechanics/day-night.md) y [estaciones y tiempo](mechanics/seasons-weather.md): nieve, lluvia, inundaciones, ríos helados, rayos e incendios forestales; campesinos que duermen de noche y pasan el invierno a cubierto ([los campesinos de noche y en invierno](mechanics/peasant-lodging.md)); lluvia que apaga los edificios en llamas; si quieres, [nieblas que solo cubren los valles, las costas o las cumbres de las colinas](mechanics/seasons-weather.md#the-kinds-of-fog); [corrientes en los ríos](mechanics/water-and-currents.md) que arrastran a las unidades y las hacen nadar. Todo ello está desactivado hasta que lo actives en la sala. Con las estaciones, cada mapa tiene un [clima](mechanics/climate.md) según su latitud y su terreno: de oceánico a subártico, desierto, monzón, la crecida anual de un oasis fluvial.
- Un [viento](ui/frontend/skirmish/wind.md) que mueve las nubes, la lluvia, el humo, las olas, los árboles y la hierba, levanta el oleaje del mar, aviva los incendios forestales, enfría a las unidades y acelera o frena los barcos. Está activado al principio; se desactiva en su pestaña de la sala.
- [Mareas](mechanics/tides.md) en el mar abierto: bajíos que quedan al descubierto con la bajamar, unidades aisladas cuando sube el agua, barcos encallados. Activadas al principio, en la misma pestaña.
- La niebla de guerra recuerda los árboles tal como los viste por última vez ([niebla de guerra](mechanics/fog-of-war.md#trees)).

**Jugar**

- Se pueden cambiar todas las teclas, y cada acción tiene dos ([Teclado](options/controls/keyboard.md)).
- Partidas más grandes: hasta 10 000 habitantes por jugador ([Límite de población](ui/frontend/skirmish/settings.md#population-limit)) y un cálculo rápido de rutas, para que las partidas de ocho jugadores sigan siendo fluidas.
- Cualquier velocidad de juego: cada pulsación la reduce a la mitad o la duplica ([barra superior](ui/hud/top-bar.md)).
- [Historial de las unidades y héroes](mechanics/unit-history.md), [estadísticas y cronología](ui/hud/chronicle.md), barras de vida de los edificios y nombres de los héroes.
- [Grabaciones](ui/hud/replay-controls.md) de partidas enteras, que puedes volver a ver con una barra de progreso de las batallas.

**Adversarios**

- Nuevas opciones para los generales IA: IA agresiva, la IA de ministerios e IA en Lua ([jugadores IA](mechanics/ai-opponents.md)).
- [Control por agente](options/agent-control.md): un programa de tu equipo puede jugar en tu lugar, a la vista de todos.

**Menús y herramientas**

- Una [pantalla Mods](ui/frontend/mods.md) con tu propio orden de carga, un [editor de mapas](ui/frontend/map-editor.md), el [Editor de generales IA](ui/frontend/general-editor.md) y esta ayuda.
- [Un formato de mapa propio](ui/editor/map-format.md): carpetas de mapa que conservan los retoques a mano de su autor, cualquier número de lagos y de velocidades de los ríos, con herramientas para importar los mapas del original, enumerar lo que puede ir en un mapa y describir un mapa, y un servidor para asistentes de IA que diseñan mapas.
- [Muchas más opciones](options/index.md).
- Multijugador con su propio juego en red, una lista de partidas locales, contraseñas, espectadores, entrada en partidas en curso y relevo por la IA de los jugadores que se van ([Multijugador](mechanics/multiplayer.md)).

## Lo que aún no es como en el original <!-- #not-yet-as-in-the-original -->

El trabajo en wkbai continúa. En esta versión:

- **Juego en línea:** el servicio GameSpy del original ya no existe. wkbai tiene su propio juego en red y no puede jugar contra el juego original ([Multijugador](mechanics/multiplayer.md)).
- **Códigos de trucos:** los códigos del original que se escribían en el chat no existen. En su lugar, wkbai tiene un modo trucos en la sala de escaramuza ([Modo trucos](ui/frontend/skirmish/weather.md#cheat-mode)).
- **Las campañas** se guardan en archivos propios de wkbai: no se pueden cargar los perfiles de campaña del original ([Campaña](ui/frontend/campaign.md)).
- **Movimiento:** todas las unidades terrestres siguen las mismas reglas del terreno ([movimiento y terreno](mechanics/movement.md)).
- **Voces:** las unidades no responden con la voz al seleccionarlas ([seleccionar](controls/selection.md)).
- **Disfraces:** la descripción emergente de una unidad disfrazada dice lo que es en realidad ([disfraces y espías](mechanics/disguises-and-spies.md)).
- **Partidas guardadas:** el plan que la IA tiene en marcha empieza de nuevo después de cargar ([partidas guardadas y grabaciones](mechanics/saves-and-replays.md#not-kept-by-a-save)).
- **Valores predeterminados de la sala:** Sin niebla de guerra está desactivado al principio ([pestaña Ajustes](ui/frontend/skirmish/settings.md)).
