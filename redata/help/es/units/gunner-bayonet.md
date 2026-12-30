---
title: Mosquetero con bayoneta
order: 10
translation-of: a1362943de18
---

# Mosquetero con bayoneta

<!-- gen:icon -->
![Mosquetero con bayoneta](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 100 comida, 15 oro |
| Consumo de comida | 1 |
| Puntos de vida | 80 |
| Armadura | 6 (frente 10, costados 5, retaguardia 2) |
| Ataque cuerpo a cuerpo | 35 cada 3 s |
| Daño a edificios | 1 por proyectil |
| Velocidad | 4,5 |
| Campo de visión | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

Tras la investigación [Bayoneta](../upgrades/upgrade-to-bayonet.md) (en el [scriptorium](../buildings/scriptorium.md) o en la [universidad](../buildings/university.md), 180 s), todos los [mosqueteros](gunner.md) pasan a ser mosqueteros con bayoneta. Dispara como un mosquetero, pero tiene 80 puntos de vida en vez de 50 y armadura 5 en el frente. Con la bayoneta calada se convierte en infantería pesada: no puede disparar, pero lucha cuerpo a cuerpo con un golpe de 35 cada 3 segundos y armadura 10 en el frente.

## Se entrena en / lo construye <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Se entrena en:** [Cuartel](../buildings/barracks-stone.md)
- **Procede de:** [Mosquetero](gunner.md), [Bayoneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bayoneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: no desbloquea ningún edificio, unidad ni investigación.
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Tomar la carreta](../commands/take-cart.md)
- [Unirse a la formación](../commands/join-formation.md)
- [Alto](../commands/halt.md)
- [Atacar a discreción](../commands/aggression.md)
- [Mantener la posición](../commands/passivity.md)
- [Entrar en el Portal oscuro](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar](../commands/attack.md)
- [Guarnecer](../commands/garrison.md)
- [Convertir tropas en campesinos](../commands/military-unit-convert-to-peasant.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Quitar la bayoneta](../commands/convert-to-gunner.md)
- [Entrenarse](../commands/train.md)
- [Subir por la torre de asedio](../commands/scale-siege-tower.md)
- [Reponer munición](../commands/resupply.md)
- [Proteger a la siguiente unidad seleccionada](../commands/guard.md)
- [Huir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [No disparar](../commands/hold-fire.md)
- [Disparar a discreción](../commands/fire-at-will.md)
- [Mantener la posición (formación)](../commands/hold-ground.md)
- [Hostigar](../commands/skirmish-mode.md)
- [Fuego (bala)](../commands/fire-bullet.md)
- [Calar la bayoneta](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Mosquete (sin bayoneta):** [Fuego (bala)](../commands/fire-bullet.md), 20 de daño más o menos cada 4 s, alcance 70 m, 16 disparos; necesita una línea de visión despejada. Las balas atraviesan la armadura contra flechas.
- **[Calar la bayoneta](../commands/convert-to-bayonet.md):** desde ese momento lucha como infantería pesada y ya no puede disparar.
- **[Quitar la bayoneta](../commands/convert-to-gunner.md):** la retira para volver a disparar.
- Cada cambio dura lo mismo que la animación de carga del soldado.

## Fuerte contra <!-- #strong-against -->

Las cifras de daño de abajo son por golpe o por disparo, antes de las bonificaciones por investigación, experiencia, altura y formación: el ataque menos la armadura del lado alcanzado (consulta [Combate](../mechanics/combat.md)).

- **Caballería pesada, con la bayoneta calada.** 23 por golpe al frente de un caballero, y el caballero solo le devuelve 19. El juego lo considera eficaz contra la caballería pesada, y la caballería pesada que lo golpea de frente cuando está en formación se aparta.
- **Máquinas de asedio y clérigos, con el mosquete**, como el mosquetero normal: 15 por bala donde las flechas no hacen nada.

## Débil contra <!-- #weak-against -->

- **Proyectiles, con la bayoneta calada.** Ya no puede devolver los disparos; el juego considera eficaces contra él a los arqueros y a los arqueros a caballo.
- **Caballería ligera**: los lanzadores de jabalina y los arqueros a caballo guardan la distancia.
- **Verdadera infantería pesada en un cuerpo a cuerpo largo**: un [hombre de armas](pikeman.md) le hace 25 por golpe.

## Consejos <!-- #tips -->

- Dispara mientras el enemigo se acerca y cala las bayonetas cuando la caballería se eche encima, en vez de dejar que arrolle a los mosqueteros.
- Quita las bayonetas en cuanto se vaya la caballería: las balas de un mosquetero valen más que su hoja.
