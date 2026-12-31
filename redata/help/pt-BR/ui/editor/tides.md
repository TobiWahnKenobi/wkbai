---
title: Marés
order: 87
translation-of: 78214bfd01bc
---

# Marés <!-- #tides -->

A seção **Marés** define o quanto o mar aberto desce na baixa-mar no seu mapa, nas partidas com a opção [Marés](../frontend/skirmish/wind.md#ebb-and-tide) da sala ligada. Ela aparece em todos os modos do [editor de mapas](index.md), abaixo de [Clima](climate.md); clique no título para abri-la.

A linha da água do mapa é a preamar de sizígia: a maré só faz o mar descer a partir dela, toda a amplitude na maré de sizígia e 37% dela na de quadratura ([Marés](../../mechanics/tides.md)). Lagos e rios não têm maré.

## A amplitude <!-- #the-range -->

- **Amplitude automática** (ligada no início): o jogo calcula a amplitude a partir do mapa: 1,5 m em uma costa aberta, menos em um mar quase todo cercado de terra, mais sobre fundos rasos e em baías (no máximo 3 m).
- **Amplitude de sizígia na costa aberta:** com a amplitude automática desligada, a amplitude de uma costa aberta na maré de sizígia, de 0 a 3 m. Fundos rasos e baías continuam recebendo mais que isso.

## Hora da preamar <!-- #time-of-high-water -->

Em que momento do dia vêm as preamares, como fração de meio dia (de 0 a 0,99). As duas preamares do dia se deslocam nessa medida.

## A amplitude própria de cada região <!-- #each-regions-own-range -->

Quando o mapa tem mais de uma região marítima ([regiões marítimas](water.md#sea-regions-wind)), cada uma tem uma linha com a sua letra (de A a H) e o seu nome: marque **amplitude própria** para dar a essa região a sua própria amplitude com o controle deslizante ao lado. Desmarcada, ela usa a do mapa.

## Ver a preamar e a baixa-mar <!-- #preview-high-and-low-water -->

- **Ver a preamar** e **Ver a baixa-mar** ligam as marés no editor, em sizígia, e ajustam a hora para essa preamar ou baixa-mar, para que você veja onde os baixios aparecem e que água os barcos perdem.
- **Marés desligadas** devolve o mar à linha do mapa.

## O relatório <!-- #the-report -->

Abaixo dos botões, para cada região marítima: a amplitude de sizígia e a de quadratura (e “(fechado)” para um mar cercado de terra) e o que a baixa-mar de sizígia faz no mapa: quantos quadrados de baixios ela descobre (fundos demais para passar a pé na preamar, transitáveis na baixa-mar), quanto fundo do mar ela deixa seco e onde os barcos perdem a água. Em um mapa sem mar aberto, o relatório diz que não há marés.

## Como salvar <!-- #saving -->

[Salvar](saving.md#save-map) grava as marés no `map.json` do mapa, como `environment.tides` ([o formato de mapa do wkbai](map-format.md)), se você as tiver mudado.

> wkbai: o jogo original não tem marés.
