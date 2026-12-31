---
title: Castelo imperial
order: 10
translation-of: 0106a9ea8a34
---

# Castelo imperial

<!-- gen:facts -->
```facts
blueprint: Castle_Celestial
```

<!-- facts:static -->
| | |
|---|---|
| Solidez (estado da construção) | 2000 |
| Ataque à distância | 15 por flecha |
| Custo de reparo | 750 madeira, 150 ouro |
| Campo de visão | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O castelo imperial é o terceiro nível do seu solar. A torre de menagem se transforma sozinha neste castelo quando você conclui uma catedral. Ele tem 2000 de solidez e abre o terceiro nível de pesquisas da ferraria; com um castelo, você também pode construir mais um solar.

## Efeito <!-- #what-it-does -->

- **Arqueiros próprios:** quatro arqueiros vivem lá dentro. A cada 5 segundos, mais ou menos, cada um dispara uma flecha. O alcance é igual ao campo de visão (10, cerca de 50 m, um pouco mais em terreno elevado). Eles miram só em unidades inimigas, nunca em construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 15 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Abrigo para camponeses:** 50 lugares. [Santuário (tocar o sino)](../commands/ring-bell.md) manda cada camponês para a sua construção mais próxima com vaga, a até 200 m; [Santuário (chamar os camponeses)](../commands/recall-peasants.md) os manda de volta ao trabalho que deixaram. Soldados não podem receber ordem de entrar (só Artos pode). Depois da pesquisa da [besta](../upgrades/crossbow.md), todos lá dentro também disparam, até os camponeses abrigados.
- **Guarda mercadorias:** camponeses e carroças entregam aqui, direto nas suas reservas. Se um inimigo destruir a construção, ele fica com uma parte das suas reservas ([sacos e perdas](../mechanics/resources.md#sacks-and-losses)).
- **Milícia:** [Convocar todos os camponeses para a milícia](../commands/conscript-all-peasants.md) arma todos os camponeses de uma vez; [Dispensar a milícia](../commands/demob-all-militia.md) os manda de volta ao trabalho.
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.
- **Queda:** abaixo de 10% da solidez, todos lá dentro saem correndo, ilesos.

## Defesa <!-- #defence -->

- **Solidez:** 2000.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 0,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Vem de:** construir: [Catedral](cathedral-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Camponês](../units/peasant.md), [Carroça](../units/cart.md)
- **Construir libera:** [Solar](manor.md)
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
- Um segundo [solar](manor.md) em outro lugar dá mais um ponto para treinar camponeses e guardar mercadorias; ele também divide suas reservas, e assim perder uma sede custa menos.
