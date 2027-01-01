---
title: Clima
order: 86
translation-of: 1c3dbbbc16d1
---

# Clima <!-- #climate -->

A seção **Clima** define o [clima](../../mechanics/climate.md) do mapa: a duração, a temperatura e o tempo das estações e o quanto os rios sobem, nas partidas com as estações ligadas. Ela aparece em todos os modos do [editor de mapas](index.md), abaixo de [Sol e latitude](latitude.md); clique no título para abri-la. Na sala, é possível escolher outro clima para uma partida ([Clima](../frontend/skirmish/weather.md#climate)).

## Classe <!-- #class -->

- **Conforme a latitude e o mapa:** o jogo calcula o clima a partir da latitude e dos quadrados do mapa cada vez que o mapa é jogado, então ele acompanha as suas mudanças.
- **Clássico (as estações do próprio jogo):** quatro estações iguais, com cerca de 12, 24, 11 e −3 °C, e o tempo do próprio jogo, como no jogo original. O mapa salvo continua com o clima Clássico.
- **Um dos dez climas** (de Temperado oceânico a Subártico, e Subártico marítimo): esse clima, seja o que for que o mapa indique.

**O mapa indica** mostra o clima que resulta da latitude e dos quadrados, e por quê: por exemplo, “O mapa indica: Mediterrâneo (38.0 N: 31% de mar, 4% de floresta, 6% de deserto, 0% de neve, relevo de 45 m)”, com “, montanha” depois do clima em um mapa de relevo alto e “um rio vindo de fora” quando um rio entra pela borda.

## Medir de novo <!-- #measure-again -->

Mede outra vez os quadrados do mapa (o mar, a água, a floresta, a areia e a neve, a altura e as encostas, um rio que venha da borda) depois que você os mudou e atualiza o que o mapa indica.

## O ano <!-- #the-year -->

Uma barra do ano: a parte que cabe a cada estação e a temperatura média dela. As monções e a floresta tropical úmida mostram uma estação seca e uma chuvosa.

## O gráfico <!-- #the-chart -->

O ano em um gráfico: em **laranja**, a temperatura média; em **azul**, a umidade de cada estação; e em **ciano**, a [cheia anual](../../mechanics/climate.md#the-annual-flood), nos climas que têm uma. As linhas marcam o auge do verão e o auge do inverno.

## Enchentes, degelo e floresta <!-- #floods-snowmelt-and-forest -->

Abaixo do gráfico, o que o clima faz com a água:

- **A cheia anual** (em um oásis fluvial): quanto o rio sobe todos os anos com a água que vem de cima, e que as terras de cultivo que ele cobriu rendem 25% a mais durante um ano.
- **Degelo:** quanta cheia um inverno com muita neve traz na primavera.
- **A floresta** retém a chuva: o quanto as enchentes ficam mais baixas e mais lentas.

## Como salvar <!-- #saving -->

[Salvar](saving.md#save-map) grava o clima no `map.json` do mapa, como `environment.climate` ([o formato de mapa do wkbai](map-format.md)): Clássico como `classic`, **Conforme a latitude e o mapa** como `auto`. Uma pasta de mapa sem essa chave também é jogada como `auto`.

Em um mapa original, o editor tira a latitude da tabela de mapas originais do wkbai ([os mapas originais](../../mechanics/climate.md#the-original-maps)).

> wkbai: o jogo original não tem clima.
