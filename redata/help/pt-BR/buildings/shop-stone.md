---
title: Loja
order: 10
translation-of: a5531b0b04ec
---

# Loja

<!-- gen:icon -->
![Loja](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 300 |
| Custo de reparo | 100 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A loja é onde o comércio transforma mercadorias em ouro. Camponeses e mercadores vão negociar lá.

## Efeito <!-- #what-it-does -->

- **Um lojista.** Só um camponês por vez negocia ali ([Comerciar na loja](../commands/shop.md)); os outros que você mandar procuram uma loja livre.
- **Materiais em ouro.** Cada rodada tira 1 unidade de materiais das suas reservas e rende 0,28 de ouro ([ouro](../mechanics/resources.md#gold)). Um [mercador](../units/merchant.md) como lojista rende metade a mais.
- **Banco.** Com um [banco](bank.md) a até 60 m do trajeto do lojista, o ouro vale 1,5 vez o normal. Ao selecionar uma loja, você vê seus bancos.
- Ela para quando seus materiais acabam.

## Defesa <!-- #defence -->

- **Solidez:** 300.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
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
- **Construir libera:** [Taverna](tavern-wood.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Suspender o comércio na loja](../commands/pause-shopping.md)
- [Retomar o comércio na loja](../commands/continue-shopping.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- [Suspender o comércio na loja](../commands/pause-shopping.md) e [Retomar o comércio na loja](../commands/continue-shopping.md) param e reiniciam as vendas, para quando você precisar dos materiais.
- Construa várias lojas em volta de um banco.
- Uma loja libera a taverna.
