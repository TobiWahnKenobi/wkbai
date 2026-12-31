---
title: Entreposto comercial
order: 10
translation-of: a1f4debab25c
---

# Entreposto comercial

<!-- gen:icon -->
![Entreposto comercial](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 175 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 500 |
| Custo de reparo | 175 madeira |
| Campo de visão | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O entreposto comercial contrata batedores, bárbaros e saqueadores bárbaros vandavares e oferece a pesquisa [Visão compartilhada](../upgrades/reconnaissance.md). Ele enxerga longe (visão 30).

## Efeito <!-- #what-it-does -->

- **Comércio:** os [mercadores](../units/merchant.md) carregam mercadorias em um entreposto comercial (1 a cada 2 segundos, até 10) e as levam a uma aldeia, a um armazém ou à sede. Cada viagem rende ouro: as mercadorias × a distância ÷ 400, mais a distância ÷ 50, mais 50 se o entreposto for de um inimigo.
- **Tributos:** enquanto você tiver um, pode enviar comida, materiais ou ouro a outros jogadores ([tributos](../mechanics/diplomacy.md#tributes)).
- **Mirante:** ele enxerga longe (visão 30, cerca de 150 m).
- **Contrata** batedores, bárbaros e saqueadores bárbaros vandavares e oferece a [Visão compartilhada](../upgrades/reconnaissance.md).

## Defesa <!-- #defence -->

- **Solidez:** 500.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 15% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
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
- **Treina:** [Batedor](../units/scout.md), [Bárbaro](../units/barbarian.md), [Bárbaro vandavar](../units/vandavar.md)
- **Pesquisas aqui:** [Visão compartilhada](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Localizar: batedor](../commands/scout-locator.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Um jeito barato de ter um batedor em campo logo cedo.
- Quanto mais longe o entreposto estiver do local de entrega dos mercadores, mais vale cada viagem: a 400 m, uma carga completa vale cerca de 18 de ouro.
- Bárbaros e saqueadores bárbaros vandavares exigem as construções pagãs (mastro de maio, bosque sagrado).
