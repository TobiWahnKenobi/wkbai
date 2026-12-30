---
title: La campaña Kingmaker
order: 200
translation-of: fc7443968517
---

# La campaña Kingmaker <!-- #the-kingmaker-campaign -->

La campaña es la conquista de las tierras de Orbis, provincia a provincia. Cada provincia es una batalla en su propio mapa contra uno o varios generales IA. Lo que ganas en una provincia te lo llevas a la siguiente. Las pantallas se describen en [las pantallas de campaña](help:ui/frontend/campaign).

## Empezar una campaña <!-- #starting-a-campaign -->

- **Nueva campaña:** ponle un nombre. Puedes fijar cómo empieza: la comida, los materiales y el oro iniciales, y hasta 3 **avances** de cada clase: paganos, imperiales y renacentistas. Una campaña nueva empieza con la historia y con Angland elegida.
- **Cargar campaña:** continúa una guardada. Cada campaña conserva sus provincias conquistadas, lo que se lleva de una a otra y su propia semilla aleatoria.

## El mapa <!-- #the-map -->

- **Dónde puedes atacar:** al principio, solo la provincia inicial; después, cualquier provincia vecina de una tuya. Esas llevan el marcador de objetivo.
- **Las provincias conquistadas** se muestran con los colores de su región. Puedes volver a jugar una, pero no da la recompensa por segunda vez.
- **El panel** muestra la provincia que está bajo el ratón (o la elegida): sus generales IA y sus categorías, lo que ganas al conquistarla y su historia.
- **Los generales** que encuentras se reparten según la semilla de la campaña: los de la historia, en sus provincias; los demás, por categoría (Recluta, Veterano, Élite; [jugadores IA](ai-opponents.md)).

## Jugar una provincia <!-- #playing-a-province -->

- Empiezas en la posición 1 con lo que trae tu campaña: su **comida, sus materiales y su oro**, su **límite de población** y sus **avances**.
- **Angland**, la primera provincia, fija su propio inicio la primera vez que la juegas: 600 de comida, 600 de materiales, 300 de oro y un límite de población de 100. Tus avances se conservan.
- **Los avances** deciden qué edificios puedes construir: un edificio necesita suficientes avances de su clase ([alineamiento](alignment.md#in-the-campaign)).
- **Cada provincia tiene sus propios objetivos** y escenas de la historia. Las instrucciones aparecen en una ventana al empezar; los objetivos de la misión (O, o el botón de la barra superior) dicen lo que hay que hacer, y un anillo dorado en el minimapa puede indicar dónde.
- La niebla de guerra está siempre activada. El día y la noche, las estaciones y el tiempo de wkbai están desactivados.
- **Si pierdes**, vuelves al menú principal; la provincia sigue sin conquistar y puedes intentarlo de nuevo.

## Botín de guerra <!-- #spoils-of-war -->

Ganar una provincia la conquista y te da su recompensa. Las recompensas suelen ser:

- un **límite de población** mayor (+20 o +40 en la mayoría de las provincias);
- un **avance** (pagano, imperial o renacentista);
- **comida** o **materiales** adicionales (+50 o +100) para las provincias siguientes.

Las reservas que tengas al terminar una provincia no se conservan; lo que pasa a la siguiente es el registro de la propia campaña, que aumenta con cada recompensa.

![El mapa de la campaña con provincias conquistadas y los siguientes objetivos](shot:mech-campaign-map)

## Otras campañas <!-- #other-campaigns -->

Kingmaker se lee del archivo de campaña del original al cargarla y se juega como siempre. Un mod puede traer otras campañas, o cambiar Kingmaker, con archivos `campaign.json`: un mapa de conquista como el de Kingmaker, capítulos en orden o una campaña ramificada cuya siguiente misión depende de cómo ganaste la anterior. Cómo se hacen se explica en [crear campañas y misiones](campaigns-and-missions.md).

> **wkbai.** Las campañas se guardan en archivos propios de wkbai; los perfiles `.usr` del original no se pueden cargar. El mapa de cada provincia está además en la lista de escaramuza desde el principio.
