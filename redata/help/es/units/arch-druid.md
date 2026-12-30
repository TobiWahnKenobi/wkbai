---
title: Archidruida
order: 10
translation-of: 7f581ea970e1
---

# Archidruida

<!-- gen:icon -->
![Archidruida](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 250 comida, 150 oro |
| Consumo de comida | 3 |
| Puntos de vida | 60 |
| Armadura | 5 (frente 2, costados 0, retaguardia 0) |
| Ataque cuerpo a cuerpo | 10 cada 2 s |
| Velocidad | 5 |
| Campo de visión | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El archidruida es el mago pagano de mayor rango y sale del [Templo de la Luna](../buildings/black-mass.md); cada jugador solo puede tener uno. Despierta elementales en los árboles, las rocas y el oro, convierte a los enemigos en árboles, los enreda, los maldice y endurece a tus tropas contra las flechas. Como combatiente vale poco: 60 puntos de vida, armadura 2 en el frente y un golpe de 10.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Templo de la Luna](../buildings/black-mass.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Solo bando pagano o neutral: el botón desaparece en cuanto construyes este edificio: [Iglesia](../buildings/church-stone.md) (la senda imperial).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Puede convertirse en, o hacer aparecer:** [Elemental de madera](wood-elemental.md), [Elemental de piedra](stone-elemental-large.md), [Elemental de oro](gold-elemental-large.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Despertar al elemental de madera](../commands/awaken-wood-elemental.md)
- [Despertar al elemental de piedra](../commands/awaken-stone-elemental.md)
- [Despertar al elemental de oro](../commands/awaken-gold-elemental.md)
- [Brote verde](../commands/greengrow.md)
- [Piel de corteza](../commands/barkskin.md)
- [Enredar](../commands/entangle.md)
- [Capturar](../commands/capture.md)
- [Alto](../commands/halt.md)
- [Crear un portal oscuro](../commands/dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Quemar al infiel](../commands/burn-unbeliever.md)
- [Reparar (suma sacerdotisa)](../commands/high-priestess-repair.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Maldecir](../commands/curse.md)
- [Atacar](../commands/attack.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Sus hechizos gastan una barra de carga de 200 que empieza vacía y se llena sola a razón de alrededor de 1 punto por segundo, así que tarda unos 190 s en llenarse del todo. Los carros de suministros no la llenan. Los hechizos alcanzan 70 m. Cada elemental suyo que siga vivo frena la barra: uno de madera, en una cuarta parte; uno de piedra, en un tercio; uno de oro, en la mitad. Con 4 elementales de madera o 2 de oro se detiene.

- **[Despertar al elemental de madera](../commands/awaken-wood-elemental.md):** 75 de carga, sobre cualquier árbol. El árbol encoge durante 15 s y se convierte en un [elemental de madera](wood-elemental.md): 200 puntos de vida, golpes de 40, armadura 15 por todos lados, velocidad 5. No necesita ningún edificio.
- **[Despertar al elemental de piedra](../commands/awaken-stone-elemental.md) / [Despertar al elemental de oro](../commands/awaken-gold-elemental.md):** sobre un afloramiento de roca o un yacimiento de oro, que se consume. Cuesta tanto como la piedra o el oro que quede en él, de modo que un yacimiento lleno, de 200, exige la barra llena. Cuanto mayor es el yacimiento, mayor es el elemental: con uno lleno tiene 500 puntos de vida y golpes de 100. Necesita un [Arcanum](../buildings/arcanum.md).
- **[Brote verde](../commands/greengrow.md):** 100 de carga, 35 m. Convierte en árboles a una unidad enemiga y hasta a 3 de sus compañeros a menos de 7 m. Necesita [El Hombre de mimbre](../buildings/wickerman.md). El demonio araña, el gusano de la muerte, el Behemot, Abadón y el propio druida son inmunes.
- **[Enredar](../commands/entangle.md):** 70 m. Las unidades enemigas a menos de 20 m del objetivo se quedan clavadas en el sitio y pierden 4 puntos de vida cada 3 s. Las que entran después en la zona también quedan atrapadas. Dura 30 s; las unidades que salen vuelven a moverse.
- **[Piel de corteza](../commands/barkskin.md):** sobre una unidad tuya a menos de 70 m y las que tenga al lado, a menos de 20 m. Durante 20 s las flechas y las jabalinas solo les hacen una cuarta parte de su daño. Cuesta 5 de carga por unidad, pero para lanzarlo hacen falta 150 en la barra. Cada unidad solo puede recibirlo una vez por partida.
- **[Maldecir](../commands/curse.md):** 45 de carga. El objetivo y sus 7 compañeros más próximos a menos de 10 m hacen la mitad de daño, cuerpo a cuerpo y con proyectiles, durante 30 s. También anula una bendición.
- **[Crear un portal oscuro](../commands/dark-portal.md):** 60 de carga. Abre 10 m delante de él un paso hasta un campesino poseído tuyo (de poseerlos se encarga el [súcubo](succubus.md)), que se convierte en la salida. Permanece abierto unos 120 s, o hasta que lo hayan cruzado unidades que sumen 1200 puntos de vida. Necesita un [Arcanum](../buildings/arcanum.md).
- **[Quemar al infiel](../commands/burn-unbeliever.md):** se acerca a un campesino que predica la herejía y lo quema.
- **Hechizos fallidos:** las maldiciones, los enredos, las posesiones y las invocaciones del enemigo contra unidades a menos de 50 m de él fallan.

Cuando el druida muere, sus elementales vuelven a lo que eran: los de madera, árboles; los de piedra y oro, montoncitos de piedra u oro.

## Fuerte contra <!-- #strong-against -->

- **Ejércitos numerosos.** Enredar y Brote verde afectan a grupos, y Maldecir reduce a la mitad el daño de todo un bloque.
- **Máquinas de asedio y tropas lentas**, que no pueden salir del enredo; el juego lo considera eficaz contra las máquinas de asedio.
- **Arqueros**, gracias a la Piel de corteza en tus propias tropas y a su propia armadura contra flechas: una flecha solo le hace unos 2 de daño.

## Débil contra <!-- #weak-against -->

- **Todo lo que llegue hasta él.** 60 puntos de vida y armadura 2: un caballero le hace 27 por golpe y la bala de un mosquetero, 18.
- **Mosqueteros y caballería**: las balas ignoran su armadura contra flechas, y los jinetes llegan hasta él antes que sus hechizos.
- **Clérigos enemigos.** Un [sacerdote](priest.md), un [obispo](bishop.md), una Pieza del rey, una iglesia o un templo a menos de 50 m de su objetivo hacen fallar Maldecir y Enredar, y la carga se pierde. Un [inquisidor](inquisitor.md) le hace el doble de daño con el fuego sagrado y puede exorcizarlo.

## Consejos <!-- #tips -->

- Solo puedes tener uno: mantenlo detrás de tu línea y fuera del alcance de los mosqueteros.
- Despierta pronto un elemental de madera; es el más barato y no necesita investigación.
- Enreda al enemigo y después acribíllalo o carga contra él mientras está inmóvil.
- Brote verde y los hechizos de piedra, oro y portal necesitan edificios opuestos ([El Hombre de mimbre](../buildings/wickerman.md) excluye el [Arcanum](../buildings/arcanum.md), y al revés): elige tu senda.
