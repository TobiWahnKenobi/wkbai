---
title: Jugadores IA
order: 180
translation-of: 85434996e7f6
---

# Jugadores IA <!-- #ai-opponents -->

Los jugadores controlados por la IA son **generales IA**: señores con nombre propio, cada uno con su retrato, su historia y su personalidad. Los eliges en la sala o dejas que el juego los elija al azar ([la sala de escaramuza](help:ui/frontend/skirmish)).

## Categorías <!-- #tiers -->

Cada general tiene una categoría, que determina sobre todo lo grandes que pueden llegar a ser su ejército y su ciudad:

| Categoría | Límite de población |
|---|---|
| **Recluta** | la mitad del límite del jugador humano |
| **Veterano** | tres cuartos del límite del jugador humano |
| **Élite** | el límite completo |

## Personalidad <!-- #personality -->

La personalidad de un general es un conjunto de valores, cada uno de 0 a 100. Con ellos puedes crear tus propios generales en el [Editor de generales IA](help:ui/frontend/generaleditor):

- **Guerra:** económico o militar, saqueo o asedio, su senda preferida (pagana, renacentista o imperial), infantería o caballería, tropas pesadas o ligeras, liderazgo, fervor.
- **Diplomacia:** adulador, neutral o arrogante en sus mensajes, con qué frecuencia habla y hace ofertas, codicia, traición, orgullo, amabilidad, locuacidad ([diplomacia](diplomacy.md)).

## Cómo juega la IA <!-- #how-the-ai-plays -->

La IA de *Warrior Kings: Battles* está hecha casi por completo con scripts de los datos del juego, la IA «Kingmaker», que wkbai ejecuta tal cual:

- planifica ciudades y aldeas, pone a trabajar a los campesinos y construye según la senda elegida;
- entrena la mejor unidad que puede para cada función y recurre a otras más baratas cuando le falta el edificio, la investigación o el dinero;
- reúne ejércitos para defender, saquear y asediar, guarnece las torres y llama a la milicia cuando la atacan;
- usa los poderes de los sacerdotes, los espías y la diplomacia según su personalidad.

## Las opciones de IA de wkbai <!-- #wkbais-ai-choices -->

> **wkbai.** Además de los scripts originales, wkbai ofrece otras formas de jugar para un general IA:

