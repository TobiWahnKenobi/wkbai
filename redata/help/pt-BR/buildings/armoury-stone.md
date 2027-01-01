---
title: Arsenal
order: 10
translation-of: 48c1c23307fa
---

# Arsenal

<!-- gen:icon -->
![Arsenal](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 300 madeira, 50 ouro |
| Tempo de construção | 70 s |
| Solidez (estado da construção) | 800 |
| Custo de reparo | 300 madeira, 50 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O arsenal treina sapadores e produz máquinas de cerco (manganelas, bombardas, carroças explosivas e, no caminho imperial, elefantes de guerra). Ele exige um quartel.

## Efeito <!-- #what-it-does -->

- **Treina** sapadores e produz máquinas de cerco (veja a lista abaixo).
- **Pesquisa:** [mina explosiva](../upgrades/explosive-mine.md), que permite aos sapadores enterrar [minas explosivas](explosive-mine.md).
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.

## Defesa <!-- #defence -->

- **Solidez:** 800.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Quartel](barracks-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Sapador](../units/sapper.md), [Manganela](../units/mangonel.md), [Bombarda](../units/bombard.md), [Elefante de guerra imperial](../units/war-elephant.md), [Carroça explosiva](../units/explosive-cart.md)
- **Pesquisas aqui:** [Mina explosiva](../upgrades/explosive-mine.md)
- **Construir libera:** [Nau](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Localizar: sapador](../commands/sapper-locator.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Treine sapadores aqui para construir aríetes, torres de cerco e trabucos no campo de batalha.
- Máquinas de cerco paradas ao lado dele repõem a munição.
- Pesquise a [mina explosiva](../upgrades/explosive-mine.md) aqui.
