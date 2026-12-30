---
title: Preguntas y respuestas
order: 920
translation-of: aec137de788a
---

# Preguntas y respuestas <!-- #questions-and-answers -->

Respuestas breves a preguntas frecuentes, cada una con un enlace a la explicación completa.

## Primeros pasos <!-- #getting-started -->

**¿Necesito el juego original?**
Sí. wkbai no contiene ninguna parte de *Warrior Kings: Battles*; lee los archivos de tu propia copia ([instalar wkbai](install.md)).

**¿Cambia wkbai la carpeta de mi juego?**
No. Solo lee de ella. Las partidas guardadas, los ajustes y todo lo demás van a la carpeta de wkbai y a tu propia carpeta ([archivos y carpetas](files.md)).

**¿Funciona en Linux o en un Mac?**
Todavía no: por ahora, wkbai solo funciona en Windows de 64 bits.

**¿Por qué tarda tanto el primer inicio?**
wkbai prepara una vez sus shaders para tu tarjeta gráfica y los guarda. Los siguientes inicios son mucho más rápidos ([solución de problemas](troubleshooting.md#the-game-runs-slowly)).

**¿Cómo vuelvo a los ajustes predeterminados?**
Cierra wkbai y borra `wkconfig.json` de su carpeta. También pierdes tus teclas, y wkbai vuelve a buscar el juego ([solución de problemas](troubleshooting.md#wkbai-doesnt-start)).

## Jugar <!-- #playing -->

**¿Por dónde empiezo?**
Por [tu primera escaramuza](getting-started.md) o por los [tutoriales](ui/frontend/tutorial.md).

**¿Cómo consigo ayuda sobre un botón o una unidad?**
Pon el cursor encima y pulsa F1, o haz clic derecho y elige Ayuda ([usar la ayuda](using-help.md)).

**¿Puedo cambiar las teclas?**
Sí, todas, con dos teclas por acción ([Teclado](options/controls/keyboard.md)).

**¿Puedo cargar mis partidas guardadas del juego original?**
Sí. wkbai lee y escribe las partidas guardadas en el formato del original ([partidas guardadas y grabaciones](mechanics/saves-and-replays.md)).

**¿Puedo seguir con una campaña que empecé en el juego original?**
No. wkbai guarda las campañas en sus propios archivos y no puede leer los perfiles del original ([Campaña](ui/frontend/campaign.md)).

**¿Por qué es de noche? ¿Por qué están vacíos mis campos?**
Has activado el día y la noche o las estaciones en la [pestaña Estaciones y tiempo](ui/frontend/skirmish/weather.md) de la sala. Al principio están desactivados. Consulta [día y noche](mechanics/day-night.md) y [estaciones y tiempo](mechanics/seasons-weather.md).

**¿Por qué mis campesinos dejan de trabajar por la tarde?**
Con el día y la noche activados, pueden dormir a cubierto de noche, y los granjeros pueden pasar el invierno dentro ([los campesinos de noche y en invierno](mechanics/peasant-lodging.md)).

**¿Hay trucos?**
No los códigos del original que se escribían en el chat. En una escaramuza se puede activar el [Modo trucos](ui/frontend/skirmish/weather.md#cheat-mode), que abre las [herramientas de desarrollo y de trucos](controls/developer-tools.md). Nunca está disponible en multijugador.

**¿Puedo acelerar o ralentizar la partida?**
Sí, con + y − del teclado numérico: cada pulsación duplica la velocidad o la reduce a la mitad ([barra superior](ui/hud/top-bar.md)).

**¿Puedo volver a ver una partida?**
Activa Grabar la partida en los ajustes de la sala antes de empezar, y después abre Cargar partida > Grabaciones ([partidas guardadas y grabaciones](mechanics/saves-and-replays.md#recordings)).

## Adversarios y multijugador <!-- #opponents-and-multiplayer -->

**Los generales IA son demasiado pasivos, o demasiado difíciles. ¿Qué puedo cambiar?**
Su categoría, la IA agresiva, la IA de ministerios o una IA en Lua, en la sala ([jugadores IA](mechanics/ai-opponents.md)).

**¿Puedo jugar contra gente que tiene el juego original?**
No. wkbai tiene su propio juego en red; GameSpy, el servicio en línea del original, ya no existe ([Multijugador](mechanics/multiplayer.md)).

**¿Cómo juego por Internet?**
Crea una partida y da tu dirección a tus amigos, o usa un servidor de búsqueda de partidas ([Multijugador](ui/frontend/multiplayer/index.md), [opciones En línea](options/online.md), [poner en marcha un servidor Nakama](multiplayer/nakama-server.md)).

## Los mods y el aspecto <!-- #mods-and-the-look -->

**¿Puedo usar mods como WKB Plus?**
Sí. wkbai los carga como lo hace el original, y en su pantalla Mods puedes activarlos, desactivarlos y elegir su orden ([Mods](ui/frontend/mods.md)).

**¿Puede verse como el original?**
Sí. Pon `enhancedGraphics` en `false` en `wkconfig.json` ([ajustes sin menú](options/config-file.md#enhancedgraphics)), o pon las opciones gráficas en su nivel Original ([gráficos](options/graphics/index.md)).

**Mi equipo es lento. ¿Qué debo bajar?**
[En un equipo más lento](options/graphics/index.md#on-a-slower-computer) enumera los ajustes empezando por los que más ayudan.

## Problemas <!-- #problems -->

**wkbai se ha cerrado por un error. ¿Y ahora qué?**
Ha guardado un informe del fallo y te ha dicho dónde está. Consulta [cuando wkbai falla](troubleshooting.md#when-wkbai-crashes).

**¿Han hecho wkbai los creadores del juego?**
No. Es un proyecto independiente de aficionados, sin relación con Black Cactus Games ni con los propietarios de los derechos de *Warrior Kings* ([acerca de wkbai](about.md)).
