---
title: Entrenamiento e investigación
order: 65
translation-of: c2d4a624e5a9
---

# Entrenamiento e investigación <!-- #training-and-research -->

## Entrenar unidades <!-- #training-units -->

Selecciona un edificio y haz clic en el botón de una unidad en el panel de órdenes ([panel de órdenes](../ui/hud/command-panel.md)).

- **Se paga al hacer clic.** Cada clic pone una unidad más en la cola, detrás de las otras. Si cancelas una unidad de la cola (haz clic en su icono), se te devuelve el precio completo.
- **Estados del botón:**
  - iluminado: puedes entrenarla ahora mismo;
  - gris: aún no puedes pagarla, o has llegado a tu límite de población; se entrena en cuanto puedas;
  - atenuado: te falta un edificio o una investigación (la descripción emergente dice cuál), o tu [alineamiento](alignment.md) la excluye;
  - con un aviso: con ella tu ejército superaría tu suministro de comida ([comida y consumo](population-and-food.md)). Aun así puedes entrenarla.
- **Tiempo de entrenamiento.** Una unidad crece en su edificio hasta alcanzar todos sus puntos de vida, una cantidad fija en cada instante, así que una unidad grande tarda más que una pequeña. Lo muestra la barra de progreso del edificio.
- **El límite de población** detiene la cola mientras estés en él ([población](population-and-food.md#the-population-limit)).
- **Punto de reunión.** Con el edificio seleccionado, haz clic derecho en el suelo (o en un árbol, una granja, una mina o un muñeco de entrenamiento): las unidades nuevas van allí y empiezan esa tarea, si la hay.

## Investigar <!-- #research -->

Algunos edificios ofrecen **investigaciones** (también llamadas mejoras) en lugar de unidades. Una investigación se compra una sola vez por jugador y vale después para todas tus unidades, también para las que entrenes más tarde.

- Haz clic en su botón; el precio se paga al momento y la barra del edificio se llena, un paso por segundo, hasta que termina. Al completarse suena un gong.
- Si el edificio es destruido antes de que acabe la investigación, se puede volver a empezar en otro.
- La descripción emergente del botón muestra la investigación y lo que hace. Las páginas de [mejoras](../upgrades/index.md) las enumeran todas.

## Armas y armaduras <!-- #armour-and-weapons -->

La [herrería](../buildings/blacksmith.md) mejora las armas y armaduras de cada clase en tres niveles. Cada nivel multiplica el ataque o la armadura de la clase:

| Nivel | Multiplicador | Lo abre |
|---|---|---|
| 1 | ×1,15 | la propia herrería |
| 2 | ×1,3 | un [monasterio](../buildings/monastery.md), una [arboleda sagrada](../buildings/temple.md) o un [aserradero](../buildings/sawmill.md) |
| 3 | ×1,45 | la [universidad](../buildings/university.md) |

Las cuatro clases se investigan por separado:

| Clase | Armadura | Armas |
|---|---|---|
| Infantería pesada | [Armadura de escamas](../upgrades/heavy-infantry-scalemail.md), [Cota de malla](../upgrades/heavy-infantry-chainmail.md), [Armadura de placas](../upgrades/heavy-infantry-plate-armour.md) | [Acero de Damasco](../upgrades/heavy-infantry-damascene-blade.md), [Acero forjado en capas](../upgrades/heavy-infantry-pattern-welded-blade.md), [Acero templado](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| Infantería ligera | [Armadura de cuero](../upgrades/light-infantry-leather-armour.md), [Armadura de cuero endurecido](../upgrades/light-infantry-hardened-leather-armour.md), [Armadura de anillas](../upgrades/light-infantry-ringmail-armour.md) | [Armas con punta de hierro](../upgrades/light-infantry-iron-tipped-weapon.md), [Armas con punta de acero](../upgrades/light-infantry-steel-tipped-weapon.md), [Armas perforantes](../upgrades/light-infantry-armour-piercing-weapon.md) |
| Caballería pesada | [Barda de cuero](../upgrades/heavy-cavalry-leather-barding.md), [Barda de malla](../upgrades/heavy-cavalry-mail-barding.md), [Barda de placas](../upgrades/heavy-cavalry-plate-barding.md) | [Herraduras](../upgrades/horse-shoe.md), [Estribos](../upgrades/stirrup.md), [Caballos de guerra](../upgrades/warhorse.md) |
| Caballería ligera | [Gambesón acolchado](../upgrades/light-cavalry-quilted-hauberk.md), [Barda de malla](../upgrades/light-cavalry-mail-barding.md), [Barda de placas](../upgrades/light-cavalry-plate-barding.md) | [Armas con punta de hierro](../upgrades/light-cavalry-iron-tipped-weapon.md), [Armas con punta de acero](../upgrades/light-cavalry-steel-tipped-weapon.md), [Armas perforantes](../upgrades/light-cavalry-armour-piercing-weapon.md) |

Los multiplicadores se aplican en el cálculo del daño ([combate](combat.md#hand-to-hand-damage)): unas armas mejores aumentan el ataque antes de restar la armadura; una armadura mejor aumenta lo que se resta.

## Investigaciones económicas <!-- #economy-research -->

| Investigación | Dónde | Efecto |
|---|---|---|
| [Arado pesado](../upgrades/heavy-plough.md), [Arnés de caballo](../upgrades/horse-harness.md), [Rotación de cultivos](../upgrades/crop-rotation.md) | [Casa de los gremios](../buildings/guildhall-stone.md) | suministro de comida por granjero de 6, 10 y 15 ([comida](population-and-food.md#the-food-support)) |
| [Molino de viento avanzado](../upgrades/advanced-windmill.md), [Aserradero avanzado](../upgrades/advanced-sawmill.md) | [Universidad](../buildings/university.md) | la bonificación del molino pasa de ×2 a ×2,5 |
| [Visión compartida](../upgrades/reconnaissance.md) | [Puesto comercial](../buildings/trading-post.md) | tus aliados ven lo que ven tus unidades ([niebla de guerra](fog-of-war.md#allies)) |

![El panel de órdenes de una herrería con las investigaciones de armas y armaduras](shot:mech-research-blacksmith)
