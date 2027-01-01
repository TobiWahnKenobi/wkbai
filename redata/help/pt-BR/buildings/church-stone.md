---
title: Igreja
order: 10
translation-of: 154c2afb317b
---

# Igreja

<!-- gen:icon -->
![Igreja](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 250 madeira |
| Tempo de construção | 40 s |
| Solidez (estado da construção) | 500 |
| Custo de reparo | 275 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A igreja é a primeira construção imperial: ela treina sacerdotes e serve de abrigo para camponeses e soldados. Ao construí-la, você entra no caminho imperial: construções e unidades pagãs deixam de ser oferecidas.

## Efeito <!-- #what-it-does -->

- **Oração.** A cada sétima entrega, o camponês descansa; na volta, ele visita uma igreja sua ou de um aliado a até 50 m, reza e, a partir daí, carrega 12 em vez de 10 ([igreja e mastro de maio](../mechanics/peasants-and-work.md#church-and-maypole)). Ao selecionar a igreja, você vê o raio de 50 m.
- **Devoção.** Deixe um [sacerdote](../units/priest.md), um [bispo](../units/bishop.md) ou um [inquisidor](../units/inquisitor.md) nela com a ordem [Rezar](../commands/pray-at-church.md): os camponeses que rezam ali passam a carregar 13, 14 ou 15.
- **Abrigo:** 20 lugares para suas unidades. Elas não disparam de dentro. Quando você toca o sino, os camponeses correm para cá se esta for a construção mais próxima com vaga.
- **Treina** sacerdotes.

## Defesa <!-- #defence -->

- **Solidez:** 500.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 7,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldeia](village-wood.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](maypole.md) (o caminho pagão).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Sacerdote](../units/priest.md)
- **Construir libera:** [Mosteiro](monastery.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Retirar a guarnição](../commands/ungarrison.md)
- [Retirar os defensores corpo a corpo](../commands/ungarrison-hand-to-hand-units.md)
- [Localizar: sacerdote](../commands/priest-locator.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Pense bem antes de construir: ela fecha o caminho pagão pelo resto da partida.
- Construa-a perto de onde seus camponeses trabalham, para que passem por ela no dia de descanso.
- Um bispo rezando ali rende duas mercadorias a mais por viagem para cada camponês que faz a visita.
- Libera o mosteiro.
