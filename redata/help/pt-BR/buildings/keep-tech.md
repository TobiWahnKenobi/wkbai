---
title: Torre de menagem renascentista
order: 10
translation-of: 5c5b2620f6d7
---

# Torre de menagem renascentista

<!-- gen:facts -->
```facts
blueprint: Keep_Tech
```

<!-- facts:static -->
| | |
|---|---|
| Solidez (estado da construção) | 1500 |
| Ataque à distância | 15 por flecha |
| Custo de reparo | 750 madeira, 150 ouro |
| Campo de visão | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A torre de menagem renascentista é o segundo nível do seu solar. O solar se transforma sozinho nesta torre de menagem quando você conclui um moinho de vento ou uma serraria. Ela é mais forte (solidez 1500), continua treinando camponeses e produzindo carroças e abre o segundo nível de pesquisas da ferraria.

## Efeito <!-- #what-it-does -->

- **Arqueiros próprios:** quatro arqueiros vivem lá dentro. A cada 5 segundos, mais ou menos, cada um dispara uma flecha. O alcance é igual ao campo de visão (10, cerca de 50 m, um pouco mais em terreno elevado). Eles miram só em unidades inimigas, nunca em construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 15 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Abrigo para camponeses:** 50 lugares. [Santuário (tocar o sino)](../commands/ring-bell.md) manda cada camponês para a sua construção mais próxima com vaga, a até 200 m; [Santuário (chamar os camponeses)](../commands/recall-peasants.md) os manda de volta ao trabalho que deixaram. Soldados não podem receber ordem de entrar (só Artos pode). Depois da pesquisa da [besta](../upgrades/crossbow.md), todos lá dentro também disparam, até os camponeses abrigados.
- **Guarda mercadorias:** camponeses e carroças entregam aqui, direto nas suas reservas. Se um inimigo destruir a construção, ele fica com uma parte das suas reservas ([sacos e perdas](../mechanics/resources.md#sacks-and-losses)).
- **Milícia:** [Convocar todos os camponeses para a milícia](../commands/conscript-all-peasants.md) arma todos os camponeses de uma vez; [Dispensar a milícia](../commands/demob-all-militia.md) os manda de volta ao trabalho.
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.
- **Queda:** abaixo de 10% da solidez, todos lá dentro saem correndo, ilesos.

## Defesa <!-- #defence -->

- **Solidez:** 1500.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 2,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Vem de:** construir: [Serraria](sawmill.md), construir: [Moinho de vento](windmill.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Camponês](../units/peasant.md), [Carroça](../units/cart.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Atacar (forte)](../commands/fort-attack.md)
- [Retirar a guarnição](../commands/ungarrison.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Santuário (tocar o sino)](../commands/ring-bell.md)
- [Santuário (chamar os camponeses)](../commands/recall-peasants.md)
- [Convocar todos os camponeses para a milícia](../commands/conscript-all-peasants.md)
- [Dispensar a milícia](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Use [Santuário (tocar o sino)](../commands/ring-bell.md) para abrigar os camponeses durante um saque.
- Ao contrário do solar, ela repõe a munição dos arqueiros e das máquinas de cerco que estão por perto.
- As pesquisas marcadas para o segundo nível do solar agora aparecem.
