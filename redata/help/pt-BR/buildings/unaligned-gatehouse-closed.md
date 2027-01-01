---
title: Portão do muro fortificado
order: 10
translation-of: 1562c1e1b207
---

# Portão do muro fortificado

<!-- gen:facts -->
```facts
blueprint: Unaligned Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 600 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 400 |
| Campo de visão | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O portão do muro fortificado é a passagem no muro fortificado. Ele se abre para as suas unidades e bloqueia o caminho quando está fechado.

## Efeito <!-- #what-it-does -->

- **Uma porta no muro.** Aberto ([Abrir](../commands/open-unaligned-gatehouse.md)), suas tropas passam; fechado ([Fechar](../commands/close-unaligned-gatehouse.md)), ele bloqueia o caminho como o muro.
- **Não dispara** e não recebe guarnição. Para dar cobertura a ele, transforme em torres os trechos vizinhos.

## Defesa <!-- #defence -->

- **Solidez:** 400. Mais fraco que o muro (500).
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
- **Vem de:** [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada de novo: não treina unidades nem oferece pesquisas.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Abrir (portão do muro fortificado)](../commands/open-unaligned-gatehouse.md)
- [Fechar (portão do muro fortificado)](../commands/close-unaligned-gatehouse.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Mantenha-o fechado quando o inimigo estiver por perto.
