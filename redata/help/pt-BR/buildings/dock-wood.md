---
title: Porto
order: 10
translation-of: 05553ae4e9d5
---

# Porto

<!-- gen:icon -->
![Porto](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 600 |
| Custo de reparo | 200 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O porto constrói navios: cocas, para levar tropas e mercadorias, e navios de guerra (corsários, brulotes, naus e galeaças). Também pode manter linhas de suprimentos por mar ou por terra.

## Efeito <!-- #what-it-does -->

- **Constrói navios** (veja a lista abaixo; [navios](../mechanics/naval.md)).
- **Repara navios:** uma embarcação danificada é consertada em um porto ([Reparar (no porto)](../commands/docking.md)).
- **Linhas de suprimentos:** as cocas levam mercadorias entre portos; as carroças, por terra ([linhas de suprimentos](../mechanics/naval.md#supply-routes)).
- **Só sem generais da IA:** ele só é oferecido quando nenhuma IA participa da partida ([portos](../mechanics/naval.md#docks-only-without-ai-generals)).

## Defesa <!-- #defence -->

- **Solidez:** 600.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldeia](village-wood.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Coca](../units/cog.md), [Brulote](../units/fire-boat.md), [Corsário](../units/arrow-boat.md), [Galeaça](../units/bombard-boat.md), [Nau](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Criar uma linha de suprimentos por mar](../commands/set-up-oversea-supply-route.md)
- [Criar uma linha de suprimentos por terra](../commands/set-up-overland-supply-route.md)
- [Limpar linha de suprimentos](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Só é necessário em mapas com água.
- Com [Criar uma linha de suprimentos por mar](../commands/set-up-oversea-supply-route.md), as cocas trazem mercadorias de longe para casa.
