---
title: Banco
order: 10
translation-of: 485136cd4ac9
---

# Banco

<!-- gen:icon -->
![Banco](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 600 madeira |
| Tempo de construção | 60 s |
| Solidez (estado da construção) | 300 |
| Custo de reparo | 600 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O banco é uma construção econômica tardia do lado renascentista. Custa 600 de madeira, exige um observatório e deixa de ser oferecido quando você segue um caminho puro (Estátua do Arcanjo ou Homem de Vime).

## Efeito <!-- #what-it-does -->

- **Mais ouro das lojas.** Um lojista que passa a até 60 m dele recebe 1,5 vez o ouro da venda ([ouro](../mechanics/resources.md#gold)). Ao selecionar o banco, você vê o raio de 60 m.
- Sozinho ele não faz nada: precisa de lojas em volta.

## Defesa <!-- #defence -->

- **Solidez:** 300.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 7,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatório](observatory.md)
- Não nos caminhos puros: o botão some assim que você constrói: [Estátua do Arcanjo](michael-statue.md) ou [O Homem de Vime](wickerman.md).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada de novo: não treina unidades nem oferece pesquisas.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Ele é fraco (solidez 300): construa-o dentro dos seus muros.
- Coloque-o no centro de um círculo de lojas.
