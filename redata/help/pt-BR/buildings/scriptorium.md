---
title: Scriptorium
order: 10
translation-of: 4a6a1ec14114
---

# Scriptorium

<!-- gen:icon -->
![Scriptorium](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 400 madeira, 200 ouro |
| Tempo de construção | 80 s |
| Solidez (estado da construção) | 500 |
| Custo de reparo | 400 madeira, 200 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O scriptorium pesquisa o [fogo grego](../upgrades/greek-fire.md), a [pólvora](../upgrades/celestial-gunpowder.md), a [Caça às bruxas](../upgrades/malleus-maleficarum.md) e a baioneta. Ele exige uma catedral e um observatório e transforma seu castelo em palácio.

## Efeito <!-- #what-it-does -->

- **Pesquisas:** fogo grego, pólvora, Caça às bruxas e baioneta (veja a lista abaixo).
- **Palácio:** quando fica pronto, ele transforma seu castelo em palácio: imperial se o castelo for imperial, caso contrário renascentista ([os cinco caminhos](../mechanics/alignment.md#the-five-paths)).

## Defesa <!-- #defence -->

- **Solidez:** 500.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 2,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatório](observatory.md)
- construir: [Catedral](cathedral-stone.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](maypole.md) (o caminho pagão).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Pesquisas aqui:** [Fogo grego](../upgrades/greek-fire.md), [Pólvora](../upgrades/celestial-gunpowder.md), [Caça às bruxas](../upgrades/malleus-maleficarum.md), [Baioneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Com o [fogo grego](../upgrades/greek-fire.md), seus trabucos incendeiam construções.
