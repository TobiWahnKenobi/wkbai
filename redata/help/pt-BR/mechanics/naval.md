---
title: Navios
order: 115
translation-of: 2d65ccaad1b8
---

# Navios <!-- #ships -->

## Portos só sem generais da IA <!-- #docks-only-without-ai-generals -->

O [porto](../buildings/dock-wood.md) só aparece no seu menu de construção quando **nenhum general da IA joga** na partida: em partidas multijogador só com pessoas ou numa escaramuça em que você está sozinho no mapa. A IA do original não sabia usar navios, por isso o conjunto de regras os retira quando ela joga. Um porto exige uma [aldeia](../buildings/village-wood.md).

> wkbai: suas IAs usam navios por conta própria ([a IA no mar](ai-opponents.md#the-ai-at-sea)); o seu botão do porto continua seguindo a regra do conjunto de regras.

## Barcos <!-- #boats -->

O porto constrói:

| Barco | Função |
|---|---|
| [Coca](../units/cog.md) | transporte de tropas e linhas de suprimentos |
| [Corsário](../units/arrow-boat.md) | dispara virotes contra navios e margens |
| [Brulote](../units/fire-boat.md) | um navio de guerra que dispara como o corsário |
| [Nau](../units/mangonel-boat.md) | arremessa pedras (exige um arsenal ou um Arcanum) |
| [Galeaça](../units/bombard-boat.md) | dispara balas de canhão (não com uma catedral ou um Templo da Lua) |

- Os barcos só navegam na água, e o solo não os atrasa.
- Um barco danificado é reparado num porto ([Reparar (no porto)](../commands/docking.md)).
- Com as marés da sala ligadas, um barco em menos de 0,8 m de água encalha até a maré voltar ([barcos encalhados](tides.md#boats-aground)).

## A navegação e o vento <!-- #sailing-and-the-wind -->

Com o [vento](../ui/frontend/skirmish/wind.md) da sala e os seus **Efeitos no jogo** ligados (um recurso do próprio wkbai), o vento muda a velocidade de um barco conforme o rumo. Os navios têm velas quadradas e remos, por isso andam melhor com o vento por trás e pior de frente para ele:

| Rumo | Vento de 8 m/s | Vento de 16 m/s ou mais |
|---|---|---|
| Vento por trás | +25% | +50% |
| Vento de lado | +12% | +24% |
| Contra o vento | −35% | −65% |

Um barco nunca fica abaixo de 35% da sua velocidade nem acima de 160%. O [indicador de vento](../ui/hud/top-bar.md#wind-gauge) mostra a direção do vento: a seta aponta para onde ele vai. Isso funciona com ou sem as estações.

> wkbai: no original não existe vento, e os barcos mantêm a velocidade em qualquer rumo.

## Transporte de tropas <!-- #carrying-troops -->

- Uma coca leva uma **carga de 40**. Cada passageiro pesa: soldados a pé e camponeses, 1; a maioria dos cavaleiros, 2; carroças, carroções, aríetes, bombardas e lança-foguetes, 5; algumas unidades grandes, 3 ou 4; as maiores criaturas, 10 a 15.
- Selecione as tropas e clique com o botão direito na coca ([Subir a bordo](../commands/board-vessel.md)) ou mande a coca [buscá-las](../commands/pick-up-passenger.md). Ela navega até o ponto da margem mais próximo delas.
- [Desembarcar](../commands/unload-passengers.md) deixa as tropas em terra, no lugar mais próximo em que possam ficar.
- Os passageiros continuam contando na sua população e consumindo comida. Se a coca afundar, eles afundam com ela.

## Linhas de suprimentos <!-- #supply-routes -->

Uma coca pode levar mercadorias entre portos ([Criar linha de suprimentos marítima](../commands/set-up-oversea-supply-route.md)), como as carroças fazem por terra ([Criar linha de suprimentos terrestre](../commands/set-up-overland-supply-route.md)). [Limpar linha de suprimentos](../commands/clear-supply-route.md) encerra a rota.

![Uma coca embarcando homens de armas num porto](shot:mech-naval-cog)
