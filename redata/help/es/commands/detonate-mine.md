---
title: Mina explosiva
order: 10
translation-of: 01e0bf5c06d0
---

# Mina explosiva

<!-- gen:icon -->
![Mina explosiva](game:interface/icons/SIC_Detonate.tga)
<!-- /gen:icon -->

## Función <!-- #role -->

Hace estallar la [mina explosiva](../buildings/explosive-mine.md) que ha colocado tu [zapador](../units/sapper.md).

## Funcionamiento <!-- #how-it-works -->

- **Botón:** aparece cuando la mina del zapador está colocada. Cada zapador tiene una sola mina a la vez.
- **Qué ocurre:** el zapador enciende una mecha. Al cabo de 1 segundo aparece una mecha encendida 2 m por delante de él y corre por el suelo hasta la mina. Si se detiene a menos de 10 m de la mina, esta explota.
- **Daño:** a todas las unidades y todos los edificios a menos de 30 m, también a los tuyos y a los de tus aliados. Cuanto más cerca, más fuerte: junto a la mina, unos 480 de daño a las unidades y 300 a los edificios, que bajan hasta nada a los 30 m.
- **Visión:** la explosión ilumina 40 m a su alrededor durante 5 segundos.
- **Fallo:** si la mecha no puede llegar a menos de 10 m de la mina, se apaga y el botón vuelve a aparecer.
- **Después:** el zapador puede colocar otra mina.
- **Contramedida:** un zapador enemigo puede [desactivar la mina](defuse-mine.md) antes. Si la mina desaparece mientras corre la mecha, esta también se apaga.

## Disponible en <!-- #offered-by -->

<!-- gen:trained -->
- **Disponible en:** [Zapador](../units/sapper.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponible siempre que lo esté la unidad o el edificio.
<!-- /gen:needs -->

## Consejos <!-- #tips -->

- Mantén al zapador y a tus propias tropas a más de 30 m de la mina cuando la hagas estallar.
