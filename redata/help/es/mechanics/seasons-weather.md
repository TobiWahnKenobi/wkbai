---
title: Estaciones y tiempo
order: 140
translation-of: 531e121ee4e1
---

# Estaciones y tiempo <!-- #seasons-and-weather -->

> **wkbai.** Las estaciones, la temperatura y el tiempo son propios de wkbai; el juego original no los tiene. Están desactivados mientras no los active la pestaña *Estaciones y tiempo* de la sala ([la pestaña del tiempo](../ui/frontend/skirmish/weather.md)). Sin ellos, una partida se juega exactamente como en el original. La campaña nunca los tiene. La duración, las temperaturas y el tiempo de las estaciones que se indican abajo son los del modo **clásico**; el [clima](climate.md) de un mapa los cambia.

## El año <!-- #the-year -->

- **Duración de la estación:** se fija en la sala (30 minutos de forma predeterminada). Si también están activados el día y la noche, una estación dura al menos un día.
- **Estación inicial:** primavera, verano, otoño o invierno.
- **Rigor de cada estación:** suave, normal, inclemente o al azar (se sortea de nuevo cada año; es lo predeterminado).
- **La temperatura** depende de la estación (clásico: unos 12 °C a mediados de primavera, 24 °C en verano, 11 °C en otoño, −3 °C en invierno), sube y baja a lo largo del día y el tiempo la modifica. El rigor la hace más extrema: un invierno inclemente ronda de media los −9 °C, y la ola de calor de un verano inclemente llega a 40 °C. La interfaz la muestra en °C, °F o K, según elijas.

## El tiempo <!-- #weather -->

Cada estación tiene su propia mezcla (clásico; cada [clima](climate.md) tiene la suya): la primavera es despejada, nublada y lluviosa a partes iguales, con algunas tormentas y nieblas; el verano, casi siempre despejado, con tormentas, olas de calor y sequías; el otoño trae nubes, lluvia y niebla, a menudo lluvia fuerte; el invierno, sobre todo nieve, con nubes, niebla y alguna ventisca. Las estaciones inclementes traen más a menudo el mal tiempo (lluvia fuerte, tormentas, ventiscas, olas de calor, sequías y temporales); las suaves, menos.