| Opción | Dónde | Qué se ejecuta |
|---|---|---|
| **Los scripts Kingmaker** (predeterminado) | | los scripts del original con la capa de guerra de wkbai: defiende su palacio, sus ciudades y sus campesinos, envía oleadas de ataque acordes con el límite de población, contraataca y se retira cuando está en inferioridad |
| **Una IA en Lua** | el botón IA de la pestaña de jugadores, para la posición de IA seleccionada ([jugadores](help:ui/frontend/skirmish/players/luaai)) | un script en Lua juega por ese general (la *Advanced* incluida o la de un mod); la capa de guerra se desactiva para él |
| **Ministerios** | el mismo botón, para la posición de IA seleccionada; también con una IA en Lua | el general se convierte en un gobierno de departamentos dirigido por un estratega, que se suma a los scripts ([más abajo](#the-ministry-ai)) |

- **IA agresiva** (ajuste de la sala, activado de forma predeterminada): la IA Kingmaker construye primero el cuartel y el establo (con la [IA de ministerios](#the-ministry-ai), un cuartel y luego granjas antes del establo), mantiene un mínimo de campesinos, concentra sus ataques en el enemigo más cercano y reparte los granjeros entre sus poblaciones. Si está desactivada, la IA juega solo con los scripts del original y es mucho más pasiva.
- **Campesinos gratis para la IA** (ajuste de la sala, activado de forma predeterminada): cada IA recibe el precio de un campesino, 50 de comida, cada 30 segundos durante los primeros 20 minutos. Desactívalo si quieres una IA que empiece en las mismas condiciones que tú ([ajustes](help:ui/frontend/skirmish/settings/aiFreePeasants)).
- **Tiempo y noche:** las IA de wkbai se resguardan del frío, almacenan comida para el invierno, combaten los incendios y pueden esperar a la noche para atacar ([estaciones y tiempo](seasons-weather.md)).
- **En el mar:** todas las IA usan barcos cuando en el mapa hay agua entre ellas y sus enemigos ([más abajo](#the-ai-at-sea)).
- **Arqueros y persecuciones:** un soldado de la IA abandona una persecución si no gana terreno, y los ejércitos de la IA descartan a los enemigos que sus soldados no pueden alcanzar. Así ya no puedes hacerlos dar vueltas ni acorralarlos contra el agua. Los arqueros de la propia IA que disparan mientras retroceden siguen contando como disponibles para defender su base.
- **Los jugadores que se van** de una partida multijugador pueden ser sustituidos por un general IA ([multijugador](multiplayer.md)).

## La IA de ministerios <!-- #the-ministry-ai -->

> **wkbai.** Se elige para cada posición de IA con el botón IA de la pestaña de jugadores ([jugadores](help:ui/frontend/skirmish/players/luaai)).

El general se convierte en un gobierno de departamentos (economía, trabajo, construcción, investigación, guerra, inteligencia, diplomacia y, en el mar, un almirantazgo) dirigido por un estratega, que se suma a los scripts Kingmaker. Los departamentos actúan solo a partir de lo que han visto las unidades y los edificios del propio general.

- **Lo que ve:** tus unidades mientras están en el campo de visión de una de sus unidades o edificios (los de un aliado no cuentan), y tus edificios desde que los ha visto. Un ejército que no ha visto no la alarma, sus saqueadores y arqueros no van a por unidades que no ven, y sus espías tienen que haber encontrado antes tu palacio. Hay dos cosas que sabe sin mirar: dónde empieza cada jugador, tal como lo muestra la sala, y lo que usa [la IA en el mar](#the-ai-at-sea) para elegir sus desembarcos y objetivos, que es igual para todas las IA y no depende de lo que ven.
- **Lo que recuerda:** recuerda tus unidades cuando salen de su vista, pero se fía menos de un avistamiento cuanto más antiguo es: el de un ejército en marcha se desvanece en uno o dos minutos, el de un edificio dura muchos minutos. Tiene en cuenta hacia dónde iba un ejército, así que uno que marcha hacia sus edificios la preocupa más que uno que se aleja. Cuando pierde la pista de un ejército cerca de su base, envía a un soldado rápido a mirar otra vez. Olvida una unidad a la que vio morir, una que ya no está cuando vuelve a ver el lugar y cualquiera que no haya visto en tres minutos. Usa milicianos como vigías solo cuando no tiene a nadie más y hay un enemigo cerca.

- **Guerra:** su departamento de guerra envía a sus generales en misiones: arrasar una ciudad, matar campesinos, entretener al enemigo. Solo va a por un palacio enemigo con al menos 20 soldados disponibles; los ejércitos más pequeños arrasan otros edificios y saquean. Defiende primero sus propias ciudades y campesinos y, cuando la atacan, llama a la milicia, pero solo en el número de soldados que le faltan. Cuando los enemigos llegan a su palacio, los defensores se reúnen primero allí (a menos de unos 80 m), llaman a los rezagados y contraatacan solo cuando los reunidos son lo bastante fuertes, en vez de lanzarse de uno en uno. Cuenta a los monjes y las hordas entre sus combatientes, tanto para la defensa como para el ataque. Entrena soldados antes de levantar más edificios y aposta un explorador como centinela en el camino de entrada a sus tierras. Si un ejército enemigo desembarca en cualquier punto de su isla, refuerza la guardia, y hace volver las misiones cuando el desembarco es más fuerte que lo que hay en casa. Lo pronto que hace volver sus misiones (por una amenaza en casa, un ejército que se acerca, un desembarco) depende de su personalidad: un general militar aguanta más, uno económico las llama antes. En una partida de dos, la apertura no pasa de 60 campesinos hasta tener lista la guardia de la base, así que los soldados llegan antes; con tres o más jugadores no los limita. La distancia a la que empieza el enemigo más cercano también cambia la apertura: entre 400 y 600 m, en una partida de dos sin noches, se detiene en 25 campesinos en vez de 60; por debajo de 400 m construye pronto una [taberna](../buildings/tavern-wood.md) (y la tienda que necesita) desde el minuto 2, para tener [mercenarios](../units/mercenary.md), que cuestan oro pero no comida. **Un ataque relámpago en casa:** cuando seis o más enemigos se acercan a menos de 250 m de su palacio y son al menos una vez y media más fuertes que su defensa, todos sus campesinos menos cinco toman las armas como milicia y siguen luchando hasta un minuto después de ver al último enemigo; mientras haya cinco o más soldados disponibles, la capa de guerra los deja luchar en vez de mandarlos de vuelta al trabajo. Cuando pasa el peligro, los milicianos sin enemigos cerca vuelven a ser campesinos y regresan a los campos. **A las puertas del palacio:** cuando el enemigo que hay allí es más fuerte que todos sus soldados, los campesinos que trabajan cerca huyen en vez de seguir trabajando entre los enemigos. Tras un saqueo que ha dañado varios edificios, hasta cinco campesinos a la vez los reparan.
- **Campañas contra el palacio:** desde el minuto 25, más o menos, cuando sabe dónde está un palacio enemigo, reúne contra él un ejército de campaña de al menos 30, mayor si la guardia es fuerte. Su general recibe una lista: los soldados que aún faltan, uno o dos zapadores y dos o tres arietes, y un mangonel si al general le gustan los asedios. El general aparta una parte de los ingresos solo para esa lista, que nadie más puede gastar, y compra con ella. Mientras el ejército se reúne, los zapadores construyen los arietes (o un trabuquete, si está investigado) en el punto de encuentro, y el ejército se pone en marcha con ellos cuando la lista está completa, o al cabo de unos 8 minutos. Mientras tanto solo salen incursiones y señuelos para tenerte ocupado, y sus espías esperan a que se ponga en marcha para provocar sus incendios.
- **Carácter:** cuánto se prepara antes de golpear y cuánto recurre a la astucia dependen de la personalidad y el alineamiento del general. Un constructor reúne una campaña mayor y retiene los ataques pequeños antes de la primera; un general astuto envía un señuelo cuando la campaña se pone en marcha.
- **Economía:** con la IA agresiva activada, prepara hasta diez granjas después de su primer cuartel, antes de construir el establo. Más adelante construye más granjas en cuanto le sobran 250 de madera, y un campesino suyo inactivo va a una granja propia sin trabajar que esté a menos de unos 200 m antes que a cortar madera. Cuando su casa señorial se ha convertido en torreón, construye un [molino de viento](../buildings/windmill.md) junto a un almacén al que entreguen muchas granjas y un [aserradero](../buildings/sawmill.md) junto a uno al que entreguen muchos leñadores, del lado de los trabajadores para que les pille de camino a casa, y antes una casa de los gremios si el molino la necesita. Ahorra la madera para ellos.
- **Todas las unidades de su alineamiento:** cuando tiene formados sus soldados de línea, entrena también unidades de apoyo (sacerdotes, monjes, druidas, súcubos), máquinas, monstruos y espías. No entrena más unidades de apoyo de las que pide su plan: un jugador IA imperial mantiene 2 o 3 monjes por monasterio, no docenas. Sus zapadores construyen lanzacohetes y trabuquetes. Sus unidades usan sus poderes: Poseer, Profanar, las maldiciones y las tormentas, las invocaciones, Detonar. Las unidades de apoyo y los espías acompañan sus ataques a palacios y ciudades, con las máquinas por delante. Construye los edificios y hace las investigaciones que necesitan estas unidades antes de lo que marca su plan habitual, así que las saca antes al campo, y en las partidas de cuatro es más fuerte. Sus unidades de apoyo se mantienen detrás de la línea de combate y retroceden cuando se acerca un soldado, sus máquinas disparan primero a torres y fuertes, y sus espías trabajan solos: observan los cuarteles y luego prenden fuego a los edificios menos vigilados.
- **El nivel más alto:** ahorra comida, madera y oro para el siguiente edificio de su plan y para las investigaciones más altas (Legión de no muertos, Invocar a Abadón, Invocar al Arcángel, Cruzada, Bombarda, Pólvora, Cohetes de guerra), extrae más oro mientras ahorra y construye el observatorio y el Arcanum que necesita la legión de no muertos. Por eso, en las partidas largas saca antes sus unidades más fuertes.
- **Incursiones:** sus saqueadores van primero a por los monjes enemigos, porque curan a los heridos, y después a por los campesinos. Sus arqueros se apartan de los soldados que se acercan demasiado antes de volver a disparar.
- **Invierno:** con las estaciones y los granjeros recogidos en invierno, a finales de otoño calcula cuántos granjeros necesita para tener 1,5 veces la comida que consume y manda al resto a cortar madera hasta la primavera ([los campesinos en invierno](peasant-lodging.md#winter)).
- **Sus colonias:** reserva el oro que necesita la casa señorial de una colonia o su castillo, y lo extrae para ello ([la IA en el mar](#the-ai-at-sea)).
- **Ataques nocturnos:** con el alojamiento de campesinos, cuando los campesinos se han recogido para pasar la noche (los suyos y, por tanto, los de sus enemigos), no envía incursiones contra campesinos, pero ataca antes y con menos ventaja.
- **Construcción:** mantiene sus obras a unos 275 m del palacio de un enemigo y no planifica aldeas en terrenos a los que sus campesinos no pueden llegar a pie.
- **Diplomacia:** tiene memoria. Lo que pierde a manos de un jugador deja rencor (el doble de hondo si confiaba en él), y el tributo de un jugador deja gratitud; ambos se desvanecen en unos minutos. Un rencor hondo lleva a la guerra y atrae sus ataques; la confianza trae ofertas de paz y alianzas, y acepta las que recibe cuando confía lo bastante en ti. Un general traicionero puede romper una alianza con alguien de quien no se fía ([diplomacia](diplomacy.md)).

## La IA en el mar <!-- #the-ai-at-sea -->

> **wkbai.** La IA del original nunca usa barcos.

Todas las IA (los scripts Kingmaker, la IA agresiva, una IA en Lua y la IA de ministerios) leen el mapa. Donde hay agua entre ellas y sus enemigos, y el mar es el camino más corto o el único, construyen un [puerto](../buildings/dock-wood.md), entrenan [cocas](../units/cog.md) y barcos de guerra, transportan sus ejércitos, los desembarcan en una orilla segura, se reagrupan y atacan. Sus barcos de guerra combaten a los barcos enemigos, van a por los puertos enemigos y disparan contra la costa.

- **Colonias:** una IA puede colonizar otras islas por sus recursos. O bien construye su propia casa señorial en la isla, donde se le permite y la isla tiene bastante para compensarla, o bien abre una ruta de suministro por mar: la carreta de la aldea de la isla hasta un puerto, una coca hasta el puerto de casa y una carreta hasta la casa señorial ([líneas de suministro](../commands/set-up-oversea-supply-route.md)).
- **Colonos en el mar:** suben a una coca que se ha detenido cerca de ellos, y la coca se acerca a la orilla para recoger a los que aún esperan; si no puede, ellos van a pie hasta la orilla junto a ella. Los barcos de guerra navegan con la coca de los colonos y, cuando se han perdido colonos en una isla, no va allí ninguno más sin dos barcos de guerra.
- **Un castillo antes:** cuando una isla merece una casa señorial, pero la IA aún no puede construirla, levanta el edificio que da acceso al torreón y luego el que da acceso al castillo, como permiten las reglas del juego; el del castillo espera hasta que haya oro para él.
- **Las partidas guardadas** conservan los barcos, los transportes y las colonias de todas las IA (y las misiones en el mar de la IA de ministerios), así que una partida cargada continúa con ellos.
- **Mapas de islas:** «Tres islas» y «Cuatro islas» siguen sin admitir generales IA en la sala, como en el original.

![La lista de jugadores de la sala con tres generales IA de distintas categorías](shot:mech-ai-lobby)
