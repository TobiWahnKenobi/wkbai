---
title: Solar
order: 10
translation-of: 1499f6046693
---

# Solar

<!-- gen:icon -->
![Solar](game:interface/icons/buildings/manor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Manor
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 750 madeira, 150 ouro |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 600 |
| Ataque à distância | 15 por flecha |
| Custo de reparo | 750 madeira, 150 ouro |
| Campo de visão | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O solar é o coração da sua cidade. Ele treina camponeses e produz carroças, guarda mercadorias, dispara nos atacantes e é onde a maioria das partidas começa. À medida que você ergue as construções de um caminho, ele cresce: vira torre de menagem, depois castelo, depois palácio, cada vez mais forte.

## Efeito <!-- #what-it-does -->

- **Arqueiros próprios:** quatro arqueiros vivem lá dentro. A cada 5 segundos, mais ou menos, cada um dispara uma flecha. O alcance é igual ao campo de visão (10, cerca de 50 m, um pouco mais em terreno elevado). Eles miram só em unidades inimigas, nunca em construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 15 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Abrigo para camponeses:** 50 lugares. [Santuário (tocar o sino)](../commands/ring-bell.md) manda cada camponês para a sua construção mais próxima com vaga, a até 200 m; [Santuário (chamar os camponeses)](../commands/recall-peasants.md) os manda de volta ao trabalho que deixaram. Soldados não podem receber ordem de entrar (só Artos pode). Depois da pesquisa da [besta](../upgrades/crossbow.md), todos lá dentro também disparam, até os camponeses abrigados.
- **Guarda mercadorias:** camponeses e carroças entregam aqui, direto nas suas reservas. Se um inimigo destruir a construção, ele fica com uma parte das suas reservas ([sacos e perdas](../mechanics/resources.md#sacks-and-losses)).
- **Milícia:** [Convocar todos os camponeses para a milícia](../commands/conscript-all-peasants.md) arma todos os camponeses de uma vez; [Dispensar a milícia](../commands/demob-all-militia.md) os manda de volta ao trabalho.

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
- construir: [Castelo imperial](castle-celestial.md) ou construir: [Castelo pagão](castle-pagan.md) ou construir: [Castelo renascentista](castle-tech.md)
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

- Mantenha-o treinando camponeses durante quase todo o começo da partida.
- Toque o sino ([Santuário (tocar o sino)](../commands/ring-bell.md)) quando vierem saqueadores: os camponeses se escondem e voltam ao trabalho quando você os chama de volta.
- Ele dispara sem guarnição, mas só quatro flechas por vez: contra um ataque de verdade, precisa de soldados em volta.
- [Convocar todos os camponeses para a milícia](../commands/conscript-all-peasants.md) arma a cidade inteira de uma vez; [Dispensar a milícia](../commands/demob-all-militia.md) manda todos de volta ao trabalho.
- Um segundo solar exige primeiro um castelo.