- **Que llueva o nieve** depende de la temperatura: nieve por debajo de unos 0,5 °C, lluvia por encima de 2,5 °C, aguanieve entre medias. Con un clima, el propio tiempo cambia con la temperatura, también a mitad de un episodio: lluvia por encima de unos 2 °C, **Aguanieve** entre 0 y 2 °C, **Nieve** a 0 °C o menos; del mismo modo, la lluvia fuerte se vuelve aguanieve o ventisca, y los chubascos caen en forma de nieve por debajo de 0 °C. Lo que está cayendo aguanta medio grado más, para que la lluvia no salte a aguanieve y vuelva a cada momento.
- **Cada cuánto cambia** (*Cambios de tiempo* en la sala): frecuente (de 1 a 4 minutos), normal (de 3 a 10), poco frecuente (de 8 a 20), al azar (una parte de la estación; es lo predeterminado) o personalizado, con tus propios tiempos y los tipos de tiempo permitidos. Una estación sin ninguno de los tipos permitidos se queda despejada. Cada clima lleva su propio ritmo: el subártico marítimo cambia cada minuto o dos, un desierto mantiene el mismo tiempo durante mucho rato ([con qué rapidez cambia el tiempo](climate.md#how-fast-the-weather-changes)), y el tiempo llega en frentes: despejado, nubes, lluvia, chubascos y otra vez despejado ([el tiempo en frentes](climate.md#weather-in-fronts)).
- **El terreno** reacciona: se moja con la lluvia y se seca con el sol y el calor; la nieve cuaja por debajo de 1 °C y se derrite por encima; el agua se hiela por debajo de 0 °C; los árboles siguen las estaciones, los de hoja ancha desnudos en invierno y los abetos bajo la nieve; los ríos y los lagos crecen con la lluvia (hasta 1,5 m con lluvia fuerte) y bajan con el calor y la sequía.

Los [climas](climate.md#showers-sleet-and-gales) tienen tres tipos de tiempo más, que la barra superior llama **Chubascos**, **Aguanieve** y **Temporal**. El modo clásico no los tiene nunca.

- **Chubascos** (con claros): cae uno cada minuto o dos, con sol y nubes rotas entre ellos. Moja el suelo y apaga fuegos mientras llueve, y hace crecer los ríos menos que la lluvia (unos 0,3 m frente a 0,5 m). El viento es fresco y racheado (unos 8 m/s).
- **Aguanieve:** lluvia y nieve a la vez, cerca de 0 °C. La mitad cae como lluvia y moja el suelo; la otra mitad, como nieve, que cuaja por debajo de 1 °C. Las unidades sienten más el frío, igual que con nieve o en suelo mojado. Hace crecer los ríos tanto como los chubascos; sopla una brisa desapacible (unos 7 m/s).
- **Temporal:** una tempestad de viento seca bajo nubes desgarradas que corren por el cielo: unos 19 m/s, el viento más fuerte de todos (el de una ventisca es de 17). Sin lluvia ni rayos, pero con una [sensación térmica](#wind) gélida; los barcos corren con el viento de popa y las olas del mar se levantan. Cuenta como mal tiempo: las estaciones inclementes lo traen más a menudo.

## Efectos en la partida <!-- #effects-on-play -->

- **Marcha lenta.** El suelo mojado o nevado frena a todos, a pie y a caballo, hasta dejarlos en 0,55 de su velocidad en nieve profunda. A los barcos no los frena.
- **Frío.** Por debajo de unos 2 °C (se siente más frío en una ventisca, con nieve, en suelo mojado o con [viento](#wind)) las unidades se enfrían, más deprisa si marchan. Cuando están heladas del todo pierden puntos de vida: despacio a −8 °C, más deprisa cuanto más frío hace (a −12 °C mueren en unos dos minutos).
- **Calor.** Por encima de 30 °C (33 °C en una sequía) las unidades sufren del mismo modo, y pierden puntos de vida a partir de unos 34 °C.
- **Abrigo** contra el frío y el calor: a menos de 45 m de una casa señorial, un torreón, un castillo, un palacio o una aldea terminados, tuyos o de un aliado, o dentro de un edificio. Las carretas, las máquinas de asedio, los barcos y los elementales no notan el tiempo.
- **El campo de visión** se acorta con niebla, lluvia y nieve, de día y de noche ([más abajo](#sight-in-bad-weather)).

### El campo de visión con mal tiempo <!-- #sight-in-bad-weather -->

El mal tiempo acorta el campo de visión de todos los jugadores, también el de la IA, y con él la zona iluminada de la niebla de guerra. De día, cuando el tiempo ha llegado del todo, una unidad ve más o menos esta parte de su alcance habitual:

| Tiempo | Campo de visión de día |
|---|---|
| Despejado, nublado, ola de calor, sequía, temporal | completo |
| Lluvia, un chubasco | 0,9 |
| Tormenta, aguanieve | 0,8 |
| Lluvia fuerte, nieve | 0,75 |
| Niebla | 0,6 (de 0,85 a 0,25 con los [tipos de niebla](#the-kinds-of-fog)) |
| Ventisca | 0,5 |

- **De noche** se suma la oscuridad, hasta un mínimo de 0,3, o de 0,25 en una niebla con los [tipos de niebla](#the-kinds-of-fog) activados ([visión nocturna](day-night.md#night-sight)).
- **Cerca de edificios y fuegos** no se pierde nada: lo que está a menos de 20 m de un edificio terminado, o a menos de 40 m de uno en llamas, se ve a la distancia completa.
- **El alcance de los proyectiles** no cambia, pero un arquero solo dispara a lo que ve.

### Niebla <!-- #fog -->

- **El campo de visión** baja a unos 0,6 de día (la tabla de arriba). Es su efecto principal: un ejército puede acercarse mucho más antes de que lo vean.
- **El viento** casi desaparece, hasta alrededor de 1 m/s, si la sala deja que siga al tiempo: apenas ayuda o estorba a los barcos, y casi no enfría a nadie.
- **Los incendios forestales** se propagan más o menos a la mitad de velocidad en el aire húmedo, y aún más despacio sin viento. La niebla no los apaga.
- **Temperatura:** alrededor de 1 °C menos en las estaciones clásicas, y hay menos diferencia entre el día y la noche.
- **No frena,** ni daña, ni congela a nadie. (La niebla gélida del obispo sí: [Desatar el Fimbulvetr](../commands/inflict-fimblewinter.md).)
- **Cómo llega:** se espesa y se despeja en más o menos medio minuto y siempre tiene la misma densidad (salvo que la sala tenga activados los [tipos de niebla](#the-kinds-of-fog)). Es más espesa en las tierras bajas y se aclara con la altura. Es más habitual en otoño e invierno y, con un clima, junto al mar, en los bosques y en las montañas.

### Los tipos de niebla <!-- #the-kinds-of-fog -->

La opción [Tipos de niebla](../ui/frontend/skirmish/weather.md#kinds-of-fog) de la sala, desactivada al principio, hace que el tiempo de niebla varíe y añade tres nieblas que solo cubren algunos lugares:

- **El tiempo de niebla** es cada vez una niebla distinta: desde una neblina, que deja a una unidad alrededor de 0,85 de su campo de visión de día, hasta una niebla densa, que solo le deja 0,25. La de otoño es la más densa, la de verano la más ligera, y cada clima tiene la suya. Llega menos a menudo que con la opción desactivada, porque las otras nieblas vienen además.
- **La niebla matinal** cubre los valles, las hondonadas y las zonas cercanas al agua después de una noche despejada o nublada y en calma. Se forma desde unas tres horas antes del amanecer, es más espesa al salir el sol y desaparece unas tres horas después. El otoño es la estación que más tiene. Requiere el día y la noche activados.
- **La niebla marina** entra por la costa con un viento flojo del mar abierto, hasta unos 350 m tierra adentro, sobre todo en primavera y verano. El sol del mediodía la aclara y la empuja de vuelta a la orilla; un viento fuerte o la lluvia acaban con ella.
- **Las nubes en las colinas** cubren las cumbres de un mapa que las tenga altas, con lluvia, nieve y tiempo húmedo. Cuanto más fuerte es la lluvia, más bajas están.

**El campo de visión** es más corto para una unidad metida en una de estas nieblas, y también hacia lo que está dentro de una: de día baja a 0,6 o 0,65 en una niebla de intensidad media, a 0,4 en una fuerte y a 0,25 en la más espesa, que es también el mínimo cuando se suman la noche, la lluvia y la nieve. Cuenta la más espesa de las dos: la niebla que rodea al que mira o la que rodea a lo mirado. Un banco que solo está entre ambos no importa. Así, un explorador en una colina despejada ve lejos por terreno abierto, pero no el fondo de un valle con niebla, y a un ejército en la niebla se le ve tarde, y él mismo ve poco. Lo que está cerca de edificios terminados y de fuegos se ve a la distancia completa, como de noche. El campo de visión de la IA se reduce del mismo modo.

Estas tres nieblas no cambian nada más que el campo de visión: el viento, la temperatura y los incendios forestales dependen del tiempo. La [línea meteorológica](../ui/hud/top-bar.md#weather-line) las nombra, por ejemplo «Despejado, niebla matinal», cuando hay alguna en cualquier lugar del mapa, no solo donde miras.

La [niebla de la distancia](../options/graphics/view-fog.md) y la [bruma del tiempo](../options/graphics/shadows-light.md#weather-haze-air-fog) de las opciones gráficas solo se dibujan: no cambian nada de lo que ve una unidad.

### Los campos en invierno <!-- #fields-in-winter -->

- **Los campos están en barbecho.** Los granjeros trabajan, pero no traen nada en todo el invierno.
- **El suministro de comida** por granjero se reduce: a la mitad en un invierno suave, a una cuarta parte en uno normal y a nada en uno inclemente ([suministro de comida](population-and-food.md#the-food-support)). Tu ejército come entonces de tus reservas.
- **Los granjeros pueden pasar el invierno a cubierto,** y mientras tanto dan una pequeña bonificación a la madera y al oro ([los campesinos de noche y en invierno](peasant-lodging.md#winter)).

### Tormentas <!-- #thunderstorms -->

Cae un rayo cada 5 a 20 segundos (menos a menudo si la estación es suave, más si es inclemente). Cae en cualquier lugar del mapa, y sobre el mar abierto un tercio más a menudo que sobre tierra. Lo recibe lo que esté lo bastante cerca: un árbol, una casa o una torre, un tramo de muro o una unidad; cuanto más alto, desde más lejos lo atrae, así que una torre lo atrae desde más lejos que un hombre, y un bosque más que un árbol solitario; si no hay nada, da en el suelo o en el mar. Un edificio alcanzado pierde el 6 % de su solidez y se incendia; una unidad alcanzada pierde 400 puntos de vida, y las que están a menos de 12 m resultan heridas; un árbol alcanzado queda carbonizado y prende el terreno a su pie, un fuego que se propaga como cualquier otro ([incendios forestales](#wildfires)); con la lluvia de la tormenta se consume antes y se extiende poco. Después, la lluvia de la tormenta combate el fuego ([más abajo](#rain-and-snow-on-burning-buildings)).

Cada rayo se ve como un trazo quebrado que sale de la base de la nube y baja hasta donde cae. La mayoría se ramifica, con unas pocas ramas más finas que se extienden hacia abajo y hacia los lados; uno de cada cuatro baja por un solo canal. El rayo parpadea con entre una y tres descargas por el mismo canal. Su destello blanco azulado ilumina el terreno, los edificios, la bruma, la lluvia y el agua, mucho más de noche que de día, y la nube se enciende por dentro hasta lo alto de su torre. Entre rayo y rayo, las nubes de tormenta de alrededor relampaguean por dentro cada 3 a 11 segundos, sin que caiga nada; a más o menos un tercio de estos relámpagos le sigue un retumbo lejano. Son solo para la vista y el oído y no alcanzan nada. El trueno llega a la velocidad del sonido ([Ambiente](../options/ambience.md#thunder)).

### Inundaciones <!-- #floods -->

La lluvia fuerte hace crecer los ríos y los lagos. Las tierras bajas cercanas al agua (a menos de 50 m y menos de 4 m por encima de ella) pueden inundarse:
- los edificios que quedan en la inundación pierden solidez poco a poco, más cuanto más profunda es el agua (hasta 2 m);
- las unidades con más de 1 m de agua de inundación se ahogan, a razón de un 5 % de sus puntos de vida por segundo.

Con las [corrientes de los ríos](water-and-currents.md) activadas, el agua de la inundación también arrastra a las unidades y las daña en aguas menos profundas.

En los mapas incluidos en el juego, las ciudades quedan por encima de las inundaciones; importan sobre todo en las orillas y en los mapas personalizados. Un [clima](climate.md#snowmelt-and-forests) añade el deshielo de primavera, la crecida anual del oasis fluvial y bosques que contienen las inundaciones.

### Hielo <!-- #ice -->

Con una helada fuerte, los ríos y los lagos se congelan. Cuando el hielo es grueso, las unidades terrestres pueden cruzar a pie aguas de cualquier profundidad y los barcos quedan atrapados. Cuando se deshiela, quien siga sobre aguas profundas cae dentro y se ahoga enseguida.

### Romper el hielo <!-- #breaking-the-ice -->

> **wkbai.** Activado de forma predeterminada en una escaramuza con estaciones; la sala no tiene ninguna opción para ello.

Los disparos de artillería que caen sobre el hielo, o que alcanzan a una unidad que está encima, abren un agujero. Su radio, del centro al borde: la piedra de un [trabuquete](../units/trebuchet.md), 5,5 m (unos 11 m de lado a lado); la bala de una [bombarda](../units/bombard.md), 4 m; la piedra de un [mangonel](../units/mangonel.md), 3,5 m (también la de una carraca); el cohete de un [lanzacohetes](../units/rocket-launcher.md), 2,5 m. Las flechas, las balas de mosquete, las jabalinas y las bolas de fuego no rompen nada, ni tampoco un disparo que da a más de 4 m por encima del hielo (en una unidad subida a una torre).

- **Caer dentro:** cada unidad que en el agujero queda sobre aguas profundas (más de 1,5 m) cae dentro y pierde de golpe una décima parte de su vida, y después un 6 % por segundo mientras siga en el agua helada (los no muertos, un 12 %). Las máquinas de guerra pierden un 25 % por segundo y se hunden. Donde el agua del agujero es poco profunda, las unidades simplemente la vadean.
- **Salir a nado:** una unidad que sabe nadar nada a la mitad de su velocidad hasta el hielo o la orilla más cercanos donde pueda estar de pie. Las que no saben nadar se ahogan donde están, y las criaturas enormes no pueden salir a nado. Los miembros de una formación sufren daño, pero se quedan en ella. El Arcángel y Abadón caminan por el fondo sin sufrir daño.
- **Ahogados:** una unidad que muere en el agujero cuenta como baja causada por quien disparó, si sus jugadores son enemigos, y como ahogada en las estadísticas.
- **Agujeros en el mapa:** quienes van a pie los rodean, y un barco que está en un agujero puede moverse.
- **Volver a helarse:** mientras hiela, un agujero se cierra desde los bordes, más deprisa cuanto más fuerte es la helada: el de una bombarda, en más o menos un minuto y medio a -10 °C y en unos 13 minutos a -1 °C. Por encima de 0 °C sigue abierto; cuando el hielo se derrite, sus agujeros desaparecen con él. Un disparo a un agujero que se está helando vuelve a romper el hielo nuevo.
- **Se dibuja** como hielo roto: el borde sigue las placas del hielo, las placas de alrededor están hundidas e inclinadas, con grietas abiertas entre ellas, y en el agua oscura flotan témpanos ([calidad del hielo](../options/graphics/sky-weather.md#ice-quality)). Cuando un agujero se ha cerrado, su hielo nuevo se dibuja durante un tiempo más oscuro y más fino. Las partidas guardadas conservan los agujeros.

### Incendios forestales <!-- #wildfires -->

En una ola de calor o una sequía pueden declararse incendios forestales en terreno seco, por los edificios en llamas y por las flechas incendiarias, el fuego griego y los proyectiles incendiarios de trabuquete que caen. El fuego se propaga por la hierba, los campos y el suelo del bosque, no por la roca, la arena, la nieve, los caminos ni el agua. Las unidades a menos de 4,5 m de las llamas pierden un 4 % de sus puntos de vida por segundo; los edificios cercanos pueden incendiarse. Los árboles quemados quedan carbonizados; su madera sigue ahí. Con cualquier tiempo, un árbol alcanzado por un [rayo](#thunderstorms) también inicia un incendio, y arde al instante.

El fuego salta de un árbol a otro solo si este aún no ha ardido, durante más o menos el primer minuto del fuego de un árbol, y no mientras llueve. Los árboles que prenden a la vez se encienden uno tras otro, en unos 6 segundos. El suelo bajo un árbol en llamas sigue siendo peligroso unos 80 segundos, menos con lluvia, aunque la hierba de alrededor ya se haya consumido. Un bosque quemado no vuelve a arder, así que detiene el siguiente incendio como un cortafuegos. Pueden arder hasta 100 zonas de terreno a la vez. Los incendios arden bajos en la hierba abierta y altos bajo los árboles. Dejan el suelo ennegrecido; la mancha se borra en unos 15 minutos, y la nieve la tapa.

Con [viento](#wind), los incendios forestales son peores: se declaran más a menudo, se propagan más deprisa y más lejos, sobre todo a favor del viento, arden con más fuerza y se consumen antes, y prenden los edificios más a menudo. Con viento fuerte lanzan pavesas por delante del fuego.

### Lluvia y nieve sobre edificios en llamas <!-- #rain-and-snow-on-burning-buildings -->

- **La lluvia apaga los edificios en llamas.** El fuego se extingue solo bajo la lluvia: un edificio que arde por completo se apaga tras unos 2,5 minutos de lluvia, o más o menos un minuto de lluvia fuerte. La lluvia de una tormenta queda entre ambas. Las llamas menguan a medida que se apaga.
- **La nieve en el tejado frena un incendio.** Un edificio con el tejado cubierto del todo de nieve arde como mucho con la mitad de fuerza, y prende menos a menudo por culpa de sus vecinos (una casa, más o menos 1 vez de cada 20 en lugar de 1 de cada 5). El fuego derrite la nieve de su propio tejado, y la que cae lo vuelve a cubrir.

## Viento <!-- #wind -->

Con el [viento](../ui/frontend/skirmish/wind.md) de la sala activado (lo está al principio), sopla un viento sobre el mapa, igual para todos los jugadores. Funciona con o sin las estaciones, pero la mayoría de sus efectos las necesitan.

- **Su dirección** se fija en la sala o se elige al azar, casi siempre del oeste. Gira despacio, hasta 35 grados a cada lado, más deprisa en las tormentas, salvo que la sala la mantenga fija.
- **Su fuerza** sigue al tiempo o se fija en la sala. Aproximadamente: niebla 1 m/s, ola de calor 3, despejado 3,5, nieve 5, nublado 5,5, lluvia 7, aguanieve 7, sequía 7,5, chubascos 8, lluvia fuerte 10, tormenta 14, ventisca 17, temporal 19. Sube y baja despacio en torno a ese valor, con rachas.
- **Con un clima** ([el clima del mapa](climate.md)), el viento dominante es el que corresponde a la latitud: del nordeste hasta los 25° N (los alisios), del oeste-suroeste entre los 35° y los 63° N (los vientos del oeste) y del este-nordeste más allá de los 73° N (los vientos polares del este), con un cambio gradual entre ellos. Al sur del ecuador: del sureste, del oeste-noroeste y del este-sureste. La estación húmeda del monzón sopla del suroeste (del noroeste al sur del ecuador). Con la dirección al azar de la sala, cada episodio de tiempo trae su propio viento: casi siempre el dominante, de vez en cuando uno de cualquier parte y, en algunos climas, un segundo favorito (los vientos del este de Gran Bretaña e Islandia). La lluvia llega sobre todo con el viento dominante; los episodios despejados, de niebla y de calor vienen más a menudo de otros lados. Un viento suele mantenerse en el episodio siguiente mientras el tiempo siga siendo húmedo o seco. Un viento del lado contrario trae su propio aire: en un invierno oceánico, el del este es unos grados más frío que el del oeste. Una dirección elegida en la sala se respeta, aunque el paso de un frente la desvía durante un rato (más abajo).
- **Lo ventoso que es:** con un clima y la fuerza según el tiempo, el clima hace el viento más fuerte o más flojo: desde 0,6 veces en la selva tropical hasta 1,8 veces en un invierno subártico marítimo, y hasta una cuarta parte más junto al mar ([la tabla](climate.md#how-fast-the-weather-changes)).
- **Los frentes** lo hacen girar ([el tiempo en frentes](climate.md#weather-in-fronts)). Cuando la lluvia se retira tras un frente frío, el viento gira de 30 a 60 grados (en el sentido de las agujas del reloj en el norte, al revés en el sur) y sopla a ráfagas hasta la mitad más fuerte. Cuando entra la lluvia por delante de un frente cálido, gira de 20 a 40 grados en sentido contrario y arrecia un poco, de forma más constante. Una tormenta lo desvía hasta 30 grados a cada lado y trae rachas fuertes; un temporal lo hace girar de 15 a 35 grados. El giro se deshace en unos cuatro minutos; las rachas, en unos dos.
- **Los incendios forestales** se propagan con él (más arriba).
- **Sensación térmica:** el viento hace que el frío muerda más: unos 1,5 °C menos a 5 m/s, 3 °C a 11 m/s y casi 5 °C a 17 m/s. Las unidades a la intemperie se hielan antes, sobre todo en una ventisca. Con calor, el viento las refresca un poco. Los generales IA lo notan igual.
- **Los barcos** navegan más deprisa con el viento de popa y más despacio contra él, también sin las estaciones ([barcos](naval.md#sailing-and-the-wind)).
- **El aspecto:** las nubes, la lluvia y la nieve, el humo y las llamas, las olas del mar, los estandartes, los árboles y la hierba se mueven con él. Las olas crecen con la fuerza del viento y con el agua abierta que hay a barlovento (las de un lago se quedan pequeñas), se alargan con viento fuerte y corren hacia donde sopla; se forman en unos segundos, y el mar de una tormenta se calma despacio. Las olas rompen en las orillas a las que llegan. El [indicador de viento](../ui/hud/top-bar.md#wind-gauge) lo muestra.

Con **Efectos en la partida** desactivado en la sala, el viento solo se ve. Las mareas del mar están en la misma pestaña: [Mareas](tides.md).


### Los no muertos <!-- #the-undead -->

La legión de no muertos y la horda aullante no sienten ni frío ni calor, pero el barro las frena mucho más que a los vivos (hasta dejarlas en una cuarta parte de su velocidad), y el agua las ahoga el doble de rápido.

![Una ciudad en un invierno inclemente: nieve en los tejados, campos en barbecho y el río helado](shot:mech-weather-winter)

![Lluvia sobre un río desbordado; la barra superior muestra la temperatura y el tiempo](shot:mech-weather-flood)

> **wkbai.** Los generales IA conocen el tiempo: se resguardan del frío, guardan comida para el invierno, envían campesinos a apagar los fuegos de los rayos y sacan a sus unidades de las inundaciones y del hielo que se derrite.
