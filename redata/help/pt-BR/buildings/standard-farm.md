---
title: Fazenda comum
order: 10
translation-of: 4dd7492659b8
---

# Fazenda comum

<!-- gen:icon -->
![Fazenda comum](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 50 madeira |
| Tempo de construção | 15 s |
| Solidez (estado da construção) | 100 |
| Custo de reparo | 50 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A fazenda é de onde vem a sua comida. Camponeses trabalham nos campos; todo soldado consome comida, então o número de agricultores decide o tamanho do exército que você consegue manter. A terra fértil rende mais, a terra árida, menos.

## Efeito <!-- #what-it-does -->

- **Um agricultor.** Só um camponês por vez trabalha em cada fazenda; um segundo vai para a fazenda livre mais próxima.
- **O solo decide.** Em solo fértil, ela se torna uma fazenda fértil (1,5 de comida por golpe de enxada); em solo pobre, uma fazenda árida (0,5) ([as fazendas e o solo](../mechanics/resources.md#farms-and-the-ground)).
- **Suprimento de comida.** Cada agricultor em atividade cobre 4 do consumo de comida do seu exército, e mais depois das pesquisas agrícolas ([suprimento de comida](../mechanics/population-and-food.md#the-food-support)).
- **Moinhos.** Um [moinho de vento](windmill.md) a até 40 m do caminho de volta do agricultor dobra a carga dele. Ao selecionar uma fazenda, você vê o alcance dos seus moinhos.
- **As flechas passam por cima**: ela não detém projéteis.

## Defesa <!-- #defence -->

- **Solidez:** 100. Plantações são fáceis de queimar e fáceis de repor.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 20% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Aldeia](village-wood.md)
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

- Fique de olho no consumo de comida: uma unidade nova que deixaria a comida no vermelho é recusada ou gera um aviso.
- Com as pesquisas agrícolas da casa das guildas ([arado pesado](../upgrades/heavy-plough.md), [arreio de cavalo](../upgrades/horse-harness.md), [rotação de culturas](../upgrades/crop-rotation.md)), cada agricultor alimenta mais gente.
