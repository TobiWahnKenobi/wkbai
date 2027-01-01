---
title: Armazém
order: 10
translation-of: b28e9ca4b5de
---

# Armazém

<!-- gen:icon -->
![Armazém](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 800 |
| Custo de reparo | 150 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O armazém guarda mercadorias, treina mercadores e produz carroções de suprimentos. Ele exige uma casa das guildas.

## Efeito <!-- #what-it-does -->

- **Depósito:** camponeses e carroças entregam aqui, direto nas suas reservas, como no solar. Um armazém perto de um local de trabalho distante poupa longas caminhadas.
- **Treina** mercadores e produz carroções de suprimentos.
- **Perdas:** se um inimigo o destruir, ele fica com uma parte das suas reservas, como no caso de um solar ([sacos e perdas](../mechanics/resources.md#sacks-and-losses)).

## Defesa <!-- #defence -->

- **Solidez:** 800.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Casa das guildas](guildhall-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Mercador](../units/merchant.md), [Carroção de suprimentos](../units/supply-wagon.md)
- **Pesquisas aqui:** [Logística](../upgrades/logistics.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Os carroções de suprimentos daqui mantêm um exército em campanha alimentado e abastecido.
- Pesquise a [logística](../upgrades/logistics.md) aqui.
- Os mercadores que voltam de um entreposto comercial podem entregar aqui.
