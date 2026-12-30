---
title: Súcubo
order: 10
translation-of: 80f8b0ba334f
---

# Súcubo

<!-- gen:icon -->
![Súcubo](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 50 oro |
| Consumo de comida | 2 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 15 cada 2 s |
| Velocidad | 3,6 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El súcubo es una criatura tentadora pagana del [círculo de piedras](../buildings/henge.md), por 100 de comida y 50 de oro. Va disfrazado de campesina, te consigue soldados del enemigo, los enloquece de furia y convierte a los campesinos en herejes. Tiene 100 puntos de vida y un golpe de 15, y no aparece en el minimapa.

## Habilidades <!-- #abilities -->

- **Carga:** sus hechizos usan una barra de carga de 60, que recupera alrededor de 1 punto por segundo. Todos tienen un alcance de 50 m y surten efecto 4 segundos después de lanzarlos.
- **[Hechizar](../commands/charm.md)** (45 de carga): un soldado enemigo pasa a ser tuyo para siempre. Se puede hechizar a casi todas las tropas, incluidos los caballeros; no a las unidades sagradas, los clérigos, el Arcángel, los elementales, los súcubos ni la legión de no muertos.
- **[Furia berserker](../commands/make-baresark.md)** (60 de carga): hasta cuatro soldados cercanos a él, empezando por los más próximos al objetivo, enloquecen de furia durante 50 segundos. Su dueño pierde el control sobre ellos y atacan a todas las unidades de su alrededor, amigas o enemigas, con una cuarta parte más de puntos de vida, daño y velocidad de ataque, pero una cuarta parte menos de armadura. Después vuelven con su dueño. Puede afectar a soldados de cualquier bando, así que mantén lejos a tus tropas. Los campesinos no pueden caer en esta furia.
- **[Poseer](../commands/possess.md)** (requiere la barra llena): un campesino enemigo pasa a ser tuyo, disfrazado de campesino. Puede [difundir la herejía](../commands/become-heretic.md): los campesinos enemigos a menos de 50 m dejan de trabajar y se arrodillan a su alrededor hasta que un sacerdote lo quema.
- **[Profanar](../commands/desecrate.md):** junto a una [catedral](../buildings/cathedral-stone.md) enemiga, agota la carga que esta acumula para los Actos de Dios.
- **Disfraz:** lo desenmascara cualquier [sacerdote](priest.md), obispo, inquisidor, suma sacerdotisa, archidruida o espía enemigo que lo vea; vuelve a disfrazarse cuando ninguno de ellos puede verlo.
- **Los hechizos fallan** con objetivos que estén a menos de 50 m de las unidades sagradas o los templos de su propio bando (sacerdotes, monjes, guerreros santos, archidruidas, iglesias, catedrales, monasterios y similares). La carga se gasta igualmente.

## Fuerte contra <!-- #strong-against -->

- **Soldados enemigos caros**, a los que hechiza uno por uno desde 50 m.
- **Tropas enemigas concentradas**, a las que una furia berserker enfrenta entre sí.
- **La economía enemiga**, mediante campesinos poseídos y herejía.

## Débil contra <!-- #weak-against -->

- **Clérigos**, que lo desenmascaran y hacen fallar sus hechizos; un exorcismo le hace 100, toda la vida de un súcubo.
- **Cualquier soldado que llegue hasta él:** tiene 100 puntos de vida y armadura 5.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Círculo de piedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Profanar](../commands/desecrate.md)
- [Alto](../commands/halt.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Furia berserker](../commands/make-baresark.md)
- [Poseer](../commands/possess.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Hechizar](../commands/charm.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- [Hechiza](../commands/charm.md) a las mejores unidades del enemigo, lejos de sus sacerdotes e iglesias.
- Lanza [Furia berserker](../commands/make-baresark.md) en medio de un ejército enemigo, con tus hombres bien apartados.
- Posee a campesinos de las afueras de la ciudad enemiga y ponlos a predicar.
- Para detener a un súcubo, lleva un sacerdote con tu ejército: no puede ocultarse de él, y cerca de él sus hechizos fallan.
