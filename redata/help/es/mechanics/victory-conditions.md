---
title: Victoria y derrota
order: 190
translation-of: a5177036a651
---

# Victoria y derrota <!-- #victory-and-defeat -->

## Modo estándar <!-- #standard-mode -->

- **Pierdes** cuando es destruida tu última casa señorial, torreón, castillo o palacio. Entonces cae todo lo demás que tienes: tus unidades desaparecen y tus edificios se derrumban. También pierdes si no te queda nada en absoluto.
- **Ganas** cuando eres el último jugador en pie, o cuando todos los que quedan son aliados tuyos: los aliados ganan juntos.
- A los jugadores derrotados se les avisa con un mensaje; puedes quedarte a ver el resto de la partida, sin la niebla ([niebla de guerra](fog-of-war.md#settings)), o salir.

### Pieza del rey <!-- #king-piece -->

Con **Pieza del rey** activada en la sala, cada jugador tiene además un **rey**, que al empezar está delante de la casa señorial. Tiene el aspecto del señor de su bando y cambia con tu [alineamiento](alignment.md).

- **Pierdes** cuando matan a tu rey o cuando es destruida la residencia que él ha elegido como sede. Cambia de sede al entrar en otra de tus residencias.
- Mantenlo a salvo: ponlo de guarnición, protégelo y no lo mandes a la guerra.

## Modo Valhalla <!-- #valhalla-mode -->

Una batalla sin economía: ejércitos comprados antes de la partida luchan por banderas.

- **El ejército:** en la pestaña *Alistar ejércitos* de la sala, cada jugador gasta **Puntos de recursos** (2500 de forma predeterminada) en compañías de su alineamiento ([Alistar ejércitos](help:ui/frontend/skirmish/army)). Al empezar se retira todo menos tu casa señorial, y tus compañías se reúnen alrededor y forman en columna.
- **Comida:** empiezas con la *Comida del modo Valhalla* (20 000 de forma predeterminada) para el consumo de tu ejército; no hay granjas que produzcan más.
- **Vidas:** si se fija *Vidas por unidad*, un soldado caído vuelve como refuerzo en los puntos de reunión de tu casa señorial mientras le queden vidas. Con *Infinitas* (lo predeterminado) vuelven todos.
- **Banderas:** el mapa tiene banderas que se pueden capturar (4 de forma predeterminada). [Captura](../commands/capture.md) una acercándole una unidad. Cada bandera que tienes suma cada segundo sus puntos de victoria a tu marcador.
- **Ganas** al alcanzar el **Límite de puntos de victoria** (10 000 de forma predeterminada), o si el tuyo es el último ejército en pie (junto con tus aliados).

Las reglas de las banderas son los scripts «King of the Hill» de los datos del juego.

> **wkbai.** El script original le decía al jugador que alcanzaba el límite de puntos de victoria que había perdido, y al perdedor que había ganado. El parche de wkbai da la victoria al jugador correcto.

## La campaña <!-- #the-campaign -->

Cada provincia de la [campaña Kingmaker](campaign.md) tiene sus propios objetivos, que se dan al principio y en los objetivos de la misión (O). Si ganas, conquistas la provincia; si pierdes, vuelves al menú principal sin haber ganado nada.

![El mensaje de victoria tras caer la última casa señorial enemiga](shot:mech-victory-message)
