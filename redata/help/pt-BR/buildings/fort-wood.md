---
title: Forte
order: 10
translation-of: 10908c932ed4
---

# Forte

<!-- gen:icon -->
![Forte](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 700 madeira, 70 ouro |
| Tempo de construção | 40 s |
| Solidez (estado da construção) | 400 |
| Ataque à distância | 15 por flecha |
| Custo de reparo | 700 madeira, 70 ouro |
| Campo de visão | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O forte é uma posição fortificada de madeira para dez homens. Com uma guarnição, ele dispara nos inimigos em volta e repõe a munição dos seus arqueiros. Exige a [pesquisa do forte](../upgrades/fort-wood.md) na casa das guildas e um quartel, e pode ser reconstruído em pedra como [fortaleza santa](fort-stone.md).

## Efeito <!-- #what-it-does -->

- **Guarnição:** cabem 10 unidades suas, a pé ou a cavalo, até camponeses (mas não máquinas de cerco nem carroças). Selecione-as e clique aqui com o botão direito ([Guarnecer](../commands/garrison.md)).
- **Disparos:** só há disparos enquanto alguém está dentro. A cada 5 segundos, mais ou menos, cada arqueiro lá dentro dispara uma flecha e cada mosqueteiro, uma bala (25 de dano). As outras tropas se abrigam, mas não disparam, até a pesquisa da [besta](../upgrades/crossbow.md) na catedral: a partir daí, todos lá dentro disparam.
- **Alcance e dano:** o alcance é igual ao campo de visão (18, cerca de 90 m, um pouco mais em terreno elevado). Os alvos são só unidades inimigas, nunca construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 15 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Ordens:** [Atacar (forte)](../commands/fort-attack.md) escolhe um alvo dentro do alcance; [Não disparar](../commands/hold-fire.md) suspende os disparos, e [Disparar à vontade](../commands/fire-at-will.md) os retoma.
- **Saída:** [Retirar a guarnição](../commands/ungarrison.md) faz todos saírem e formarem um círculo de 10 m em volta; [Retirar os defensores corpo a corpo](../commands/ungarrison-hand-to-hand-units.md) faz sair só quem não dispara. Abaixo de 10% da solidez, todos lá dentro saem correndo, ilesos.
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.
- **Melhoria:** [Fortaleza santa](../upgrades/upgrade-to-stone-fort.md) depois do [Escudo de Deus](../upgrades/masonry.md): 20 lugares, solidez 900.

## Defesa <!-- #defence -->

- **Solidez:** 400.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 7,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
- **Vem de:** [Transformar a torre de vigia em forte](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Forte (pesquisa)](../upgrades/fort-wood.md)
- construir: [Quartel](barracks-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Pesquisas aqui:** [Melhoria: fortaleza santa](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Atacar (forte)](../commands/fort-attack.md)
- [Retirar a guarnição](../commands/ungarrison.md)
- [Retirar os defensores corpo a corpo](../commands/ungarrison-hand-to-hand-units.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Coloque arqueiros ou mosqueteiros na guarnição: as outras tropas só se abrigam (até a pesquisa da besta).
- Dez arqueiros são dez flechas a cada 5 segundos, em cinco alvos.
- Arqueiros e máquinas de cerco que lutam ao lado dele ficam sempre com a munição em dia.
- [Melhoria: fortaleza santa](../upgrades/upgrade-to-stone-fort.md) depois do [Escudo de Deus](../upgrades/masonry.md).
