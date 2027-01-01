---
title: Casa das guildas
order: 10
translation-of: f769ea00f5da
---

# Casa das guildas

<!-- gen:icon -->
![Casa das guildas](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 600 |
| Custo de reparo | 300 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A casa das guildas é o lugar da cidade onde se aprendem os ofícios. Ela pesquisa melhorias agrícolas, fortes de madeira, flechas incendiárias e as melhorias dos muros, e libera a ferraria, o armazém, o moinho de vento e a serraria.

## Efeito <!-- #what-it-does -->

- **Pesquisas:** agricultura (mais suprimento de comida por agricultor), o forte, flechas incendiárias e as três melhorias dos muros (veja a lista abaixo).
- **Libera** a ferraria, o armazém, o moinho de vento e a serraria.

## Defesa <!-- #defence -->

- **Solidez:** 600.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 2,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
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
- **Pesquisas aqui:** [Arreio de cavalo](../upgrades/horse-harness.md), [Arado pesado](../upgrades/heavy-plough.md), [Rotação de culturas](../upgrades/crop-rotation.md), [Forte (pesquisa)](../upgrades/fort-wood.md), [Flechas incendiárias](../upgrades/flaming-arrow.md), [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md), [Melhoria: muro ameado](../upgrades/unaligned-wall-to-technological-wall.md), [Melhoria: muralha](../upgrades/technological-wall-to-celestial-wall.md)
- **Construir libera:** [Ferraria](blacksmith.md), [Serraria](sawmill.md), [Armazém](warehouse-stone.md), [Moinho de vento](windmill.md), [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Construa-a cedo: quase todas as construções econômicas posteriores dependem dela.
- As pesquisas dos muros seguem uma ordem: [Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md), depois [Melhoria: muro ameado](../upgrades/unaligned-wall-to-technological-wall.md) e por fim [Melhoria: muralha](../upgrades/technological-wall-to-celestial-wall.md).
