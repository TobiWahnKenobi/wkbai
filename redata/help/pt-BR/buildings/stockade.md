---
title: Paliçada
order: 10
translation-of: e7ef95f71f2a
---

# Paliçada

<!-- gen:icon -->
![Paliçada](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 30 madeira |
| Tempo de construção | 5 s |
| Solidez (estado da construção) | 100 |
| Custo de reparo | 30 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A paliçada é o primeiro muro: uma cerca de madeira, barata (30 de madeira) e rápida de erguer, mas fraca (solidez 100). Depois da pesquisa [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md), você constrói muros de pedra no lugar dela.

## Efeito <!-- #what-it-does -->

- **Cresce com a cidade.** Cada nova construção urbana empurra a paliçada para fora, em volta dela ([posicionar uma construção](../mechanics/buildings-and-construction.md#placing-a-building)).
- **Bloqueia o caminho:** os inimigos precisam abrir uma brecha ou entrar por um portão.
- **Vira pedra** depois da pesquisa [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md).

## Defesa <!-- #defence -->

- **Solidez:** 100.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 30% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada de novo: não treina unidades nem oferece pesquisas.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Para erguer uma linha inteira, arraste com o botão direito; desvie da linha para fazer um canto ([erguer um muro](../controls/building-placement.md#laying-a-wall)).
- Coloque um [portão](stockade-gatehouse-closed.md) na linha para que suas próprias unidades possam passar.
- Ela queima com facilidade: pesquise o muro de pedra antes que o inimigo tenha flechas incendiárias.
