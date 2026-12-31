---
title: Torre de vigia
order: 10
translation-of: f804f876f2a9
---

# Torre de vigia

<!-- gen:icon -->
![Torre de vigia](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 400 madeira |
| Tempo de construção | 15 s |
| Solidez (estado da construção) | 150 |
| Ataque à distância | 18 por flecha |
| Custo de reparo | 400 madeira |
| Campo de visão | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A torre de vigia é um mirante de madeira isolado. Ela enxerga longe, avisa você da chegada de inimigos e, com tropas dentro, dispara neles. Exige um quartel e pode ser transformada em [forte](fort-wood.md).

## Efeito <!-- #what-it-does -->

- **Guarnição:** cabem 5 unidades suas, a pé ou a cavalo, até camponeses (mas não máquinas de cerco nem carroças). Selecione-as e clique aqui com o botão direito ([Guarnecer](../commands/garrison.md)).
- **Disparos:** só há disparos enquanto alguém está dentro. A cada 5 segundos, mais ou menos, cada arqueiro lá dentro dispara uma flecha e cada mosqueteiro, uma bala (28 de dano). As outras tropas se abrigam, mas não disparam, até a pesquisa da [besta](../upgrades/crossbow.md) na catedral: a partir daí, todos lá dentro disparam.
- **Alcance e dano:** o alcance é igual ao campo de visão (15, cerca de 75 m, um pouco mais em terreno elevado). Os alvos são só unidades inimigas, nunca construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 18 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Ordens:** [Atacar (forte)](../commands/fort-attack.md) escolhe um alvo dentro do alcance; [Não disparar](../commands/hold-fire.md) suspende os disparos, e [Disparar à vontade](../commands/fire-at-will.md) os retoma.
- **Saída:** [Retirar a guarnição](../commands/ungarrison.md) faz todos saírem e formarem um círculo de 10 m em volta; [Retirar os defensores corpo a corpo](../commands/ungarrison-hand-to-hand-units.md) faz sair só quem não dispara. Abaixo de 10% da solidez, todos lá dentro saem correndo, ilesos.
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.
- **Mirante:** ela dá o alerta quando avista inimigos, como um batedor.
- **Melhoria:** [Transformar a torre de vigia em forte](../upgrades/upgrade-to-wooden-fort.md) faz dela um [forte](fort-wood.md) (10 lugares, mais solidez), desde que a casa das guildas tenha a [pesquisa do forte](../upgrades/fort-wood.md).

## Defesa <!-- #defence -->

- **Solidez:** 150. Pouco para uma posição fortificada: alguns tiros de máquinas de cerco a derrubam.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 7,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Quartel](barracks-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Pesquisas aqui:** [Transformar a torre de vigia em forte](../upgrades/upgrade-to-wooden-fort.md)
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

- Uma torre de vigia vazia não dispara. Coloque cinco arqueiros nela.
- Coloque uma em cada acesso a uma aldeia afastada: o aviso dela dá tempo de reagir.
- Construa-a em terreno elevado: ela enxerga e dispara mais longe, e suas flechas causam mais dano.
- [Transformar a torre de vigia em forte](../upgrades/upgrade-to-wooden-fort.md) depois da pesquisa do forte na casa das guildas.
