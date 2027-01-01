---
title: Taverna
order: 10
translation-of: e369d7f7075f
---

# Taverna

<!-- gen:icon -->
![Taverna](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 300 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 200 |
| Custo de reparo | 300 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A taverna contrata mercenários (só custam ouro e não consomem comida) e espiões. Ela exige uma loja.

## Efeito <!-- #what-it-does -->

- **Contrata** mercenários e espiões (veja a lista abaixo). Mercenários não consomem comida.
- **Diplomacia:** enquanto você tiver uma taverna, a janela “Diplomacia global” fica disponível: as relações de todos com todos ([diplomacia](../mechanics/diplomacy.md#the-windows)).

## Defesa <!-- #defence -->

- **Solidez:** 200.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 15% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Loja](shop-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Mercenário](../units/mercenary.md), [Espião](../units/spy.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Localizar: espião](../commands/spy-locator.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Contrate mercenários quando suas fazendas não conseguirem alimentar mais soldados.
