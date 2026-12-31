---
title: Templo da Lua
order: 10
translation-of: 33b52d1b0bfd
---

# Templo da Lua

<!-- gen:icon -->
![Templo da Lua](game:interface/icons/buildings/blackmass.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Black Mass
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 800 madeira, 200 ouro |
| Tempo de construção | 80 s |
| Solidez (estado da construção) | 1000 |
| Custo de reparo | 800 madeira, 200 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O Templo da Lua treina arquidruidas e pesquisa [Invocar os fomorianos](../upgrades/sacrifice-for-the-formorians.md), o [Exército fantasma](../upgrades/ghost-army.md) e o [Encanto da loucura](../upgrades/charm-of-madness.md). Ele transforma sua torre de menagem no castelo pagão e libera o salão dos guerreiros, o Arcanum e o Homem de Vime.

## Efeito <!-- #what-it-does -->

- **Treina** arquidruidas; pesquisa os fomorianos, o Exército fantasma e o Encanto da loucura (veja a lista abaixo).
- **Mana.** Ele acumula poder: 2 a cada 1,9 segundo, até 300 (cerca de 5 minutos a partir do zero). O [Encanto da loucura](../commands/charm-of-madness.md) gasta todos os 300.
- **Sacrifícios:** enquanto um dos sacrifícios estiver em andamento, selecione camponeses e clique no templo com o botão direito ([Sacrifício ao Homem de Vime](../commands/wickerman-sacrifice.md)). Cada camponês queimado reduz o tempo em 10 segundos. [Invocar os fomorianos](../upgrades/sacrifice-for-the-formorians.md) leva 300 segundos.
- **Castelo pagão:** quando fica pronto, ele transforma sua torre de menagem no castelo pagão.

## Defesa <!-- #defence -->

- **Solidez:** 1000.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Bosque sagrado](temple.md)
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](church-stone.md) (o caminho imperial).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Arquidruida](../units/arch-druid.md)
- **Pesquisas aqui:** [Invocar os fomorianos](../upgrades/sacrifice-for-the-formorians.md), [Exército fantasma](../upgrades/ghost-army.md), [Encanto da loucura](../upgrades/charm-of-madness.md)
- **Construir libera:** [Arcanum](arcanum.md), [Salão dos guerreiros](hall-of-warriors.md), [O Homem de Vime](wickerman.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Encanto da loucura](../commands/charm-of-madness.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Depois de pesquisado, o [Encanto da loucura](../commands/charm-of-madness.md) é lançado a partir do próprio templo.
