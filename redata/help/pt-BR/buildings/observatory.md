---
title: Observatório
order: 10
translation-of: 45328e26ec7a
---

# Observatório

<!-- gen:icon -->
![Observatório](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 300 madeira, 300 ouro |
| Tempo de construção | 140 s |
| Solidez (estado da construção) | 1000 |
| Custo de reparo | 300 madeira, 300 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O observatório enxerga longe e planeja grandes obras: ele pesquisa o [trabuco](../upgrades/trebuchet.md) e a [luneta](../upgrades/telescope.md) e pode criar postos de observação que revelam terras distantes. Transforma sua torre de menagem no castelo renascentista e libera muitas construções e unidades avançadas.

## Efeito <!-- #what-it-does -->

- **Pesquisas:** o [trabuco](../upgrades/trebuchet.md) e a [luneta](../upgrades/telescope.md).
- **Postos de observação:** a carga dele aumenta 2 a cada 1,9 segundo, até 100 (cerca de 95 segundos). Quando ela está completa, o botão do posto de observação permite escolher qualquer ponto do mapa: você vê cerca de 40 m em volta por uns 20 segundos, com a área encolhendo. Depois a carga recomeça. Ele não pode fazer isso enquanto pesquisa.
- **Castelo renascentista:** quando fica pronto, ele transforma sua torre de menagem no castelo renascentista.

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
- construir: [Serraria](sawmill.md) ou construir: [Moinho de vento](windmill.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Pesquisas aqui:** [Trabuco](../upgrades/trebuchet.md), [Luneta](../upgrades/telescope.md)
- **Construir libera:** [Carroça explosiva](../units/explosive-cart.md), [Arcanum](arcanum.md), [Banco](bank.md), [Scriptorium](scriptorium.md), [Universidade](university.md), [Melhoria: muro ameado](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Construir](../commands/build.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Espie a cidade inimiga antes de atacar: um [posto de observação](observation-point.md) mostra o que há por lá.
- Com um observatório, são liberados o banco, a universidade, o scriptorium (com uma catedral) e o Arcanum (com um Templo da Lua).
