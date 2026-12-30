---
title: Obispo
order: 10
translation-of: 6d7cf7e31c67
---

# Obispo

<!-- gen:icon -->
![Obispo](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 200 comida, 50 oro |
| Consumo de comida | 5 |
| Puntos de vida | 100 |
| Armadura | 5 (frente 5, costados 3,75, retaguardia 0,5) |
| Ataque cuerpo a cuerpo | 20 cada 2 s |
| Velocidad | 4 |
| Campo de visión | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El obispo es el clérigo imperial de mayor rango y sale de la [catedral](../buildings/cathedral-stone.md). Invoca los Actos de Dios: visiones, ceguera, peste, invierno, rayos, la Ira del Cielo, terremotos y la estrella fugaz Ajenjo. Tiene 100 puntos de vida, armadura 5 en el frente, un golpe de 20 y armadura contra flechas.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Catedral](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Catedral](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Visiones](../commands/inflict-vision.md)
- [Infligir ceguera](../commands/inflict-blindness.md)
- [Propagar la peste](../commands/inflict-plague.md)
- [Desatar el Fimbulvetr](../commands/inflict-fimblewinter.md)
- [Lanzar rayo](../commands/inflict-lightning.md)
- [Desatar la Ira del Cielo](../commands/inflict-firestorm.md)
- [Provocar terremoto](../commands/inflict-earthquake.md)
- [Invocar el Ajenjo](../commands/inflict-wormwood.md)
- [Alto](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Rezar](../commands/pray-at-church.md)
- [Rezar por la virtud](../commands/pray-for-righteousness.md)
- [Guarnecer](../commands/garrison.md)
- [Reponer munición](../commands/resupply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

**De dónde sale el poder.** Los Actos de Dios no gastan la carga del obispo, sino la de tus catedrales (las de tus aliados también cuentan); cada acto las vacía todas. Cada catedral guarda 100 al principio, 400 con [Cruzada](../upgrades/crusade.md), 1000 con [Caza de brujas](../upgrades/malleus-maleficarum.md) y 1200 cuando terminas una [Estatua del Arcángel](../buildings/michael-statue.md). Después de Cruzada, cada catedral se llena sola a razón de unos 0,7 por segundo. **[Rezar por la virtud](../commands/pray-for-righteousness.md)** en una catedral añade alrededor de 0,5 por segundo y obispo, también antes de Cruzada. Los Actos de Dios alcanzan 100 m (la ceguera, 200 m).

- **[Visiones](../commands/inflict-vision.md):** 100. Te muestra todas las unidades militares del dueño del objetivo.
- **[Infligir ceguera](../commands/inflict-blindness.md):** 400, después de Cruzada. Las unidades y los edificios a menos de 5 m del objetivo no ven nada durante 45 s.
- **[Propagar la peste](../commands/inflict-plague.md):** 300, después de Cruzada. El objetivo y hasta 13 unidades a menos de 20 m pierden 5–15 puntos de vida cada 3 s durante 30 s. También puede afectar a tus propias unidades.
- **[Desatar el Fimbulvetr](../commands/inflict-fimblewinter.md):** 300, después de Caza de brujas. Todas las unidades a menos de 30 m, sean del bando que sean, quedan congeladas en el sitio durante 60 s.
- **[Lanzar rayo](../commands/inflict-lightning.md):** 700, necesita la estatua. La unidad alcanzada pierde 400 puntos de vida; las que estén a menos de 12 m pierden hasta 480, más cuanto más cerca estén. Un edificio alcanzado se incendia.
- **[Desatar la Ira del Cielo](../commands/inflict-firestorm.md):** 1000, después de Caza de brujas. Durante 16 s, todas las unidades a menos de 30 m pierden 8 puntos de vida cada 2 s (64 en total), y los edificios a menos de 20 m pueden incendiarse.
- **[Provocar terremoto](../commands/inflict-earthquake.md):** 900, después de Caza de brujas. Todas las unidades y todos los edificios a menos de 50 m pierden 30–120 puntos de vida y 200–420 de solidez.
- **[Invocar el Ajenjo](../commands/inflict-wormwood.md):** 1000, necesita la estatua. Una estrella fugaz cae cerca del objetivo: los edificios a menos de 20 m quedan destrozados, las unidades a menos de 10 m pierden unos 250 puntos de vida y todas las que estén a menos de 30 m pierden una parte al azar de sus puntos de vida, que puede llegar a ser todos.
- **[Rezar](../commands/pray-at-church.md):** en una iglesia; los campesinos que van allí al culto vuelven con más (devoción 3).
- **Hechizos fallidos:** las maldiciones, los enredos y las posesiones del enemigo contra unidades a menos de 50 m de él fallan.

> **wkbai.** El rayo solo araña un edificio (6 % de su solidez), pero sigue prendiéndole fuego; en el juego original le quitaba 350 fijos.

## Fuerte contra <!-- #strong-against -->

- **Ejércitos numerosos y ciudades.** El terremoto, el Ajenjo, la peste y la Ira del Cielo alcanzan todo lo que haya en un amplio círculo, a través de la armadura.
- **Arqueros**: con su armadura contra flechas y su armadura frontal de 5, una flecha no le hace nada de frente. El juego lo considera eficaz contra los arqueros y las máquinas de asedio.

## Débil contra <!-- #weak-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Caballería y mosqueteros.** Un caballero le hace 24 por golpe y una bala 15; tiene 100 puntos de vida.
- **El tiempo.** Los grandes actos exigen investigación, una estatua y mucho rezo.
- **Las refriegas apretadas**: la peste, el Fimbulvetr, el rayo, el terremoto y el Ajenjo también dañan a tus propias unidades en la zona.

## Consejos <!-- #tips -->

- Ten a uno o dos obispos rezando en una catedral toda la partida; eso es lo que llena la reserva.
- Golpea antes de que choquen los ejércitos, mientras en la zona solo esté el enemigo.
- Mantén a los obispos muy por detrás de la línea: 100 puntos de vida no duran nada.
