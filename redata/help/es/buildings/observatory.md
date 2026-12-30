---
title: Observatorio
order: 10
translation-of: 45328e26ec7a
---

# Observatorio

<!-- gen:icon -->
![Observatorio](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 300 oro |
| Tiempo de construcción | 140 s |
| Solidez (estado del edificio) | 1000 |
| Coste de reparación | 300 madera, 300 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El observatorio ve lejos y proyecta grandes obras: investiga el [trabuquete](../upgrades/trebuchet.md) y el [catalejo](../upgrades/telescope.md), y puede crear puestos de observación que descubren tierras distantes. Convierte tu torreón en el castillo renacentista y da acceso a muchos edificios y unidades tardíos.

## Efecto <!-- #what-it-does -->

- **Investigación:** el [trabuquete](../upgrades/trebuchet.md) y el [catalejo](../upgrades/telescope.md).
- **Puestos de observación:** su carga sube 2 cada 1,9 segundos, hasta 100 (unos 95 segundos). Cuando está llena, el botón del puesto de observación te deja elegir cualquier punto del mapa: ves unos 40 m a la redonda durante unos 20 segundos, cada vez menos. Después la carga vuelve a empezar. No puede hacerlo mientras investiga.
- **Castillo renacentista:** al terminarlo, tu torreón se convierte en el castillo renacentista.

## Defensa <!-- #defence -->

- **Solidez:** 1000.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aserradero](sawmill.md) o construir: [Molino de viento](windmill.md)
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Investigaciones aquí:** [Trabuquete](../upgrades/trebuchet.md), [Catalejo](../upgrades/telescope.md)
- **Construirlo desbloquea:** [Carreta explosiva](../units/explosive-cart.md), [Arcanum](arcanum.md), [Banco](bank.md), [Scriptorium](scriptorium.md), [Universidad](university.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- [Construir](../commands/build.md)
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Echa un vistazo a la ciudad enemiga antes de atacar: un [puesto de observación](observation-point.md) muestra lo que hay allí.
- Con un observatorio obtienes acceso al banco, la universidad, el Scriptorium (con una catedral) y el Arcanum (con un templo de la Luna).
