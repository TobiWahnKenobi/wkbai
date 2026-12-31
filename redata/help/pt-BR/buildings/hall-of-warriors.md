---
title: Salão dos guerreiros
order: 10
translation-of: d8bf9687c1eb
---

# Salão dos guerreiros

<!-- gen:icon -->
![Salão dos guerreiros](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 300 madeira, 50 ouro |
| Tempo de construção | 80 s |
| Solidez (estado da construção) | 600 |
| Custo de reparo | 400 madeira, 50 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O salão dos guerreiros treina a infantaria pagã: guerreiras da aurora, caçadoras da aurora, guerreiros do sol e, mais tarde, a legião de mortos-vivos. Ele exige um Templo da Lua e não é oferecido no caminho imperial.

## Efeito <!-- #what-it-does -->

- **Treina** os soldados a pé pagãos (veja a lista abaixo).
- **Ponto de encontro:** coloque-o em um [boneco de treino](training-dummy.md), e os novos guerreiros começam a treinar na hora.

## Defesa <!-- #defence -->

- **Solidez:** 600.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Templo da Lua](black-mass.md)
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](church-stone.md) (o caminho imperial).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Guerreira da aurora](../units/pagan-spearwoman.md), [Caçadora da aurora](../units/pagan-archer.md), [Caçadora do sol](../units/pagan-archer-upgrade.md), [Guerreiro do sol](../units/pagan-pikeman.md), [Legião de mortos-vivos](../units/undead-legion.md)
- **Construir libera:** [Caçadora da aurora](../units/pagan-archer.md), [Guerreira da aurora](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Ele exige o Templo da Lua: proteja o templo também, pois é ele que lhe dá o castelo.
