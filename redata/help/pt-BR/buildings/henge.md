---
title: Círculo de pedras
order: 10
translation-of: 9d148374e006
---

# Círculo de pedras

<!-- gen:icon -->
![Círculo de pedras](game:interface/icons/buildings/henge.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Henge
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 400 madeira |
| Tempo de construção | 40 s |
| Solidez (estado da construção) | 300 |
| Custo de reparo | 375 madeira, 75 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O círculo de pedras é o lugar de poder dos pagãos, construído por uma suma sacerdotisa. Dele surgem a horda balbuciante, súcubos, demônios-aranha, feras fomorianas, Serpes da Morte e o Beemote.

## Efeito <!-- #what-it-does -->

- **Construído** só por uma [suma sacerdotisa](../units/high-priestess.md).
- **Faz surgir** as criaturas pagãs (veja a lista abaixo).

## Defesa <!-- #defence -->

- **Solidez:** 300. Fraco: esconda-o atrás da sua cidade.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Suma sacerdotisa](../units/high-priestess.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Bosque sagrado](temple.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Horda balbuciante](../units/gibbering-horde.md), [Súcubo](../units/succubus.md), [Demônio-aranha](../units/horde-spewer.md), [Fera fomoriana](../units/rock-thrower.md), [Serpe da Morte](../units/infernal-engine.md), [Beemote](../units/behemoth.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Localizar: súcubo](../commands/succubi-locator.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Treine primeiro uma suma sacerdotisa no bosque sagrado: só ela pode construí-lo.
