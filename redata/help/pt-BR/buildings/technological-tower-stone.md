---
title: Torre do muro ameado
order: 10
translation-of: 5b070c719b1c
---

# Torre do muro ameado

<!-- gen:facts -->
```facts
blueprint: Technological Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| Solidez (estado da construção) | 700 |
| Ataque à distância | 15 por flecha |
| Campo de visão | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A torre do muro ameado é um trecho de muro ameado transformado em torre ([Transformar o muro em torre do muro ameado](../upgrades/upgrade-to-technological-tower.md)): solidez 700, e as tropas lá dentro disparam dela.

## Efeito <!-- #what-it-does -->

- **Guarnição:** cabem 5 unidades suas, a pé ou a cavalo, até camponeses (mas não máquinas de cerco nem carroças). Selecione-as e clique aqui com o botão direito ([Guarnecer](../commands/garrison.md)).
- **Disparos:** só há disparos enquanto alguém está dentro. A cada 5 segundos, mais ou menos, cada arqueiro lá dentro dispara uma flecha. As outras tropas se abrigam, mas não disparam, até a pesquisa da [besta](../upgrades/crossbow.md) na catedral: a partir daí, todos lá dentro disparam.
- **Alcance e dano:** o alcance é igual ao campo de visão (19, cerca de 95 m, um pouco mais em terreno elevado). Os alvos são só unidades inimigas, nunca construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 15 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Ordens:** [Atacar (forte)](../commands/fort-attack.md) escolhe um alvo dentro do alcance; [Não disparar](../commands/hold-fire.md) suspende os disparos, e [Disparar à vontade](../commands/fire-at-will.md) os retoma.
- **Saída:** [Retirar a guarnição](../commands/ungarrison.md) faz todos saírem e formarem um círculo de 10 m em volta da torre. Quando ela cai abaixo de 10% da solidez, todos lá dentro saem correndo, ilesos.
- **Feita de um muro:** a torre é um trecho de muro transformado por uma pesquisa feita nesse mesmo trecho. Ela bloqueia o caminho como o muro em volta.

## Defesa <!-- #defence -->

- **Solidez:** 700.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** à prova de fogo. Flechas incendiárias não provocam incêndio aqui, mas um espião incendiário, o fogo grego e os raios ainda conseguem.
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Vem de:** [Transformar o muro em torre do muro ameado](../upgrades/upgrade-to-technological-tower.md), [Melhoria: muro ameado](../upgrades/unaligned-wall-to-technological-wall.md)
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
- [Atacar (forte)](../commands/fort-attack.md)
- [Retirar a guarnição](../commands/ungarrison.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Uma torre vazia não dispara: coloque cinco arqueiros em cada uma.
- Erga torres nos cantos e ao lado dos portões, onde os atacantes se amontoam.
