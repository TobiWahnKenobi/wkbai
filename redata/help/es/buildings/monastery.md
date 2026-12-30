---
title: Monasterio
order: 10
translation-of: f9a4b5e06b02
---

# Monasterio

<!-- gen:icon -->
![Monasterio](game:interface/icons/buildings/monastery.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastery
```

<!-- facts:static -->
| | |
|---|---|
| Coste | 300 madera, 50 oro |
| Tiempo de construcción | 60 s |
| Solidez (estado del edificio) | 500 |
| Coste de reparación | 300 madera, 50 oro |
| Campo de visión | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Función <!-- #role -->

El monasterio entrena monjes, investiga la [caballería andante](../upgrades/chivalry.md) (hombres de armas y caballeros) y se puede ampliar a santo capítulo. Convierte tu casa señorial en el torreón imperial.

## Efecto <!-- #what-it-does -->

- **Su propio monje.** El monasterio viene con un monje que cura a tus heridos y a los de tus aliados a menos de 50 m. Si se acercan enemigos a menos de 50 m, entra y suena la campana; vuelve a salir cuando se han ido. Al seleccionar el monasterio se ven los 50 m.
- **Entrena** monjes; investiga la [caballería andante](../upgrades/chivalry.md).
- **Torreón imperial:** al terminarlo, tu casa señorial se convierte en el torreón imperial.
- **Santo capítulo:** la [mejora a santo capítulo](../upgrades/upgrade-holy-chapter.md) lo convierte en un [santo capítulo](holy-chapter.md).

## Defensa <!-- #defence -->

- **Solidez:** 500.
- **Qué le hace daño:** los soldados apenas le hacen mella (0,1 por golpe). Del trabajo se encargan las máquinas de asedio, los zapadores y el fuego ([asedio](../mechanics/siege.md#structural-damage)).
- **Fuego:** cada flecha incendiaria que acierta tiene un 2,5 % de probabilidad de prenderle fuego. Si nadie hace nada, el fuego crece hasta que el edificio queda reducido a cenizas, y puede saltar a otros edificios a menos de 25 m. Envía campesinos a [apagar el fuego](../commands/extinguish.md).
- **Reparación:** los campesinos pueden [reparar](../commands/repair.md) el edificio y van pagando a medida que avanzan ([solidez y reparación](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Lo construye <!-- #built-by -->

<!-- gen:trained -->
- **Lo construye:** [Campesino](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Iglesia](church-stone.md)
- Solo bando imperial o neutral: el botón desaparece en cuanto construyes este edificio: [Árbol de mayo](maypole.md) (la senda pagana).
<!-- /gen:needs -->

## Lleva a <!-- #leads-to -->

<!-- gen:leads -->
- **Entrena:** [Monje](../units/monk.md)
- **Investigaciones aquí:** [Caballería andante](../upgrades/chivalry.md), [Mejora a santo capítulo](../upgrades/upgrade-holy-chapter.md)
- **Construirlo desbloquea:** [Monje](../units/monk.md), [Catedral](cathedral-stone.md), [Fuerte (investigación)](../upgrades/fort-wood.md), [Caballería pesada: Barda de malla](../upgrades/heavy-cavalry-mail-barding.md), [Infantería pesada: Cota de malla](../upgrades/heavy-infantry-chainmail.md), [Infantería pesada: Acero forjado en capas](../upgrades/heavy-infantry-pattern-welded-blade.md), [Caballería ligera: Barda de malla](../upgrades/light-cavalry-mail-barding.md), [Caballería ligera: Armas con punta de acero](../upgrades/light-cavalry-steel-tipped-weapon.md), [Infantería ligera: Armadura de cuero endurecido](../upgrades/light-infantry-hardened-leather-armour.md), [Mejora a muro almenado](../upgrades/unaligned-wall-to-technological-wall.md)
- **Al terminarlo se convierte en, o hace aparecer:** [Monje](../units/monk.md)
<!-- /gen:leads -->

## Órdenes <!-- #commands -->

<!-- gen:commands -->
- Ninguna propia.
<!-- /gen:commands -->

## Consejos <!-- #tips -->

- Investiga pronto la caballería andante si quieres hombres de armas y caballeros.
- Constrúyelo donde se repliega tu ejército: las tropas heridas que estén cerca se curan.
- Da acceso a la catedral.
