---
title: Fortaleza santa
order: 10
translation-of: efe8843ca555
---

# Fortaleza santa

<!-- gen:icon -->
![Fortaleza santa](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 1000 madeira, 150 ouro |
| Tempo de construção | 60 s |
| Solidez (estado da construção) | 900 |
| Ataque à distância | 20 por flecha |
| Custo de reparo | 1000 madeira, 150 ouro |
| Campo de visão | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A fortaleza santa é a posição isolada mais forte: solidez 900, lugar para 20 homens e o maior alcance entre todas as construções (visão 23). Ela exige o [Escudo de Deus](../upgrades/masonry.md) e não é oferecida no caminho pagão.

## Efeito <!-- #what-it-does -->

- **Guarnição:** cabem 20 unidades suas, a pé ou a cavalo, até camponeses (mas não máquinas de cerco nem carroças). Selecione-as e clique aqui com o botão direito ([Guarnecer](../commands/garrison.md)).
- **Disparos:** só há disparos enquanto alguém está dentro. A cada 5 segundos, mais ou menos, cada arqueiro lá dentro dispara uma flecha e cada mosqueteiro, uma bala (30 de dano). As outras tropas se abrigam, mas não disparam, até a pesquisa da [besta](../upgrades/crossbow.md) na catedral: a partir daí, todos lá dentro disparam.
- **Alcance e dano:** o alcance é igual ao campo de visão (23, cerca de 115 m, um pouco mais em terreno elevado). Os alvos são só unidades inimigas, nunca construções: sempre a mais próxima, um alvo a cada dois disparos. As flechas causam 20 de dano, mais quando o alvo está em terreno mais baixo (até o dobro), e as [armas da infantaria leve](../upgrades/light-infantry-iron-tipped-weapon.md) da ferraria aumentam o dano.
- **Ordens:** [Atacar (forte)](../commands/fort-attack.md) escolhe um alvo dentro do alcance; [Não disparar](../commands/hold-fire.md) suspende os disparos, e [Disparar à vontade](../commands/fire-at-will.md) os retoma.
- **Saída:** [Retirar a guarnição](../commands/ungarrison.md) faz todos saírem e formarem um círculo de 10 m em volta; [Retirar os defensores corpo a corpo](../commands/ungarrison-hand-to-hand-units.md) faz sair só quem não dispara. Abaixo de 10% da solidez, todos lá dentro saem correndo, ilesos.
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.

## Defesa <!-- #defence -->

- **Solidez:** 900.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 1% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
- **Vem de:** [Melhoria: fortaleza santa](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Escudo de Deus](../upgrades/masonry.md)
- [Forte (pesquisa)](../upgrades/fort-wood.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](maypole.md) (o caminho pagão).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada de novo: não treina unidades nem oferece pesquisas.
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

- Encha-a de arqueiros ou mosqueteiros: vinte atiradores fazem vinte disparos a cada 5 segundos.
- A pesquisa da [besta](../upgrades/crossbow.md) faz todos lá dentro dispararem, não só os arqueiros.
- Construa-a onde seus exércitos se reúnem: ela repõe a munição deles.
