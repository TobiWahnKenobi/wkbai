---
title: Portão da paliçada
order: 10
translation-of: ae471a0b742f
---

# Portão da paliçada

<!-- gen:icon -->
![Portão da paliçada](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 600 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O portão da paliçada é a passagem em uma paliçada de madeira. Suas unidades passam quando ele está aberto; feche-o para manter o inimigo do lado de fora.

## Efeito <!-- #what-it-does -->

- **Uma porta na paliçada.** Aberto ([Abrir (portão da paliçada)](../commands/open-stockade-gatehouse.md)), suas tropas passam; fechado ([Fechar (portão da paliçada)](../commands/close-stockade-gatehouse.md)), ele bloqueia o caminho como a paliçada.
- **Não dispara** e não recebe guarnição. Para dar cobertura a ele, transforme em torres os trechos vizinhos.

## Defesa <!-- #defence -->

- **Solidez:** 50. Mais fraco que a cerca em volta: é a primeira coisa que os atacantes procuram.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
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
- [Abrir (portão da paliçada)](../commands/open-stockade-gatehouse.md)
- [Fechar (portão da paliçada)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- [Abrir (portão da paliçada)](../commands/open-stockade-gatehouse.md) e [Fechar (portão da paliçada)](../commands/close-stockade-gatehouse.md) abrem e fecham o portão.
